"""
mask_utils bindet eine externe, in C++ kompilierte Bibliothek zur schnellen Maskenprüfung in Python ein. 
Abhängig vom Betriebssystem wird entweder eine Windows-DLL oder eine Linux/macOS-Shared-Library geladen. 
Es enthält die Funktion check_mask_vs_line_c, die eine binäre Segmentierungsmaske gegen eine Linie prüft. 
Die Python-Funktion check_mask_vs_line(mask, p1, p2) dient dabei als Wrapper: Sie nimmt eine 2D-NumPy-Maske vom 
Typ uint8 sowie zwei Linienpunkte p1 und p2 im Format (x, y) entgegen, bereitet die Daten für den C-Aufruf vor und 
gibt das Ergebnis als Python-Dictionary zurück. Die Klasse LineCheckResult beschreibt die Rückgabestruktur der 
C-Funktion und enthält Informationen darüber, wie viele Maskenpixel unterhalb der Linie liegen, wie 
groß deren Anteil ist und ob überhaupt ein kritischer Linienverstoß erkannt wurde.
"""

import ctypes
import numpy as np
import os
from sys import platform

if platform == "win32":
    lib_path = os.path.join(os.path.dirname(__file__), "mask_utils.dll")  # Windows
else:
    lib_path = os.path.join(os.path.dirname(__file__), "libmask_utils.so")  #Linux/mac

# Sicherstellen, dass die benötigte native Bibliothek vorhanden ist, andernfalls kann die C++-Funktion nicht aus Python aufgerufen werden.
if not os.path.exists(lib_path):
    raise FileNotFoundError("mask_utils Datei wurde nicht gefunden")

mask_utils_lib = ctypes.CDLL(lib_path)


# Rückgabestruktur der C++-Funktion
class LineCheckResult(ctypes.Structure):
    _fields_ = [
        ("pixels_below_line", ctypes.c_int),
        ("total_bottom_pixels", ctypes.c_int),
        ("ratio_below", ctypes.c_float),
        ("any_below", ctypes.c_int),
        ("mostly_above", ctypes.c_int),
    ]


# Definition der Parameterliste der C++-Funktion. ctypes benötigt diese Information, um Python-Daten korrekt an C zu übergeben.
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
    def check_mask_vs_line(mask, p1, p2):
    Wrapper für die C++-Funktion check_mask_vs_line_c.

    Parameter:
    :param dictionary mask: 2D-NumPy-Array vom Typ uint8, typischerweise eine binäre Segmentierungsmaske.
          Werte von 1 markieren Objektpixel, Werte von 0 markieren Hintergrund.
    :param p1: Tupel; erster Punkt der Referenzlinie.
    :param p2: Tupel; zweiter Punkt der Referenzlinie.
    :return: Dictionary mit String und boolean zur Lage der Maske relativ zur Linie.
    """

    # konvertiert Numpy-Array zu flachem 1D C-Array.
    mask_flat = mask.ravel()
    mask_rows, mask_cols = mask.shape 
    

    # Aufruf der C-Funktion.
    result = mask_utils_lib.check_mask_vs_line_c(
        mask_flat, mask_rows, mask_cols, p1[0], p1[1], p2[0], p2[1]
    )

    
    return {
        "pixels_below_line": result.pixels_below_line,
        "total_bottom_pixels": result.total_bottom_pixels,
        "ratio_below": result.ratio_below,
        "any_below": bool(result.any_below),
        "mostly_above": bool(result.mostly_above),
    }
