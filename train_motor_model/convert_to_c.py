import joblib
from micromlgen import port
from pathlib import Path


# ============================================================
# MOTOR MIND AI - MODEL CONVERTER
# ============================================================

BASE_DIR = Path(__file__).resolve().parent

MODEL_FILE = BASE_DIR / "motor_fault_model.pkl"
OUTPUT_FILE = BASE_DIR / "motor_model.h"


# ============================================================
# LOAD TRAINED MODEL
# ============================================================

print("=" * 60)
print("MOTORMIND AI - MODEL CONVERSION")
print("=" * 60)

print("\nLoading trained model...")

model = joblib.load(MODEL_FILE)

print("Model loaded successfully.")

print("\nModel type:")
print(type(model).__name__)

print("\nTree depth:")
print(model.get_depth())

print("\nNumber of leaves:")
print(model.get_n_leaves())


# ============================================================
# CONVERT TO C
# ============================================================

print("\nConverting Decision Tree to C...")

c_code = port(model)


# ============================================================
# SAVE HEADER
# ============================================================

with open(
    OUTPUT_FILE,
    "w",
    encoding="utf-8"
) as file:

    file.write(c_code)


# ============================================================
# COMPLETE
# ============================================================

print("\n" + "=" * 60)
print("CONVERSION COMPLETE")
print("=" * 60)

print("\nGenerated file:")
print(OUTPUT_FILE)

print("\nThis file will be used by the ESP32:")
print("motor_model.h")