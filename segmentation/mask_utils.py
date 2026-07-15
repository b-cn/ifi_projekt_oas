import ctypes
import numpy as np
import os
from sys import platform

if platform == "win32":
    lib_path = os.path.join(os.path.dirname(__file__), "mask_utils.dll")  # Windows
else:
    lib_path = os.path.join(os.path.dirname(__file__), "libmask_utils.so")  #Linux/mac

if not os.path.exists(lib_path):
    raise FileNotFoundError("mask_utils file not found")

mask_utils_lib = ctypes.CDLL(lib_path)


# rückgabestruktur
class LineCheckResult(ctypes.Structure):
    _fields_ = [
        ("pixels_below_line", ctypes.c_int),
        ("total_bottom_pixels", ctypes.c_int),
        ("ratio_below", ctypes.c_float),
        ("any_below", ctypes.c_int),
        ("mostly_above", ctypes.c_int),
    ]


# definiert die cpp-Funktion
mask_utils_lib.check_mask_vs_line_c.argtypes = [
    np.ctypeslib.ndpointer(dtype=np.uint8, flags="C_CONTIGUOUS"),  # mask_data
    ctypes.c_int,  # mask_rows
    ctypes.c_int,  # mask_cols
    ctypes.c_int,  # p1_x
    ctypes.c_int,  # p1_y
    ctypes.c_int,  # p2_x
    ctypes.c_int,  # p2_y
]
mask_utils_lib.check_mask_vs_line_c.restype = LineCheckResult


def check_mask_vs_line(mask, p1, p2):
    """
    Wrapper für die cpp-Funktion
    mask: numpy-Array (2D, uint8)
    p1, p2: Tupel (x, y)
    """
    # konvertiert Numpy-Array zu flachem C-Array 1d
    mask_flat = mask.ravel()
    mask_rows, mask_cols = mask.shape 
    

    # C-Funktion aufrufen
    result = mask_utils_lib.check_mask_vs_line_c(
        mask_flat, mask_rows, mask_cols, p1[0], p1[1], p2[0], p2[1]
    )

    # Ergebnis zu python dictionary konvertieren
    return {
        "pixels_below_line": result.pixels_below_line,
        "total_bottom_pixels": result.total_bottom_pixels,
        "ratio_below": result.ratio_below,
        "any_below": bool(result.any_below),
        "mostly_above": bool(result.mostly_above),
    }
