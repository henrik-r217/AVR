#!/usr/bin/env python3
"""
set_pwm.py

Ubuntu CLI for Digispark USB PWM controller.

Examples:

    ./set_pwm.py 0
    ./set_pwm.py 128
    ./set_pwm.py 255

    ./set_pwm.py --percent 50
    ./set_pwm.py --get
    ./set_pwm.py --ping
    ./set_pwm.py --ramp 0 255 5

Protocol:

    Vendor ID:  0x16c0
    Product ID: 0x05dc

    REQ_SET_PWM = 1
    REQ_GET_PWM = 2
    REQ_PING    = 3
"""

import argparse
import sys
import time

import usb.core
import usb.util

"""
VID = 0x16C0
PID = 0x05DC
"""
VID = 0x16D0
PID = 0x0753


REQ_SET_PWM = 1
REQ_GET_PWM = 2
REQ_PING = 3


def find_device():
    dev = usb.core.find(idVendor=VID, idProduct=PID)
    if dev is None:
        raise RuntimeError(
            "Digispark PWM device not found. "
            "Check USB connection, firmware, and udev permissions."
        )

    try:
        dev.set_configuration()
    except usb.core.USBError:
        # Often harmless if already configured.
        pass

    return dev


def set_pwm(dev, value):
    value = int(value)

    if value < 0 or value > 255:
        raise ValueError("PWM value must be in range 0..255")

    # 0x40 = host-to-device | vendor | device
    dev.ctrl_transfer(
        bmRequestType=0x40,
        bRequest=REQ_SET_PWM,
        wValue=value,
        wIndex=0,
        data_or_wLength=None,
    )


def get_pwm(dev):
    # 0xC0 = device-to-host | vendor | device
    data = dev.ctrl_transfer(
        bmRequestType=0xC0,
        bRequest=REQ_GET_PWM,
        wValue=0,
        wIndex=0,
        data_or_wLength=1,
    )

    return int(data[0])


def ping(dev):
    data = dev.ctrl_transfer(
        bmRequestType=0xC0,
        bRequest=REQ_PING,
        wValue=0,
        wIndex=0,
        data_or_wLength=1,
    )

    return int(data[0])


def percent_to_pwm(percent):
    percent = float(percent)

    if percent < 0.0 or percent > 100.0:
        raise ValueError("Percent must be in range 0..100")

    return int(round((percent / 100.0) * 255.0))


def main():
    parser = argparse.ArgumentParser(
        description="Control Digispark PWM output from Ubuntu."
    )

    parser.add_argument(
        "value",
        nargs="?",
        type=int,
        help="PWM duty value, 0..255",
    )

    parser.add_argument(
        "--percent",
        type=float,
        help="Set PWM duty in percent, 0..100",
    )

    parser.add_argument(
        "--get",
        action="store_true",
        help="Read current PWM value",
    )

    parser.add_argument(
        "--ping",
        action="store_true",
        help="Ping device",
    )

    parser.add_argument(
        "--ramp",
        nargs=3,
        metavar=("START", "STOP", "STEP"),
        type=int,
        help="Ramp PWM from START to STOP using STEP",
    )

    parser.add_argument(
        "--delay",
        type=float,
        default=0.02,
        help="Delay between ramp steps in seconds, default 0.02",
    )

    args = parser.parse_args()

    try:
        dev = find_device()

        if args.ping:
            result = ping(dev)
            print(f"PING response: 0x{result:02X}")
            return 0

        if args.get:
            value = get_pwm(dev)
            print(value)
            return 0

        if args.percent is not None:
            value = percent_to_pwm(args.percent)
            set_pwm(dev, value)
            print(f"PWM set to {value} / 255 ({args.percent:.1f}%)")
            return 0

        if args.ramp is not None:
            start, stop, step = args.ramp

            if step == 0:
                raise ValueError("STEP must not be 0")

            if start < 0 or start > 255 or stop < 0 or stop > 255:
                raise ValueError("START and STOP must be in range 0..255")

            if start < stop and step < 0:
                step = -step

            if start > stop and step > 0:
                step = -step

            value = start

            while True:
                set_pwm(dev, value)
                print(value)
                sys.stdout.flush()

                if value == stop:
                    break

                next_value = value + step

                if step > 0 and next_value > stop:
                    next_value = stop

                if step < 0 and next_value < stop:
                    next_value = stop

                value = next_value
                time.sleep(args.delay)

            return 0

        if args.value is None:
            parser.print_help()
            return 1

        set_pwm(dev, args.value)
        print(f"PWM set to {args.value} / 255")
        return 0

    except Exception as e:
        print(f"Error: {e}", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
