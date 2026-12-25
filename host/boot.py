#!/usr/bin/env python3
"""Load a binary through the BSL in flash and print its output up to the end byte."""

import argparse
import os
import struct
import sys
import time
import zlib

import serial

import usbtest

BAUD_RATE = 115200
HEADER_OFFSET = 4
HEADER = struct.Struct("<7sBI20s")
HEADER_MAGIC = b"OMAP310"

PROTOCOL_VERSION = 2
SYNC = 0x89
COMMAND_GO = ord("G")
COMMAND_HELLO = ord("H")
COMMAND_WRITE = ord("W")
ENCODING_RAW = 0
STATUS_OK = 0xC1
REQUEST = struct.Struct("<BBHIIII")
INFO = struct.Struct("<BBH")

CONNECT_TIMEOUT_S = 10
HELLO_INTERVAL_S = 0.5
STATUS_TIMEOUT_S = 2
OUTPUT_END = 0
HOST_COMMAND = b"# HOST-CMD: "


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("payload", help="binary with an OMAP310 boot header")
    parser.add_argument("-d", "--device", required=True, help="serial port of the console UART")
    args = parser.parse_args()

    with open(args.payload, "rb") as stream:
        payload = stream.read()
    address = decode_load_address(payload)

    with serial.Serial(args.device, BAUD_RATE, timeout=STATUS_TIMEOUT_S) as port:
        max_payload_size = connect(port)
        for offset in range(0, len(payload), max_payload_size):
            chunk = payload[offset:offset + max_payload_size]
            send_request(port, COMMAND_WRITE, address + offset, chunk, chunk)
        send_request(port, COMMAND_GO, address, payload, b"", argument=address)
        print("<------- cut here -------", file=sys.stderr, flush=True)
        forward_output(port)


def decode_load_address(payload):
    magic, _platform, address, _board = HEADER.unpack_from(payload, HEADER_OFFSET)
    if magic != HEADER_MAGIC:
        sys.exit("payload has no OMAP310 boot header")
    return address


def find_info(data):
    for offset in range(len(data) - INFO.size - 4 + 1):
        frame = data[offset:offset + INFO.size]
        (crc,) = struct.unpack_from("<I", data, offset + INFO.size)
        version, _features, max_payload_size = INFO.unpack(frame)
        if version == PROTOCOL_VERSION and crc == zlib.crc32(frame):
            return max_payload_size
    return None


def connect(port):
    """Ask for the BSL info until it answers; with -W the first request also starts the CPU."""
    deadline = time.monotonic() + CONNECT_TIMEOUT_S
    while time.monotonic() < deadline:
        port.write(encode_request(COMMAND_HELLO, 0, b"", b""))
        time.sleep(HELLO_INTERVAL_S)
        max_payload_size = find_info(port.read(port.in_waiting))
        if max_payload_size:
            port.reset_input_buffer()
            return max_payload_size
    sys.exit("no answer from the BSL")


def encode_request(command, address, memory, payload, argument=0):
    header = REQUEST.pack(command, ENCODING_RAW, len(payload), address, len(memory), zlib.crc32(memory), argument)
    return bytes([SYNC]) + header + struct.pack("<I", zlib.crc32(header)) + payload


def send_request(port, command, address, memory, payload, argument=0):
    port.write(encode_request(command, address, memory, payload, argument))
    status = port.read(1)
    if status != bytes([STATUS_OK]):
        sys.exit(f"BSL refused the {chr(command)} request at {address:08X}: {status.hex() or 'no answer'}")


def forward_output(port):
    """Print the test output; a USB test moves it to USB after its USB_TEST host command."""
    port.timeout = None
    pending = b""
    while True:
        data = port.read(max(1, port.in_waiting))
        end = data.find(OUTPUT_END)
        data = data if end < 0 else data[:end]
        sys.stdout.buffer.write(data)
        sys.stdout.buffer.flush()
        if end >= 0:
            return
        pending += data
        *lines, pending = pending.split(b"\n")
        if HOST_COMMAND + b"USB_TEST" in lines:
            usbtest.run(os.environ["PMB887X_USB_IP"])
            return


main()
