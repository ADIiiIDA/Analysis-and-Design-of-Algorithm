import pandas as pd
import matplotlib.pyplot as plt
import numpy as np
from scipy.signal import savgol_filter

def generate_minmax_analysis(filename):
    try:
        df = pd.read_csv(filename)
        df = df.sort_values('ArraySize')
    except FileNotFoundError:
        print(f"Error: {filename} not found.")
        return

    # ---------- DATA CLEANING ----------
    rolling_median = df['AvgTime'].rolling(window=15, center=True).median()
    std_dev = df['AvgTime'].rolling(window=15, center=True).std()

    upper_limit = rolling_median + (3 * std_dev)
    df['CleanTime'] = np.where(df['AvgTime'] > upper_limit, upper_limit, df['AvgTime'])

    # Smooth curve
    df['SmoothCurve'] = savgol_filter(df['CleanTime'], window_length=31, polyorder=3)

    # ---------- THEORETICAL UPPER BOUND O(n) ----------
    # constant c estimated from last few points
    k = df['CleanTime'].iloc[-30:].mean() / df['ArraySize'].iloc[-30:].mean()
    df['TheoreticalUpperBound'] = (k * 1.15) * df['ArraySize']

    # ---------- PLOT ----------
    plt.style.use('seaborn-v0_8-muted')
    plt.figure(figsize=(12, 7), dpi=120)

    # Raw points
    plt.scatter(df['ArraySize'], df['AvgTime'],
                color='#3498db', s=10, alpha=0.35,
                label='Measured Data (Raw)')

    # Smoothed trend
    plt.plot(df['ArraySize'], df['SmoothCurve'],
             color='#2ecc71', linewidth=3,
             label='Actual Performance Trend')

    # O(n) upper bound
    plt.plot(df['ArraySize'], df['TheoreticalUpperBound'],
             color='#e74c3c', linestyle='--', linewidth=3,
             label='Theoretical Upper Bound O(n)')

    plt.title('Minimum–Maximum Algorithm: Time Complexity Analysis', fontsize=15, fontweight='bold')
    plt.xlabel('Array Size (n)')
    plt.ylabel('Average Execution Time (seconds)')
    plt.ticklabel_format(style='sci', axis='y', scilimits=(0,0))
    plt.grid(True, linestyle=':', alpha=0.6)
    plt.legend()

    plt.savefig('minmax_time_complexity.png', bbox_inches='tight')
    plt.show()

if __name__ == "__main__":
    generate_minmax_analysis('minmax_results.csv')
