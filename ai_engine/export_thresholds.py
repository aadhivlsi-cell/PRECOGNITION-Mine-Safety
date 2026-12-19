import numpy as np
import pandas as pd
from sklearn.linear_model import LogisticRegression

def main():
    df = pd.read_csv("ai_engine/mine_dataset.csv")
    X = np.column_stack([
        df["ch4_adc"] / 4095.0,
        df["co_adc"] / 4095.0,
        df["temp_c"] / 60.0,
        df["vib_g"] / 3.0,
    ])
    y = (df["label"] > 0).astype(int)
    model = LogisticRegression()
    model.fit(X, y)
    w = model.coef_[0]
    b = model.intercept_[0]
    print("Paste these weights into firmware/config.h:")
    print(f"const float W_CH4  = {w[0]:.4f}f;")
    print(f"const float W_CO   = {w[1]:.4f}f;")
    print(f"const float W_TEMP = {w[2]:.4f}f;")
    print(f"const float W_VIB  = {w[3]:.4f}f;")
    print(f"const float BIAS   = {b:.4f}f;")

if __name__ == "__main__":
    main()
