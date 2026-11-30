#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-2.0+
#
# Copyright (c) 2020 Daniel Palmer<daniel@thingy.jp>
#
# Pads the input binary to a multiple of 4, adds
# the load size and checksum (not checked by all IPL versions)
# to make it bootable by the boot ROM or by the vendor IPL.
#
# The header is 16 bytes long:
#
#   0x0  ARM branch instruction
#   0x4  magic, 4 characters
#   0x8  size of the image, 16 bits
#   0xa  chip id, 8 bits
#   0xb  authentication, 8 bits
#   0xc  sum of the 32 bit words after the header
#
# usage: fix_ipl_hdr.py -i <input binary> -o <output binary> [-m <max size>]

import argparse
import struct
import sys

VECTORANDMAGICLEN = 8
HDRLEN = 16
LE32FMT = "<I"
LE16FMT = "<H"


def pad(data):
    padlen = -len(data) % 4
    return data + b'\x00' * padlen


def calc_chksum(data):
    chksum = 0
    step = struct.calcsize(LE32FMT)
    for i in range(HDRLEN, len(data), step):
        chksum += struct.unpack_from(LE32FMT, data, i)[0]

    return chksum & 0xffffffff


def write_output(data, chksum, output):
    with open(output, "wb") as o:
        # write the reset vector and magic
        o.write(data[0:VECTORANDMAGICLEN])
        # write the data length
        o.write(struct.pack(LE16FMT, len(data)))
        # chip id and authentication, not used
        o.write(struct.pack(LE16FMT, 0))
        # write the checksum
        o.write(struct.pack(LE32FMT, chksum))
        o.write(data[HDRLEN:])


def fix(infile, outfile, maxsize):
    with open(infile, "rb") as f:
        data = pad(f.read())

    if len(data) > maxsize:
        sys.exit("%s: %d bytes, the limit is %d" %
                 (infile, len(data), maxsize))

    write_output(data, calc_chksum(data), outfile)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(
        description="Fix checksum and length on a MStar IPL blob")
    parser.add_argument("-i", required=True, help="input file")
    parser.add_argument("-o", required=True, help="output file")
    parser.add_argument("-m", type=lambda x: int(x, 0), default=0xffff,
                        help="maximum size of the image")
    args = parser.parse_args()

    fix(args.i, args.o, args.m)
