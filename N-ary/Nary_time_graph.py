import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from scipy.signal import savgol_filter

def plot_k_curve(filename):

    # Read CSV
    df = pd.read_csv(filename)
    df = df.sort_values('K')

    # --- Light smoothing (small dataset!) ---
    # window must be odd and < number of points
    window = 7
    if len(df) < 7:
        window = 5

    df['SmoothTime'] = savgol_filter(df['AvgTime'], window_length=window, polyorder=2)

    # --- Plot ---
    plt.figure(figsize=(12,7))

    # Raw points
    plt.scatter(df['K'], df['AvgTime'], color='steelblue', s=40, label="Measured Time", zorder=3)

    # Smoothed curve (U-shape visible)
    plt.plot(df['K'], df['SmoothTime'], color='darkred', linewidth=3, label="Trend (U-curve)", zorder=4)

    # Mark minimum point (very important)
    min_idx = df['AvgTime'].idxmin()
    best_k = df.loc[min_idx, 'K']
    best_time = df.loc[min_idx, 'AvgTime']

    plt.scatter(best_k, best_time, color='green', s=120, zorder=5,
                label=f'Optimal k ≈ {int(best_k)}')

    plt.title("N-ary Search: Time vs Number of Partitions (k)")
    plt.xlabel("Number of partitions (k)")
    plt.ylabel("Average Search Time (seconds)")
    plt.grid(True, linestyle=':')
    plt.legend()

    plt.savefig("nary_k_u_curve.png", bbox_inches='tight')
    plt.show()


plot_k_curve("nary_k_results.csv")
