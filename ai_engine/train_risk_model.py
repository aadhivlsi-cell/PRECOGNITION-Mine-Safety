import joblib
import pandas as pd
from sklearn.model_selection import train_test_split
from sklearn.ensemble import RandomForestClassifier
from sklearn.metrics import classification_report, accuracy_score

FEATURES = ["ch4_adc", "co_adc", "temp_c", "vib_g"]

def main():
    df = pd.read_csv("ai_engine/mine_dataset.csv")
    X = df[FEATURES]
    y = df["label"]
    X_train, X_test, y_train, y_test = train_test_split(
        X, y, test_size=0.2, random_state=42, stratify=y
    )
    clf = RandomForestClassifier(n_estimators=60, max_depth=8, random_state=42)
    clf.fit(X_train, y_train)
    y_pred = clf.predict(X_test)
    print(f"Accuracy: {accuracy_score(y_test, y_pred):.4f}")
    print(classification_report(y_test, y_pred, target_names=["SAFE", "WARNING", "CRITICAL"]))
    joblib.dump(clf, "ai_engine/precognition_rf.joblib")
    print("Saved model -> ai_engine/precognition_rf.joblib")

if __name__ == "__main__":
    main()
