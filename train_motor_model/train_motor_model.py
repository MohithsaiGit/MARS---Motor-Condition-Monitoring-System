import pandas as pd
import joblib

from sklearn.model_selection import train_test_split
from sklearn.tree import DecisionTreeClassifier
from sklearn.metrics import (
    accuracy_score,
    classification_report,
    confusion_matrix
)

# ============================================================
# MOTOR MIND AI - TRAINING AND TESTING
# ============================================================

DATASET_FILE = "MARS_Cleaned_Dataset-1.csv"
MODEL_FILE = "motor_fault_model.pkl"

# IMPORTANT:
# This order must remain exactly the same for ESP32
FEATURES = [
    "vibRMS",
    "vibMean",
    "vibStdDev",
    "currentRMS",
    "currentMean",
    "currentStdDev",
    "RPM",
    "temperature"
]

TARGET = "label"

CLASS_NAMES = {
    0: "NORMAL",
    1: "OVERLOAD",
    2: "OVERHEAT",
    3: "IMBALANCE"
}

TEST_SIZE = 0.20
RANDOM_STATE = 42
MAX_DEPTH = 6


# ============================================================
# 1. LOAD DATASET
# ============================================================

print("=" * 60)
print("MOTORMIND AI - MODEL TRAINING")
print("=" * 60)

data = pd.read_csv(DATASET_FILE)

print("\nDataset loaded successfully")
print("Rows    :", len(data))
print("Columns :", len(data.columns))


# ============================================================
# 2. CHECK REQUIRED COLUMNS
# ============================================================

required_columns = FEATURES + [TARGET]

missing_columns = [
    column for column in required_columns
    if column not in data.columns
]

if missing_columns:
    raise ValueError(
        f"Missing columns: {missing_columns}"
    )

print("\nRequired columns found.")


# ============================================================
# 3. CHECK MISSING VALUES
# ============================================================

missing_values = data[required_columns].isnull().sum()

if missing_values.sum() > 0:
    print("\nMissing values:")
    print(missing_values[missing_values > 0])
    raise ValueError(
        "Dataset contains missing values."
    )

print("No missing values found.")


# ============================================================
# 4. CHECK LABELS
# ============================================================

data[TARGET] = data[TARGET].astype(int)

valid_labels = set(CLASS_NAMES.keys())
actual_labels = set(data[TARGET].unique())

if not actual_labels.issubset(valid_labels):
    raise ValueError(
        f"Unexpected labels found: {sorted(actual_labels)}"
    )

print("\nLabel distribution:")

for label, name in CLASS_NAMES.items():

    count = (data[TARGET] == label).sum()

    print(
        f"{label} = {name:10s} : {count}"
    )


# ============================================================
# 5. PREPARE FEATURES AND TARGET
# ============================================================

X = data[FEATURES]
y = data[TARGET]

print("\nFeature order:")

for i, feature in enumerate(FEATURES):
    print(f"x[{i}] = {feature}")


# ============================================================
# 6. TRAIN / TEST SPLIT
# ============================================================

X_train, X_test, y_train, y_test = train_test_split(
    X,
    y,
    test_size=TEST_SIZE,
    random_state=RANDOM_STATE,
    stratify=y
)

print("\nDataset split:")
print("Training samples :", len(X_train))
print("Testing samples  :", len(X_test))


# ============================================================
# 7. CREATE DECISION TREE
# ============================================================

model = DecisionTreeClassifier(
    max_depth=MAX_DEPTH,
    random_state=RANDOM_STATE
)


# ============================================================
# 8. TRAIN MODEL
# ============================================================

print("\nTraining model...")

model.fit(
    X_train,
    y_train
)

print("Training completed.")

print("Tree depth :", model.get_depth())
print("Tree leaves:", model.get_n_leaves())


# ============================================================
# 9. TEST MODEL
# ============================================================

print("\nTesting model...")

y_pred = model.predict(X_test)

accuracy = accuracy_score(
    y_test,
    y_pred
)

print("\n" + "=" * 60)
print("MODEL TEST RESULTS")
print("=" * 60)

print(
    f"\nTest Accuracy: {accuracy * 100:.2f}%"
)


# ============================================================
# 10. CLASSIFICATION REPORT
# ============================================================

print("\nClassification Report:")

print(
    classification_report(
        y_test,
        y_pred,
        labels=list(CLASS_NAMES.keys()),
        target_names=list(CLASS_NAMES.values()),
        digits=4,
        zero_division=0
    )
)


# ============================================================
# 11. CONFUSION MATRIX
# ============================================================

cm = confusion_matrix(
    y_test,
    y_pred,
    labels=list(CLASS_NAMES.keys())
)

print("\nConfusion Matrix")
print(
    "Rows    = Actual"
)
print(
    "Columns = Predicted\n"
)

print(
    f"{'':12s}"
    f"{'NORMAL':>10s}"
    f"{'OVERLOAD':>10s}"
    f"{'OVERHEAT':>10s}"
    f"{'IMBALANCE':>12s}"
)

for i, row in enumerate(cm):

    print(
        f"{CLASS_NAMES[i]:12s}"
        f"{row[0]:10d}"
        f"{row[1]:10d}"
        f"{row[2]:10d}"
        f"{row[3]:12d}"
    )


# ============================================================
# 12. SAVE TRAINED MODEL
# ============================================================

joblib.dump(
    model,
    MODEL_FILE
)

print("\n" + "=" * 60)
print("MODEL SAVED")
print("=" * 60)

print(
    f"\nSaved as: {MODEL_FILE}"
)

print("\nTraining completed successfully.")

print("\nNext step:")
print("Use convert_to_c.py to create motor_model.h")