#!/usr/bin/env python3
"""win32emu -- run a 32-bit Windows console tool (PsyQ CC1PSX.EXE & co.) on a
Mac without Rosetta: x86 is emulated by Unicorn (QEMU TCG, native arm64) and
the ~60 KERNEL32 calls the MSVC/Borland CRTs make are implemented here in
Python, the same job Wibo does natively on x86.

    win32emu.py TOOL.EXE [args...]

Paths in arguments are passed through untouched; the Win32 file calls map
'\\' to '/' and drop a leading drive letter, so relative and absolute POSIX
paths both work. Text written by the CRT keeps its CRLF line ends (as under
Wibo). Exit status = the program's ExitProcess code.

Set WIN32EMU_TRACE=1 to log every API call to stderr.
"""
import os
import stat
import struct
import sys
import time

import pefile
from unicorn import (Uc, UcError, UC_ARCH_X86, UC_MODE_32, UC_HOOK_CODE,
                     UC_HOOK_MEM_UNMAPPED, UC_PROT_ALL)
from unicorn.x86_const import (UC_X86_REG_EAX, UC_X86_REG_ESP, UC_X86_REG_EIP,
                               UC_X86_REG_GDTR, UC_X86_REG_FS, UC_X86_REG_SS,
                               UC_X86_REG_EBP)

TRACE = os.environ.get("WIN32EMU_TRACE") == "1"

# ---- memory layout ---------------------------------------------------------
STUB_BASE = 0x00010000          # one 'ret N' stub per import
STUB_SIZE = 0x00010000
GDT_BASE = 0x00030000
TEB_BASE = 0x00031000
PEB_BASE = 0x00032000
DATA_BASE = 0x00040000          # command line, env block, misc strings
DATA_SIZE = 0x00040000
STACK_TOP = 0x08000000
STACK_SIZE = 0x01000000         # 16 MB
HEAP_BASE = 0x10000000          # HeapAlloc bump region (1.5 GB)
HEAP_SIZE = 0x60000000
VA_BASE = 0x70000000            # VirtualAlloc region (256 MB)
VA_SIZE = 0x10000000
PAGE = 0x1000

INVALID = 0xFFFFFFFF


def u32(x):
    return x & 0xFFFFFFFF


def gdt_entry(base, limit, access, flags):
    v = limit & 0xFFFF
    v |= (base & 0xFFFFFF) << 16
    v |= (access & 0xFF) << 40
    v |= ((limit >> 16) & 0xF) << 48
    v |= (flags & 0xF) << 52
    v |= ((base >> 24) & 0xFF) << 56
    return struct.pack("<Q", v)


class Exit(Exception):
    def __init__(self, code):
        self.code = code


class Emu:
    def __init__(self, exe, argv):
        self.exe = os.path.abspath(exe)
        self.argv = argv
        self.uc = Uc(UC_ARCH_X86, UC_MODE_32)
        self.last_error = 0
        self.handles = {}           # handle -> dict(kind=..., fd=...)
        self.next_handle = 0x100
        self.heap_ptr = HEAP_BASE
        self.heap_sizes = {}
        self.heap_free = {}         # size -> [addr]
        self.va_ptr = VA_BASE
        self.committed = set()      # committed page numbers inside VA region
        self.tls = {}
        self.next_tls = 0
        self.data_ptr = DATA_BASE
        self.stubs = {}             # addr -> (name, nargs|None)
        self.exit_code = None
        self.find_handles = {}
        self._setup_memory()
        self._load_pe()
        self._setup_teb()
        self._std_handles()

    # ---- helpers -----------------------------------------------------------
    def rd(self, addr, n):
        return bytes(self.uc.mem_read(addr, n))

    def wr(self, addr, data):
        self.uc.mem_write(addr, bytes(data))

    def rd32(self, addr):
        return struct.unpack("<I", self.rd(addr, 4))[0]

    def wr32(self, addr, v):
        self.wr(addr, struct.pack("<I", u32(v)))

    def wr16(self, addr, v):
        self.wr(addr, struct.pack("<H", v & 0xFFFF))

    def cstr(self, addr, maxlen=4096):
        if not addr:
            return None
        out = bytearray()
        while len(out) < maxlen:
            chunk = self.rd(addr + len(out), 64)
            i = chunk.find(b"\0")
            if i >= 0:
                out += chunk[:i]
                break
            out += chunk
        return out.decode("latin-1")

    def wstr(self, addr, n=None):
        out = []
        i = 0
        while n is None or i < n:
            c = struct.unpack("<H", self.rd(addr + 2 * i, 2))[0]
            if n is None and c == 0:
                break
            out.append(chr(c))
            i += 1
        return "".join(out)

    def alloc_data(self, data, align=4):
        self.data_ptr = (self.data_ptr + align - 1) & ~(align - 1)
        a = self.data_ptr
        self.wr(a, data)
        self.data_ptr += len(data)
        if self.data_ptr > DATA_BASE + DATA_SIZE:
            raise RuntimeError("win32emu: data area exhausted")
        return a

    @staticmethod
    def host_path(p):
        """Windows path -> host path, Wibo/Wine style: drive Z:\\ is the host
        root "/", so Z:\\Users\\x.s is /Users/x.s (other drive letters are
        treated the same). A bare root-level name that does not exist (the
        CRT's tmpnam() "\\ctaNNNN") goes to the host temp dir instead."""
        p = p.replace("\\", "/")
        while "//" in p:
            p = p.replace("//", "/")
        if len(p) >= 2 and p[1] == ":":
            p = p[2:] or "/"
        if p.startswith("/") and p.count("/") == 1 and not os.path.exists(p):
            import tempfile
            return os.path.join(tempfile.gettempdir(), "win32emu-" + p[1:])
        return p

    def new_handle(self, **kw):
        h = self.next_handle
        self.next_handle += 4
        self.handles[h] = kw
        return h

    # ---- setup -------------------------------------------------------------
    def _setup_memory(self):
        uc = self.uc
        uc.mem_map(STUB_BASE, STUB_SIZE, UC_PROT_ALL)
        uc.mem_map(GDT_BASE, 0x10000, UC_PROT_ALL)   # GDT + TEB + PEB
        uc.mem_map(DATA_BASE, DATA_SIZE, UC_PROT_ALL)
        uc.mem_map(STACK_TOP - STACK_SIZE, STACK_SIZE, UC_PROT_ALL)
        uc.mem_map(HEAP_BASE, HEAP_SIZE, UC_PROT_ALL)
        uc.mem_map(VA_BASE, VA_SIZE, UC_PROT_ALL)

    def _load_pe(self):
        pe = pefile.PE(self.exe)
        self.pe = pe
        base = pe.OPTIONAL_HEADER.ImageBase
        size = (pe.OPTIONAL_HEADER.SizeOfImage + 0xFFFF) & ~0xFFFF
        self.image_base = base
        self.uc.mem_map(base, size, UC_PROT_ALL)
        self.wr(base, pe.header)
        for s in pe.sections:
            # uninitialised-data sections (Watcom's .bss has a raw size but
            # PointerToRawData 0) stay zero
            if s.PointerToRawData == 0 or (s.Characteristics & 0x80):
                continue
            data = s.get_data()
            if data:
                # raw data past VirtualSize is file padding, not
                # initialised data: the tail of the section is BSS (zero)
                vsize = s.Misc_VirtualSize or len(data)
                self.wr(base + s.VirtualAddress, data[:min(len(data), vsize)])
        stub = STUB_BASE
        for entry in getattr(pe, "DIRECTORY_ENTRY_IMPORT", []):
            dll = entry.dll.decode().upper()
            for imp in entry.imports:
                name = imp.name.decode() if imp.name else f"{dll}#{imp.ordinal}"
                nargs = API_ARGS.get(name)
                if nargs is None:       # cdecl (varargs) or unknown: plain ret
                    code = b"\xC3"
                else:
                    code = b"\xC2" + struct.pack("<H", 4 * nargs)
                self.wr(stub, code)
                self.stubs[stub] = (name, nargs)
                self.wr32(imp.address, stub)
                stub += 4
        self.entry = base + pe.OPTIONAL_HEADER.AddressOfEntryPoint

    def _setup_teb(self):
        uc = self.uc
        # null, flat code, flat data, fs->TEB (ring 0 everywhere: unicorn runs
        # at CPL 0, so the data selectors must be DPL 0 to be loadable)
        gdt = bytes(8)
        gdt += gdt_entry(0, 0xFFFFF, 0x9A, 0xC)
        gdt += gdt_entry(0, 0xFFFFF, 0x92, 0xC)
        gdt += gdt_entry(TEB_BASE, 0xFFF, 0x92, 0x4)
        self.wr(GDT_BASE, gdt)
        uc.reg_write(UC_X86_REG_GDTR, (0, GDT_BASE, len(gdt) - 1, 0))
        uc.reg_write(UC_X86_REG_SS, 2 << 3)
        uc.reg_write(UC_X86_REG_FS, 3 << 3)
        teb = bytearray(0x1000)
        struct.pack_into("<I", teb, 0x00, INVALID)            # SEH chain end
        struct.pack_into("<I", teb, 0x04, STACK_TOP)          # stack base
        struct.pack_into("<I", teb, 0x08, STACK_TOP - STACK_SIZE)
        struct.pack_into("<I", teb, 0x18, TEB_BASE)           # self
        struct.pack_into("<I", teb, 0x20, os.getpid())
        struct.pack_into("<I", teb, 0x24, 1)                  # thread id
        struct.pack_into("<I", teb, 0x2C, TEB_BASE + 0x800)   # TLS array ptr
        struct.pack_into("<I", teb, 0x30, PEB_BASE)
        self.wr(TEB_BASE, teb)
        peb = bytearray(0x1000)
        struct.pack_into("<I", peb, 0x08, self.image_base)
        self.wr(PEB_BASE, peb)

    def _std_handles(self):
        self.std = {}
        for n, fd in ((-10, 0), (-11, 1), (-12, 2)):
            self.std[u32(n)] = self.new_handle(kind="file", fd=fd, std=True)

    # ---- run ---------------------------------------------------------------
    def run(self):
        uc = self.uc
        uc.hook_add(UC_HOOK_CODE, self._on_stub, begin=STUB_BASE, end=STUB_BASE + STUB_SIZE - 1)
        uc.hook_add(UC_HOOK_MEM_UNMAPPED, self._on_unmapped)
        esp = STACK_TOP - 0x100
        esp -= 4
        self.wr32(esp, STUB_BASE + STUB_SIZE - 4)     # return from entry -> exit
        self.wr(STUB_BASE + STUB_SIZE - 4, b"\xF4")  # hlt
        uc.reg_write(UC_X86_REG_ESP, esp)
        uc.reg_write(UC_X86_REG_EBP, 0)
        try:
            uc.emu_start(self.entry, STUB_BASE + STUB_SIZE - 4)
        except UcError as e:
            if self.exit_code is None:
                eip = uc.reg_read(UC_X86_REG_EIP)
                sys.stderr.write(f"win32emu: CPU fault {e} at eip={eip:#x}\n")
                return 3
        if self.exit_code is None:
            self.exit_code = uc.reg_read(UC_X86_REG_EAX)
        for h in list(self.handles.values()):
            if h.get("kind") == "file" and not h.get("std"):
                try:
                    os.close(h["fd"])
                except OSError:
                    pass
        return self.exit_code

    def _on_unmapped(self, uc, access, addr, size, value, data):
        eip = uc.reg_read(UC_X86_REG_EIP)
        sys.stderr.write(f"win32emu: unmapped access {addr:#x} (size {size}) at eip={eip:#x}\n")
        return False

    def _on_stub(self, uc, addr, size, data):
        ent = self.stubs.get(addr)
        if ent is None:
            return
        name, nargs = ent
        esp = uc.reg_read(UC_X86_REG_ESP)
        n = nargs if nargs is not None else 8
        args = struct.unpack(f"<{n}I", self.rd(esp + 4, 4 * n)) if n else ()
        fn = getattr(self, "k_" + name, None)
        if fn is None:
            sys.stderr.write(f"win32emu: unimplemented API {name}\n")
            uc.emu_stop()
            self.exit_code = 4
            return
        try:
            ret = fn(*args[:nargs] if nargs is not None else args)
        except Exit as e:
            self.exit_code = e.code
            uc.emu_stop()
            return
        if TRACE:
            sys.stderr.write(f"[api] {name}{tuple(hex(a) for a in args[:n])} -> "
                             f"{ret if ret is None else hex(u32(ret))}\n")
        uc.reg_write(UC_X86_REG_EAX, u32(ret or 0))

    # ---- KERNEL32: process / environment -----------------------------------
    def k_GetVersion(self):
        return 0x0A280105           # NT 5.1 build 2600

    def k_GetCommandLineA(self):
        if not hasattr(self, "_cmdline"):
            def q(a):
                return f'"{a}"' if (" " in a or "\t" in a or not a) else a
            line = " ".join(q(a) for a in [self.exe_name()] + self.argv)
            self._cmdline = self.alloc_data(line.encode("latin-1") + b"\0")
        return self._cmdline

    def exe_name(self):
        return os.path.basename(self.exe)

    def k_GetEnvironmentStrings(self):
        if not hasattr(self, "_env"):
            self._env = self.alloc_data(b"PATH=C:\\\0\0\0")
        return self._env

    k_GetEnvironmentStringsA = k_GetEnvironmentStrings

    def k_GetEnvironmentStringsW(self):
        if not hasattr(self, "_envw"):
            self._envw = self.alloc_data("PATH=C:\\\0\0\0".encode("utf-16-le"))
        return self._envw

    def k_FreeEnvironmentStringsA(self, p):
        return 1

    def k_FreeEnvironmentStringsW(self, p):
        return 1

    def k_SetEnvironmentVariableA(self, name, val):
        return 1

    def k_GetStartupInfoA(self, p):
        self.wr(p, bytes(68))
        self.wr32(p, 68)
        return 0

    def k_GetModuleFileNameA(self, hmod, buf, size):
        s = ("Z:" + self.exe.replace("/", "\\")).encode("latin-1")[: max(size - 1, 0)]
        self.wr(buf, s + b"\0")
        return len(s)

    def k_GetModuleHandleA(self, name):
        if not name:
            return self.image_base
        return 0x7FF00000 if self.cstr(name).lower().startswith("kernel32") else 0

    def k_LoadLibraryA(self, name):
        return 0

    def k_GetProcAddress(self, h, name):
        return 0

    def k_ExitProcess(self, code):
        raise Exit(code)

    def k_TerminateProcess(self, h, code):
        raise Exit(code)

    def k_ExitThread(self, code):
        raise Exit(code)

    def k_GetCurrentProcess(self):
        return INVALID

    def k_GetCurrentProcessId(self):
        return os.getpid()

    def k_GetCurrentThread(self):
        return 0xFFFFFFFE

    def k_GetCurrentThreadId(self):
        return 1

    def k_GetLastError(self):
        return self.last_error

    def k_SetConsoleCtrlHandler(self, fn, add):
        return 1

    def k_SetHandleCount(self, n):
        return n

    def k_UnhandledExceptionFilter(self, p):
        return 0

    def k_RtlUnwind(self, frame, target_ip, rec, retval):
        # unwind the SEH chain to `frame` without calling handlers
        if frame:
            self.wr32(TEB_BASE, frame)
        return 0

    def k_GetTickCount(self):
        return int(time.monotonic() * 1000) & 0xFFFFFFFF

    def k_GetActiveWindow(self):
        return 0

    # threads / sync (single-threaded stand-ins)
    def k_TlsAlloc(self):
        i = self.next_tls
        self.next_tls += 1
        return i

    def k_TlsFree(self, i):
        return 1

    def k_TlsGetValue(self, i):
        self.last_error = 0
        return self.tls.get(i, 0)

    def k_TlsSetValue(self, i, v):
        self.tls[i] = v
        return 1

    def k_CreateEventA(self, a, b, c, d):
        return self.new_handle(kind="event")

    def k_CreateMutexA(self, a, b, c):
        return self.new_handle(kind="mutex")

    def k_SetEvent(self, h):
        return 1

    def k_ReleaseMutex(self, h):
        return 1

    def k_WaitForSingleObject(self, h, ms):
        return 0

    def k_CreateThread(self, *a):
        sys.stderr.write("win32emu: CreateThread not supported\n")
        return 0

    # ---- console -----------------------------------------------------------
    def k_GetConsoleMode(self, h, p):
        return 0

    def k_SetConsoleMode(self, h, m):
        return 1

    def k_PeekConsoleInputA(self, h, buf, n, pread):
        if pread:
            self.wr32(pread, 0)
        return 1

    def k_ReadConsoleInputA(self, h, buf, n, pread):
        if pread:
            self.wr32(pread, 0)
        return 1

    def k_WriteConsoleA(self, h, buf, n, pw, res):
        return self.k_WriteFile(h, buf, n, pw, 0)

    # ---- memory ------------------------------------------------------------
    def k_HeapCreate(self, opts, init, maxsz):
        return 0x00DE0000

    def k_HeapDestroy(self, h):
        return 1

    def _heap_alloc(self, size, zero):
        size = max((size + 15) & ~15, 16)
        lst = self.heap_free.get(size)
        if lst:
            a = lst.pop()
            if zero:
                self.wr(a, bytes(size))
        else:
            a = self.heap_ptr
            self.heap_ptr += size
            if self.heap_ptr > HEAP_BASE + HEAP_SIZE:
                self.last_error = 8
                return 0
        self.heap_sizes[a] = size
        return a

    def k_HeapAlloc(self, h, flags, size):
        return self._heap_alloc(size, flags & 8)

    def k_HeapFree(self, h, flags, p):
        size = self.heap_sizes.pop(p, None)
        if size is not None:
            self.heap_free.setdefault(size, []).append(p)
        return 1

    def k_HeapReAlloc(self, h, flags, p, size):
        old = self.heap_sizes.get(p)
        if old is None:
            return self._heap_alloc(size, flags & 8)
        if ((size + 15) & ~15) <= old:
            return p
        if flags & 0x10:            # HEAP_REALLOC_IN_PLACE_ONLY
            return 0
        n = self._heap_alloc(size, flags & 8)
        self.wr(n, self.rd(p, old))
        self.k_HeapFree(h, 0, p)
        return n

    def k_VirtualAlloc(self, addr, size, typ, prot):
        MEM_COMMIT, MEM_RESERVE = 0x1000, 0x2000
        if not addr:
            size_r = (size + 0xFFFF) & ~0xFFFF
            addr = self.va_ptr
            self.va_ptr += size_r
            if self.va_ptr > VA_BASE + VA_SIZE:
                self.last_error = 8
                return 0
        if typ & MEM_COMMIT:
            first = addr // PAGE
            last = (addr + size - 1) // PAGE
            for pg in range(first, last + 1):
                if pg not in self.committed:
                    self.wr(pg * PAGE, bytes(PAGE))
                    self.committed.add(pg)
            return addr
        return addr

    def k_VirtualFree(self, addr, size, typ):
        if typ & 0x4000:            # MEM_DECOMMIT
            first = addr // PAGE
            last = (addr + max(size, 1) - 1) // PAGE
            for pg in range(first, last + 1):
                self.committed.discard(pg)
        return 1

    # ---- files -------------------------------------------------------------
    def _fd(self, h):
        ent = self.handles.get(h)
        return ent["fd"] if ent and ent.get("kind") == "file" else None

    def k_GetStdHandle(self, n):
        return self.std.get(u32(n), INVALID)

    def k_SetStdHandle(self, n, h):
        self.std[u32(n)] = h
        return 1

    def k_GetFileType(self, h):
        fd = self._fd(h)
        if fd is None:
            return 0
        try:
            m = os.fstat(fd).st_mode
        except OSError:
            return 0
        if stat.S_ISCHR(m):
            return 2
        if stat.S_ISFIFO(m) or stat.S_ISSOCK(m):
            return 3
        return 1

    def k_CreateFileA(self, name, access, share, sec, disp, flags, tmpl):
        path = self.host_path(self.cstr(name))
        write = bool(access & 0x40000000)
        read = bool(access & 0x80000000) or not write
        mode = os.O_RDWR if (read and write) else (os.O_WRONLY if write else os.O_RDONLY)
        if disp == 1:
            mode |= os.O_CREAT | os.O_EXCL
        elif disp == 2:
            mode |= os.O_CREAT | os.O_TRUNC
        elif disp == 4:
            mode |= os.O_CREAT
        elif disp == 5:
            mode |= os.O_TRUNC
        if os.path.isdir(path):
            self.last_error = 5
            return INVALID
        try:
            fd = os.open(path, mode, 0o644)
        except FileNotFoundError:
            self.last_error = 2 if disp in (3, 5) else 3
            return INVALID
        except FileExistsError:
            self.last_error = 80
            return INVALID
        except OSError:
            self.last_error = 5
            return INVALID
        self.last_error = 0
        return self.new_handle(kind="file", fd=fd)

    def k_ReadFile(self, h, buf, n, pread, ov):
        fd = self._fd(h)
        if fd is None:
            self.last_error = 6
            return 0
        try:
            data = os.read(fd, n) if n else b""
        except OSError:
            self.last_error = 5
            return 0
        if data:
            self.wr(buf, data)
        if pread:
            self.wr32(pread, len(data))
        return 1

    def k_WriteFile(self, h, buf, n, pw, ov):
        fd = self._fd(h)
        if fd is None:
            self.last_error = 6
            return 0
        data = self.rd(buf, n) if n else b""
        off = 0
        while off < len(data):
            off += os.write(fd, data[off:])
        if pw:
            self.wr32(pw, n)
        return 1

    def k_SetFilePointer(self, h, lo, phigh, method):
        fd = self._fd(h)
        if fd is None:
            self.last_error = 6
            return INVALID
        dist = struct.unpack("<i", struct.pack("<I", lo))[0]
        if phigh:
            hi = struct.unpack("<i", self.rd(phigh, 4))[0]
            dist = (hi << 32) | lo
        try:
            pos = os.lseek(fd, dist, method)
        except OSError:
            self.last_error = 131
            return INVALID
        if phigh:
            self.wr32(phigh, pos >> 32)
        return pos & 0xFFFFFFFF

    def k_SetEndOfFile(self, h):
        fd = self._fd(h)
        os.ftruncate(fd, os.lseek(fd, 0, 1))
        return 1

    def k_FlushFileBuffers(self, h):
        return 1

    def k_CloseHandle(self, h):
        ent = self.handles.pop(h, None)
        if ent and ent.get("kind") == "file" and not ent.get("std"):
            os.close(ent["fd"])
        return 1

    def k_DeleteFileA(self, name):
        try:
            os.unlink(self.host_path(self.cstr(name)))
            return 1
        except OSError:
            self.last_error = 2
            return 0

    def k_MoveFileA(self, a, b):
        try:
            os.rename(self.host_path(self.cstr(a)), self.host_path(self.cstr(b)))
            return 1
        except OSError:
            self.last_error = 2
            return 0

    def k_GetFileAttributesA(self, name):
        p = self.host_path(self.cstr(name))
        if not os.path.exists(p):
            self.last_error = 2
            return INVALID
        return 0x10 if os.path.isdir(p) else 0x80

    @staticmethod
    def win_cwd():
        return "Z:" + os.getcwd().replace("/", "\\")

    def k_GetCurrentDirectoryA(self, size, buf):
        s = self.win_cwd().encode("latin-1")
        if size > len(s):
            self.wr(buf, s + b"\0")
        return len(s)

    def k_SetCurrentDirectoryA(self, p):
        return 1

    def k_GetFullPathNameA(self, name, size, buf, pfile):
        s = self.cstr(name).replace("/", "\\")
        if not (s.startswith("\\") or (len(s) >= 2 and s[1] == ":")):
            s = self.win_cwd().rstrip("\\") + "\\" + s
        elif s.startswith("\\"):
            s = "Z:" + s
        b = s.encode("latin-1")
        if size > len(b):
            self.wr(buf, b + b"\0")
            if pfile:
                i = max(s.rfind("/"), s.rfind("\\"))
                self.wr32(pfile, buf + i + 1)
            return len(b)
        return len(b) + 1

    def k_GetDriveTypeA(self, p):
        return 3

    def k_FindFirstFileA(self, name, data):
        self.last_error = 2
        return INVALID

    def k_FindNextFileA(self, h, data):
        self.last_error = 18
        return 0

    def k_FindClose(self, h):
        return 1

    # ---- time --------------------------------------------------------------
    def k_GetLocalTime(self, p):
        t = time.localtime()
        self.wr(p, struct.pack("<8H", t.tm_year, t.tm_mon, (t.tm_wday + 1) % 7,
                               t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, 0))
        return 0

    def k_GetSystemTime(self, p):
        t = time.gmtime()
        self.wr(p, struct.pack("<8H", t.tm_year, t.tm_mon, (t.tm_wday + 1) % 7,
                               t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, 0))
        return 0

    def k_GetTimeZoneInformation(self, p):
        self.wr(p, bytes(172))
        return 0

    def k_FileTimeToLocalFileTime(self, a, b):
        self.wr(b, self.rd(a, 8))
        return 1

    def k_LocalFileTimeToFileTime(self, a, b):
        self.wr(b, self.rd(a, 8))
        return 1

    def k_FileTimeToSystemTime(self, a, p):
        ft = struct.unpack("<Q", self.rd(a, 8))[0]
        t = time.gmtime(ft / 1e7 - 11644473600)
        self.wr(p, struct.pack("<8H", t.tm_year, t.tm_mon, (t.tm_wday + 1) % 7,
                               t.tm_mday, t.tm_hour, t.tm_min, t.tm_sec, 0))
        return 1

    def k_FileTimeToDosDateTime(self, a, pd, pt):
        self.wr16(pd, 0x21)
        self.wr16(pt, 0)
        return 1

    def k_DosDateTimeToFileTime(self, d, t, p):
        self.wr(p, bytes(8))
        return 1

    # ---- code pages / locale (Latin-1 identity) ----------------------------
    def k_GetACP(self):
        return 1252

    def k_GetOEMCP(self):
        return 437

    def k_GetCPInfo(self, cp, p):
        self.wr(p, struct.pack("<I", 1) + b"?\0" + bytes(12))
        return 1

    def k_MultiByteToWideChar(self, cp, flags, src, n, dst, cch):
        if n == INVALID:
            s = self.cstr(src, 1 << 20) + "\0"
        else:
            s = self.rd(src, n).decode("latin-1")
        if cch == 0:
            return len(s)
        s = s[:cch]
        self.wr(dst, s.encode("utf-16-le"))
        return len(s)

    def k_WideCharToMultiByte(self, cp, flags, src, n, dst, cb, defc, pused):
        if n == INVALID:
            s = self.wstr(src) + "\0"
        else:
            s = self.wstr(src, n)
        b = s.encode("latin-1", "replace")
        if cb == 0:
            return len(b)
        b = b[:cb]
        self.wr(dst, b)
        if pused:
            self.wr32(pused, 0)
        return len(b)

    @staticmethod
    def _ctype1(ch):
        c = ord(ch)
        f = 0
        if ch.isupper():
            f |= 0x001
        if ch.islower():
            f |= 0x002
        if ch.isdigit() and c < 128:
            f |= 0x004
        if ch in " \t\n\r\v\f":
            f |= 0x008
        if 33 <= c < 127 and not ch.isalnum():
            f |= 0x010
        if c < 32 or c == 127:
            f |= 0x020
        if ch == " " or ch == "\t":
            f |= 0x040
        if ch in "0123456789abcdefABCDEF":
            f |= 0x080
        if ch.isalpha():
            f |= 0x100
        return f

    def k_GetStringTypeW(self, info, src, n, out):
        s = self.wstr(src) if n == INVALID else self.wstr(src, n)
        self.wr(out, b"".join(struct.pack("<H", self._ctype1(ch)) for ch in s))
        return 1

    def k_GetStringTypeA(self, lcid, info, src, n, out):
        s = self.cstr(src) if n == INVALID else self.rd(src, n).decode("latin-1")
        self.wr(out, b"".join(struct.pack("<H", self._ctype1(ch)) for ch in s))
        return 1

    def _lcmap(self, flags, s):
        if flags & 0x200:
            s = s.upper()
        elif flags & 0x100:
            s = s.lower()
        return s

    def k_LCMapStringW(self, lcid, flags, src, n, dst, cch):
        s = self.wstr(src) + "\0" if n == INVALID else self.wstr(src, n)
        s = self._lcmap(flags, s)
        if cch == 0:
            return len(s)
        self.wr(dst, s[:cch].encode("utf-16-le"))
        return min(len(s), cch)

    def k_LCMapStringA(self, lcid, flags, src, n, dst, cch):
        s = self.cstr(src) + "\0" if n == INVALID else self.rd(src, n).decode("latin-1")
        s = self._lcmap(flags, s)
        if cch == 0:
            return len(s)
        self.wr(dst, s[:cch].encode("latin-1"))
        return min(len(s), cch)

    def _cmp(self, a, b):
        return 1 if a < b else (3 if a > b else 2)

    def k_CompareStringA(self, lcid, flags, s1, n1, s2, n2):
        a = self.cstr(s1) if n1 == INVALID else self.rd(s1, n1).decode("latin-1")
        b = self.cstr(s2) if n2 == INVALID else self.rd(s2, n2).decode("latin-1")
        if flags & 1:
            a, b = a.lower(), b.lower()
        return self._cmp(a, b)

    def k_CompareStringW(self, lcid, flags, s1, n1, s2, n2):
        a = self.wstr(s1) if n1 == INVALID else self.wstr(s1, n1)
        b = self.wstr(s2) if n2 == INVALID else self.wstr(s2, n2)
        if flags & 1:
            a, b = a.lower(), b.lower()
        return self._cmp(a, b)

    # ---- USER32 ------------------------------------------------------------
    def k_wsprintfA(self, buf, fmt, *va):
        f = self.cstr(fmt)
        out, i, ai = [], 0, 0
        while i < len(f):
            c = f[i]
            if c != "%":
                out.append(c)
                i += 1
                continue
            j = i + 1
            while j < len(f) and f[j] in "-+ #0123456789.lh":
                j += 1
            spec, conv = f[i:j], f[j] if j < len(f) else ""
            i = j + 1
            if conv == "%":
                out.append("%")
                continue
            v = va[ai] if ai < len(va) else 0
            ai += 1
            pyspec = spec.replace("l", "").replace("h", "")
            if conv == "s":
                out.append((pyspec + "s") % (self.cstr(v) or ""))
            elif conv in "di":
                out.append((pyspec + "d") % struct.unpack("<i", struct.pack("<I", v))[0])
            elif conv in "uxXc":
                out.append((pyspec + conv) % v)
            else:
                out.append(spec + conv)
        b = "".join(out).encode("latin-1", "replace")
        self.wr(buf, b + b"\0")
        return len(b)


# stdcall argument counts (bytes popped / 4); absent = cdecl
API_ARGS = {
    "CloseHandle": 1, "CreateEventA": 4, "CreateFileA": 7, "CreateMutexA": 3,
    "CreateThread": 6, "DeleteFileA": 1, "DosDateTimeToFileTime": 3,
    "ExitProcess": 1, "ExitThread": 1, "FileTimeToDosDateTime": 3,
    "FileTimeToLocalFileTime": 2, "FindClose": 1, "FindFirstFileA": 2,
    "FindNextFileA": 2, "GetCommandLineA": 0, "GetConsoleMode": 2,
    "GetCurrentDirectoryA": 2, "GetCurrentProcessId": 0, "GetCurrentThread": 0,
    "GetCurrentThreadId": 0, "GetEnvironmentStrings": 0, "GetEnvironmentStringsA": 0,
    "GetFileType": 1, "GetLastError": 0, "GetLocalTime": 1, "GetSystemTime": 1,
    "GetModuleFileNameA": 3, "GetModuleHandleA": 1, "GetProcAddress": 2,
    "GetStdHandle": 1, "GetTickCount": 0, "GetTimeZoneInformation": 1,
    "GetVersion": 0, "LoadLibraryA": 1, "LocalFileTimeToFileTime": 2,
    "MoveFileA": 2, "PeekConsoleInputA": 4, "ReadConsoleInputA": 4,
    "ReadFile": 5, "ReleaseMutex": 1, "SetConsoleCtrlHandler": 2,
    "SetConsoleMode": 2, "SetCurrentDirectoryA": 1, "SetEvent": 1,
    "SetFilePointer": 4, "SetStdHandle": 2, "TlsAlloc": 0, "TlsFree": 1,
    "TlsGetValue": 1, "TlsSetValue": 2, "VirtualAlloc": 4, "VirtualFree": 3,
    "WaitForSingleObject": 2, "WriteConsoleA": 5, "WriteFile": 5,
    "CompareStringA": 6, "CompareStringW": 6, "FileTimeToSystemTime": 2,
    "FlushFileBuffers": 1, "FreeEnvironmentStringsA": 1,
    "FreeEnvironmentStringsW": 1, "GetACP": 0, "GetCPInfo": 2,
    "GetCurrentProcess": 0, "GetDriveTypeA": 1, "GetEnvironmentStringsW": 0,
    "GetFileAttributesA": 1, "GetFullPathNameA": 4, "GetOEMCP": 0,
    "GetStartupInfoA": 1, "GetStringTypeA": 5, "GetStringTypeW": 4,
    "HeapAlloc": 3, "HeapCreate": 3, "HeapDestroy": 1, "HeapFree": 3,
    "HeapReAlloc": 4, "LCMapStringA": 6, "LCMapStringW": 6,
    "MultiByteToWideChar": 6, "RtlUnwind": 4, "SetEndOfFile": 1,
    "SetEnvironmentVariableA": 2, "SetHandleCount": 1, "TerminateProcess": 2,
    "UnhandledExceptionFilter": 1, "WideCharToMultiByte": 8,
    "GetActiveWindow": 0,
}


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    emu = Emu(sys.argv[1], sys.argv[2:])
    sys.stdout.flush()
    code = emu.run()
    sys.exit(code if isinstance(code, int) and 0 <= code < 256 else 1)


if __name__ == "__main__":
    main()
