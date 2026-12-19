import numpy as np
import pandas as pd

def generate_dataset(n_samples=1800, seed=42):
    rng = np.random.default_rng(seed)
    n_safe = int(n_samples * 0.60)
    n_warn = int(n_samples * 0.25)
    n_crit = n_samples - n_safe - n_warn

    def make_class(count, ch4_mu, ch4_sd, co_mu, co_sd, temp_mu, temp_sd, vib_mu, vib_sd, label):
        return pd.DataFrame({
            "ch4_adc": np.clip(rng.normal(ch4_mu, ch4_sd, count), 200, 4095).astype(int),
            "co_adc": np.clip(rng.normal(co_mu, co_sd, count), 200, 4095).astype(int),
            "temp_c": np.clip(rng.normal(temp_mu, temp_sd, count), 18.0, 60.0).round(1),
            "vib_g": np.clip(rng.normal(vib_mu, vib_sd, count), 0.05, 4.0).round(2),
            "label": label
        })

    df = pd.concat([
        make_class(n_safe, 750, 220, 650, 180, 29.0, 3.0, 0.35, 0.15, 0),
        make_class(n_warn, 1850, 250, 1750, 220, 39.5, 2.5, 1.55, 0.25, 1),
        make_class(n_crit, 2900, 380, 2750, 350, 47.0, 3.5, 2.65, 0.40, 2),
    ], ignore_index=True)
    return df.sample(frac=1.0, random_state=seed).reset_index(drop=True)

if __name__ == "__main__":
    df = generate_dataset()
    df.to_csv("ai_engine/mine_dataset.csv", index=False)
    print(f"Generated {len(df)} rows -> ai_engine/mine_dataset.csv")
    print(df["label"].value_counts().sort_index())
