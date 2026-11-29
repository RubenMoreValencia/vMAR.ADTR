"""ABI 1.0 bindings: all scientific calculations execute in C23."""

from __future__ import annotations

import ctypes as C
import os
from pathlib import Path

ABI_VERSION = 1 << 16
KERNEL_VERSION = 3 << 8
FEATURES_REQUIRED = 0b111


class VmarADTRError(RuntimeError):
    def __init__(self, status: int, message: str):
        self.status = status
        super().__init__(f"vMAR.ADTR status={status}: {message}")


def _library_candidates():
    user = os.environ.get("VMAR_ADTR_LIBRARY_PATH")
    if user:
        yield Path(user).expanduser()
        return
    root = Path(__file__).resolve().parents[3]
    for folder in (root / "build", root / "build-vmar-adtr"):
        for ext in ("dylib", "so", "dll"):
            yield folder / f"libvmar_adtr.{ext}"


def _utf8(value: str, field: str):
    if not isinstance(value, str) or not value or "\x00" in value:
        raise ValueError(f"{field} must be a nonempty UTF-8 string without NUL")
    return value.encode("utf-8")


class NativeLibrary:
    """Own one loaded shared library and verify its stable ABI handshake."""

    def __init__(self, library_path=None):
        candidates = [Path(library_path)] if library_path else list(_library_candidates())
        errors = []
        self.lib = None
        self.path = None
        for candidate in candidates:
            try:
                self.lib = C.CDLL(str(candidate))
                self.path = str(candidate)
                break
            except OSError as exc:
                errors.append(str(exc))
        if self.lib is None:
            raise VmarADTRError(-1, "shared library not found; build 'make shared' "
                                "and set VMAR_ADTR_LIBRARY_PATH. " + "; ".join(errors[:2]))

        u32, u64, i32 = C.c_uint32, C.c_uint64, C.c_int32
        ptr, cstr = C.c_void_p, C.c_char_p
        self._bind("vmar_adtr_ffi_abi_version", u32, [])
        self._bind("vmar_adtr_ffi_kernel_version", u32, [])
        self._bind("vmar_adtr_ffi_features", u64, [])
        self._bind("vmar_adtr_ffi_pointer_width", u32, [])
        if self.lib.vmar_adtr_ffi_abi_version() != ABI_VERSION:
            raise VmarADTRError(-2, "ABI major/minor mismatch (expected 1.0)")
        if self.lib.vmar_adtr_ffi_kernel_version() < KERNEL_VERSION:
            raise VmarADTRError(-2, "native kernel older than F4 / 0.3.0")
        if self.lib.vmar_adtr_ffi_features() & FEATURES_REQUIRED != FEATURES_REQUIRED:
            raise VmarADTRError(-2, "required native feature flags missing")
        if self.lib.vmar_adtr_ffi_pointer_width() != C.sizeof(C.c_void_p) * 8:
            raise VmarADTRError(-2, "pointer width mismatch")

        self._bind("vmar_adtr_ffi_analyze", i32,
                   [C.POINTER(C.c_double), u64, cstr, cstr, cstr, cstr, C.POINTER(u64)])
        self._bind("vmar_adtr_ffi_release", i32, [u64])
        self._bind("vmar_adtr_ffi_metric", i32, [u64, cstr, C.POINTER(C.c_double)])
        self._bind("vmar_adtr_ffi_copy_text", i32,
                   [u64, cstr, ptr, u64, C.POINTER(u64)])
        self._bind("vmar_adtr_ffi_status_message", i32,
                   [i32, ptr, u64, C.POINTER(u64)])

    def _bind(self, name, restype, args):
        try:
            fn = getattr(self.lib, name)
        except AttributeError as exc:
            raise VmarADTRError(-2, f"missing ABI symbol: {name}") from exc
        fn.restype = restype
        fn.argtypes = args

    def _status_text(self, status: int):
        required = C.c_uint64()
        self.lib.vmar_adtr_ffi_status_message(status, None, 0, C.byref(required))
        buf = C.create_string_buffer(required.value)
        self.lib.vmar_adtr_ffi_status_message(status, buf, len(buf), C.byref(required))
        return buf.value.decode("utf-8")

    def check(self, code: int):
        if code:
            raise VmarADTRError(int(code), self._status_text(int(code)))

    def copy_text(self, handle: int, key: str):
        required = C.c_uint64()
        key_b = _utf8(key, "metric key")
        self.check(self.lib.vmar_adtr_ffi_copy_text(handle, key_b, None, 0,
                                                     C.byref(required)))
        buf = C.create_string_buffer(required.value)
        self.check(self.lib.vmar_adtr_ffi_copy_text(handle, key_b, buf, len(buf),
                                                     C.byref(required)))
        return buf.value.decode("utf-8")


__all__ = ["NativeLibrary", "VmarADTRError", "_utf8"]
