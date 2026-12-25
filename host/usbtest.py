"""Host side of the USB function tests: read the test output from USB and run the transfers it asks for.

The test device has a vendor interface with bulk endpoints: EP1 IN and EP2 OUT carry test data, EP3 IN the test
output, EP4 OUT the host answer. The test asks for a transfer with a line

    # HOST-CMD: USB_TRANSFER OPERATION ENDPOINT SIZE

and waits for the answer on EP4: K when the transfer went as expected, N otherwise. Transfer data follows
usb_test_fill() of the test; for ENDPOINT_STATUS, SIZE is the expected GET_STATUS value of the endpoint. IN_ZLP
asks for more than SIZE bytes, so only a short or zero-length packet after SIZE bytes ends it.
"""

import sys

from usbip import DIR_IN, Stall, UsbIpClient

ATTACH_TIMEOUT_S = 10
OUTPUT_ENDPOINT = 3
ANSWER_ENDPOINT = 4
OUTPUT_PACKET = 64
BULK_PACKET = 64
OUTPUT_END = 0
TRANSFER_COMMAND = b"# HOST-CMD: USB_TRANSFER "
ANSWER_OK = b"K"
ANSWER_FAILED = b"N"
VENDOR_REQUEST = 0x51
VENDOR_VALUE = 0x1234
VENDOR_INDEX = 0x5678
VENDOR_IN = 0xC0
VENDOR_OUT = 0x40
ENDPOINT_OUT = 0x02
ENDPOINT_IN = 0x82
USB_REQ_GET_STATUS = 0
USB_REQ_CLEAR_FEATURE = 1
ENDPOINT_HALT = 0


def run(address):
    usb = UsbIpClient.attach(address, ATTACH_TIMEOUT_S)
    usb.bulk_out(ANSWER_ENDPOINT, ANSWER_OK)
    pending = b""
    while True:
        data = usb.wait(usb.submit(OUTPUT_ENDPOINT, DIR_IN, length=OUTPUT_PACKET))
        end = data.find(OUTPUT_END)
        data = data if end < 0 else data[:end]
        sys.stdout.buffer.write(data)
        sys.stdout.buffer.flush()
        if end >= 0:
            usb.close()
            return
        pending += data
        *lines, pending = pending.split(b"\n")
        for line in lines:
            if line.startswith(TRANSFER_COMMAND):
                is_ok = transfer(usb, line[len(TRANSFER_COMMAND):].decode().split())
                usb.bulk_out(ANSWER_ENDPOINT, ANSWER_OK if is_ok else ANSWER_FAILED)


def fill(endpoint, size):
    return bytes((i * 37 + (i >> 8) + 0x53 + endpoint) & 0xFF for i in range(size))


def transfer(usb, arguments):
    """Run one transfer; a stall is the expected result only of the STALL operations."""
    operation, endpoint, size = arguments[0], int(arguments[1]), int(arguments[2])
    try:
        if operation == "IN":
            return usb.bulk_in(endpoint, size) == fill(endpoint, size)
        if operation == "IN_ZLP":
            return usb.bulk_in(endpoint, size + BULK_PACKET) == fill(endpoint, size)
        if operation == "OUT":
            usb.bulk_out(endpoint, fill(endpoint, size))
            return True
        if operation == "CONTROL_IN":
            return usb.control_in(VENDOR_IN, VENDOR_REQUEST, VENDOR_VALUE, VENDOR_INDEX, size) == fill(0, size)
        if operation == "CONTROL_OUT":
            usb.control_out(VENDOR_OUT, VENDOR_REQUEST, VENDOR_VALUE, VENDOR_INDEX, fill(0, size))
            return True
        if operation == "CLEAR_HALT":
            usb.control_out(ENDPOINT_OUT, USB_REQ_CLEAR_FEATURE, ENDPOINT_HALT, endpoint, b"")
            return True
        if operation == "ENDPOINT_STATUS":
            return usb.control_in(ENDPOINT_IN, USB_REQ_GET_STATUS, 0, endpoint, 2) == size.to_bytes(2, "little")
        if operation == "STALL_IN":
            usb.bulk_in(endpoint, size)
            return False
        if operation == "STALL_CONTROL_IN":
            usb.control_in(VENDOR_IN, VENDOR_REQUEST, VENDOR_VALUE, VENDOR_INDEX, size)
            return False
    except Stall:
        return operation.startswith("STALL")
    raise RuntimeError(f"unknown USB transfer {operation}")
