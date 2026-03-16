import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# read randomized quicksort data
df = pd.read_csv("randomized_quicksort_results.csv")

# -------- n log n upper bound --------
n_vals = df["ArraySize"].values
t_vals = df["AvgTime"].values

# estimate scaling constant from large inputs
start_index = int(len(n_vals) * 0.7)

c = np.mean(
    t_vals[start_index:] /
    (n_vals[start_index:] * np.log2(n_vals[start_index:]))
)

# theoretical curve
df["UpperBound"] = 1.15 * c * n_vals * np.log2(n_vals)

# -------- plotting --------
plt.figure(figsize=(10,6))

# actual measured time
plt.plot(df["ArraySize"], df["AvgTime"], marker='o',
         label="Measured Time (Randomized Quick Sort)")

# n log n curve
plt.plot(df["ArraySize"], df["UpperBound"], '--', color='red',
         linewidth=2, label="Theoretical O(n log n) Upper Bound")

plt.title("Randomized Quick Sort on Sorted Input")
plt.xlabel("Array Size (n)")
plt.ylabel("Average Execution Time (seconds)")
plt.grid(True)
plt.legend()

plt.savefig("randomized_quicksort_graph.png")
plt.show()