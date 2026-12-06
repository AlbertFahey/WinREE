#!/usr/bin/env python3
"""
make_sf [-v] [-f std_file] [file]		(MAKE_SF.SRC)

Makes sensitivity factors: for every element present in both the measured
abundance file (a ".ppm" file, or stdin) and the standard abundance file,
prints  standard_ppm / measured_ppm.

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.

By Albert J. Fahey		Oct. 1993
				CALTECH ION PROBE GROUP
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), ".."))
from winree.common import EOF, CFile  # noqa: E402

verbose = False


def Usage(name):
    print("Usage: %s [-v] [-f std_file] [file]" % name, file=sys.stderr)
    sys.exit(0)


def getdata(fp):
    """Read the "unknown" data file: (date, sample, [(species, abund, error)])."""
    if verbose:
        print("Reading data now ... ", end="")
    date, _ = fp.getline()
    sample, _ = fp.getline()
    Data = []
    line = 1
    while True:
        flag, v = fp.scanf("%s %lf %lf")
        if flag == EOF:
            break
        if flag < 3:
            print("getdata: data read error, line %d" % line, file=sys.stderr)
            sys.exit(-1)
        line += 1
        Data.append(tuple(v))
    if verbose:
        print("Done.")
    return date, sample, Data


def getStdFile(fp):
    """Read in the standard abundances: [(name, ppm)]."""
    if verbose:
        print("Reading standard abundances now ... ", end="")
    R = []
    line = 1
    while True:
        flag, v = fp.scanf("%s %lf")
        if flag == EOF:
            break
        if flag < 2:
            print("getStFile: data read error, line %d" % line, file=sys.stderr)
            sys.exit(-1)
        line += 1
        R.append(tuple(v))
    if verbose:
        print("Done.")
    return R


def main(argv):
    global verbose
    command = os.path.basename(argv[0])
    std_file = "NO FILE SPECIFIED"
    file = None
    i = 1
    while i < len(argv):            # get the command line arguments
        a = argv[i]
        if a.startswith("-"):       # The options
            if a[1:2] == "v":       # Verbose mode
                verbose = True
            elif a[1:2] == "f" and i + 1 < len(argv):   # Standards file.
                i += 1
                std_file = argv[i]
            else:
                Usage(command)
        else:                       # The filename
            if os.access(a, os.R_OK):
                file = a
            else:
                print('%s: cannot access file "%s".' % (command, a), file=sys.stderr)
                sys.exit(-1)
        i += 1

    if file is None:
        fp = CFile.from_string(sys.stdin.read())
    else:
        fp = CFile.open(file)
        if fp is None:
            print('%s: Cannot open file "%s"' % (command, file), file=sys.stderr)
            sys.exit(-1)

    date, sample, Data = getdata(fp)

    if verbose:
        print("Standards file: %s" % std_file)

    sfp = CFile.open(std_file) if os.access(std_file, os.R_OK) else None
    if sfp is None:
        print('%s: Cannot access standards file "%s"' % (command, std_file), file=sys.stderr)
        sys.exit(-1)
    Reference = getStdFile(sfp)

    for species, abund, _error in Data:
        for name, ppm in Reference:
            if name == species:
                print("%-3s\t%10.3f" % (species, ppm / abund))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
