"""USB/IP client for the emulator's exported USB device: import it and run control and bulk transfers."""

import socket
import struct
import time

VERSION = 0x0111
BUS_ID = b"1-1"
REQ_IMPORT = 0x8003
REP_IMPORT = 0x0003
CMD_SUBMIT = 1
RET_SUBMIT = 3
DIR_OUT = 0
DIR_IN = 1
STATUS_STALLED = -32

OP_HEADER = struct.Struct(">HHI")
# struct usbip_usb_device: path, busid, busnum, devnum, speed, idVendor, idProduct, bcdDevice, six class bytes.
DEVICE = struct.Struct(">256s32sIIIHHHBBBBBB")
# struct usbip_header_basic and the command or return fields, 48 bytes in all.
SUBMIT = struct.Struct(">IIIIIIIIII8s")
RETURN = struct.Struct(">IIIIIiIIII8x")
SETUP = struct.Struct("<BBHHH")

USB_REQ_SET_CONFIGURATION = 9
IMPORT_RETRY_S = 0.05


class Stall(Exception):
    pass


class UsbIpClient:
    def __init__(self, sock, device_id, configuration):
        self._socket = sock
        self._device_id = device_id
        self._configuration = configuration
        self._sequence = 0
        self._directions = {}
        self._replies = {}

    @classmethod
    def attach(cls, address, timeout_s):
        """Import the device once the emulator's USB host has enumerated it, then configure it."""
        host, _, port = address.rpartition(":")
        deadline = time.monotonic() + timeout_s
        while time.monotonic() < deadline:
            sock = socket.create_connection((host.strip("[]"), int(port)))
            sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            sock.sendall(OP_HEADER.pack(VERSION, REQ_IMPORT, 0) + BUS_ID.ljust(32, b"\0"))
            version, code, status = OP_HEADER.unpack(_read(sock, OP_HEADER.size))
            if version != VERSION or code != REP_IMPORT:
                raise RuntimeError("invalid USB/IP import reply")
            if status == 0:
                fields = DEVICE.unpack(_read(sock, DEVICE.size))
                busnum, devnum, configuration = fields[2], fields[3], fields[11]
                client = cls(sock, (busnum << 16) | devnum, configuration)
                client.control_out(0, USB_REQ_SET_CONFIGURATION, configuration, 0, b"")
                return client
            sock.close()
            time.sleep(IMPORT_RETRY_S)
        raise RuntimeError("the USB device did not enumerate")

    def close(self):
        self._socket.close()

    def submit(self, endpoint, direction, data=b"", length=0, setup=bytes(8)):
        """Start a transfer and return its sequence number; @length is the size of an IN transfer."""
        self._sequence += 1
        size = len(data) if direction == DIR_OUT else length
        header = SUBMIT.pack(CMD_SUBMIT, self._sequence, self._device_id, direction, endpoint, 0, size, 0, 0, 0, setup)
        self._socket.sendall(header + (data if direction == DIR_OUT else b""))
        self._directions[self._sequence] = direction
        return self._sequence

    def wait(self, sequence):
        """Wait for a transfer and return its IN data; replies of other transfers are kept for their waiters.

        A reply carries data only for an IN transfer; its own direction field is not set.
        """
        while sequence not in self._replies:
            fields = RETURN.unpack(_read(self._socket, RETURN.size))
            command, reply_sequence, _device, _direction, _endpoint, status, length = fields[:7]
            if command != RET_SUBMIT:
                raise RuntimeError(f"unexpected USB/IP reply {command}")
            is_in = self._directions.pop(reply_sequence) == DIR_IN
            data = _read(self._socket, length) if is_in else b""
            self._replies[reply_sequence] = (status, data)
        status, data = self._replies.pop(sequence)
        if status == STATUS_STALLED:
            raise Stall()
        if status != 0:
            raise RuntimeError(f"USB transfer failed with status {status}")
        return data

    def control_in(self, request_type, request, value, index, length):
        setup = SETUP.pack(request_type, request, value, index, length)
        return self.wait(self.submit(0, DIR_IN, length=length, setup=setup))

    def control_out(self, request_type, request, value, index, data):
        setup = SETUP.pack(request_type, request, value, index, len(data))
        self.wait(self.submit(0, DIR_OUT, data, setup=setup))

    def bulk_in(self, endpoint, length):
        return self.wait(self.submit(endpoint, DIR_IN, length=length))

    def bulk_out(self, endpoint, data):
        self.wait(self.submit(endpoint, DIR_OUT, data))


def _read(sock, size):
    data = b""
    while len(data) < size:
        chunk = sock.recv(size - len(data))
        if not chunk:
            raise RuntimeError("the USB/IP connection closed")
        data += chunk
    return data
