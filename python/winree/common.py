"""
Shared helpers for the REE analysis programs.

Python translation of the small C utilities that every program used
(getline, fscanf-style parsing, the sq() macro, float rounding) plus a
replacement for the hard-wired "C:\\DATA\\REE_pro" data directory and for
AfxMessageBox().

Copyright (c) 1987   Albert Joseph Fahey.   All Rights Reserved.

This notice must be embedded in or attached to all copies, including
partial copies, of the software or any revisions thereof.
"""
import os
import re
import struct
import sys
from pathlib import Path

EOF = -1
TRUE = 1
FALSE = 0


def sq(x):
    return x * x


def f32(x):
    """Round a Python float to IEEE single precision (C `float`)."""
    return struct.unpack("f", struct.pack("f", x))[0]


# ---------------------------------------------------------------------------
#   User interaction (replaces AfxMessageBox).  The GUI installs Tk dialogs;
#   the command-line default writes to stderr.
# ---------------------------------------------------------------------------
class ConsoleUI:
    def message(self, text):
        print(text.rstrip("\n"), file=sys.stderr)

    def ask_yes_no(self, text):
        """Ask a yes/no question.  Non-interactive runs answer "yes"."""
        if sys.stdin is not None and sys.stdin.isatty():
            ans = input(text.rstrip("\n") + " [y/n] ").strip().lower()
            return ans.startswith("y")
        self.message(text.rstrip("\n") + " -> yes (non-interactive)")
        return True


ui = ConsoleUI()


def set_ui(new_ui):
    global ui
    ui = new_ui


def message_box(text):
    ui.message(text)


def ask_yes_no(text):
    return ui.ask_yes_no(text)


# ---------------------------------------------------------------------------
#   Data directory.  The C code used "C:\DATA\REE_pro" for everything.
#   Here we search, in order, the directories named in $WINREE_DATA_DIR
#   (os.pathsep separated) and then the DATA folders in the source tree.
#   Look-ups are case-insensitive and also try a ".txt" suffix, because the
#   files in this tree were renamed (e.g. "iso_REE" -> "ISO_REE.txt").
# ---------------------------------------------------------------------------
_REPO_ROOT = Path(__file__).resolve().parents[2]
DEFAULT_DATA_DIRS = [
    _REPO_ROOT / "DECONV.SRC" / "DATA",
    _REPO_ROOT / "REE_ABUN.SRC" / "DATA",
    _REPO_ROOT / "NORM.SRC" / "DATA",
]


def data_dirs():
    dirs = []
    env = os.environ.get("WINREE_DATA_DIR")
    if env:
        dirs.extend(Path(d) for d in env.split(os.pathsep) if d)
    dirs.extend(DEFAULT_DATA_DIRS)
    return dirs


def find_data_file(name):
    """Return the path of data file `name`, or None if it is not readable."""
    wanted = {name.lower(), name.lower() + ".txt"}
    for d in data_dirs():
        exact = d / name
        if exact.is_file() and os.access(exact, os.R_OK):
            return exact
        try:
            entries = sorted(os.listdir(d))
        except OSError:
            continue
        for entry in entries:
            p = d / entry
            if entry.lower() in wanted and p.is_file() and os.access(p, os.R_OK):
                return p
    return None


# ---------------------------------------------------------------------------
#   CFile: enough of a C stdio stream to translate getc/getline/fscanf
#   calls one for one, sharing a single read position between them.
# ---------------------------------------------------------------------------
_INT_RE = re.compile(r"[+-]?\d+")
_FLOAT_RE = re.compile(r"[+-]?(?:\d+\.?\d*|\.\d+)(?:[eE][+-]?\d+)?")
_WS = " \t\n\r\v\f"


class CFile:
    def __init__(self, text, name=""):
        self.s = text
        self.pos = 0
        self.name = name

    @classmethod
    def open(cls, path):
        """Open a text file for reading (like fopen(path,"r")); None on failure."""
        try:
            with open(path, "r", encoding="latin-1", newline=None) as fh:
                text = fh.read()
        except OSError:
            return None
        # Like the MS-DOS/Windows C runtime in text mode, a Ctrl-Z marks the
        # end of the file (several of the old data files have junk after it).
        eof = text.find("\x1a")
        if eof >= 0:
            text = text[:eof]
        return cls(text, str(path))

    @classmethod
    def from_string(cls, text):
        return cls(text.replace("\r\n", "\n").replace("\r", "\n"))

    def getc(self):
        if self.pos >= len(self.s):
            return EOF
        c = self.s[self.pos]
        self.pos += 1
        return c

    def getline(self):
        """
        getline(fp,s): read up to newline.  Returns (line, at_eof) where
        at_eof mirrors the C function returning EOF, i.e. the line was
        terminated by end-of-file rather than by '\\n'.
        """
        end = self.s.find("\n", self.pos)
        if end < 0:
            line = self.s[self.pos:]
            self.pos = len(self.s)
            return line, True
        line = self.s[self.pos:end]
        self.pos = end + 1
        return line, False

    def _skip_ws(self):
        while self.pos < len(self.s) and self.s[self.pos] in _WS:
            self.pos += 1

    def scanf(self, fmt):
        """
        A small fscanf: supports %s, %d, %f, %lf, %g, %lg, literal
        characters and whitespace.  Returns (count, values) where count is
        EOF if input ran out before the first conversion, exactly as in C.
        """
        values = []
        i = 0
        while i < len(fmt):
            ch = fmt[i]
            if ch in _WS:
                self._skip_ws()
                i += 1
                continue
            if ch != "%":
                if self.pos >= len(self.s):
                    return (EOF if not values else len(values)), values
                if self.s[self.pos] != ch:
                    return len(values), values
                self.pos += 1
                i += 1
                continue
            # A conversion specification.
            i += 1
            while i < len(fmt) and fmt[i] in "lh":
                i += 1
            conv = fmt[i]
            i += 1
            self._skip_ws()
            if self.pos >= len(self.s):
                return (EOF if not values else len(values)), values
            if conv == "s":
                start = self.pos
                while self.pos < len(self.s) and self.s[self.pos] not in _WS:
                    self.pos += 1
                values.append(self.s[start:self.pos])
            elif conv == "d":
                m = _INT_RE.match(self.s, self.pos)
                if not m:
                    return len(values), values
                self.pos = m.end()
                values.append(int(m.group()))
            elif conv in "feg":
                m = _FLOAT_RE.match(self.s, self.pos)
                if not m:
                    return len(values), values
                self.pos = m.end()
                values.append(float(m.group()))
            else:
                raise ValueError("unsupported scanf conversion %%%s" % conv)
        return len(values), values


def sscanf(text, fmt):
    return CFile(text).scanf(fmt)


def instring(test, string):
    """
    Tests to see if 'test' is contained within 'string' and returns the
    position (1-based) of the first letter of 'test' in 'string', or -1.
    """
    for i in range(len(string)):
        if string[i:i + len(test)] == test:
            return i + 1
    return -1


def cchar(s, k):
    """s[k] as C would see it in a NUL-terminated buffer."""
    return s[k] if k < len(s) else "\0"
