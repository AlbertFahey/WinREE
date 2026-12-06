#!/usr/bin/env python3
"""
newref -f Factor filename		(REE_ABUN.SRC/NEWREF.CPP)

Multiplies every value in a "name value" file (e.g. a sensitivity factor
file) by Factor and prints the result.

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.
"""
import os
import struct
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from winree.common import EOF, CFile  # noqa: E402


def f32(x):
    return struct.unpack("f", struct.pack("f", x))[0]


def usage(name):
    print("Usage: %s -f (Factor) filename" % name, file=sys.stderr)


def main(argv):
    Factor = None
    filename = None
    i = 1
    while i < len(argv):
        if argv[i].startswith("-"):
            if argv[i][1:2] == "f" and i + 1 < len(argv):
                i += 1
                Factor = f32(float(argv[i]))
            else:
                usage(argv[0])
                return 0
        else:
            if not os.access(argv[i], os.R_OK):
                print("Cannot access file %s" % argv[i], file=sys.stderr)
                return 0
            filename = argv[i]
        i += 1
    if Factor is None or filename is None:
        usage(argv[0])
        return 0

    fp = CFile.open(filename)
    if fp is None:
        print("Cannot open file %s" % filename, file=sys.stderr)
        return 0
    while True:
        n, v = fp.scanf("%s %f")
        if n == EOF or n < 2:
            break
        print("%s\t%.4f" % (v[0], f32(Factor * f32(v[1]))))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
