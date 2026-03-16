# FOR AVERAGE CASE

# import pandas as pd
# import numpy as np
# import matplotlib.pyplot as plt

# df = pd.read_csv("goyal_quicksort_graph.csv")

# # ---- n log n theoretical upper bound ----
# n_vals = df["ArraySize"].values
# t_vals = df["AvgTime"].values

# # estimate constant from larger input sizes
# start_index = int(len(n_vals) * 0.7)

# c = np.mean(
#     t_vals[start_index:] /
#     (n_vals[start_index:] * np.log2(n_vals[start_index:]))
# )

# # create theoretical curve slightly above actual
# df["UpperBound"] = 1.15 * c * n_vals * np.log2(n_vals)

# plt.figure(figsize=(10,6))

# # measured data
# plt.plot(df["ArraySize"], df["AvgTime"], marker='o', label="Measured Time")

# # ADD THIS LINE (missing earlier)
# plt.plot(df["ArraySize"], df["UpperBound"], '--', color='red',
#          linewidth=2, label="Theoretical O(n log n) Upper Bound")

# plt.title("Average Case Analysis: Conventional Quick Sort (Goyal Partition)")
# plt.xlabel("Array Size (n)")
# plt.ylabel("Average Execution Time (seconds)")
# plt.grid(True)

# # ADD THIS (so labels appear)
# plt.legend()

# plt.savefig("goyal_quicksort_graph.png")
# plt.show()

# FOR WORST CASE
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

# Read CSV
df = pd.read_csv("goyal_quicksort(Worst).csv")
df = df.sort_values("ArraySize")

n_vals = df["ArraySize"].values
t_vals = df["AvgTime"].values

# ----------- O(n^2) UPPER BOUND -----------
start_index = int(len(n_vals) * 0.6)

c = np.mean(
    t_vals[start_index:] /
    (n_vals[start_index:] ** 2)
)

df["UpperBound"] = 1.15 * c * (n_vals ** 2)

# ----------- SMOOTHING (for nicer curve) -----------
window = max(5, len(df)//10)
df["SmoothTime"] = df["AvgTime"].rolling(window, center=True).mean()

# ----------- PLOT -----------
plt.figure(figsize=(11,7))

# Measured points (same style you liked)
plt.plot(df["ArraySize"], df["AvgTime"],
         marker='o',
         markersize=5,
         linewidth=1.5,
         color="#1f77b4",
         label="Measured Time")

# Quadratic theoretical bound
plt.plot(df["ArraySize"], df["UpperBound"],
         linestyle='--',
         linewidth=3,
         color="#d62728",
         label="Theoretical O(n²) Upper Bound")

plt.title("Worst Case Analysis: Conventional Quick Sort (Goyal Partition)", fontsize=14)
plt.xlabel("Array Size (n)")
plt.ylabel("Average Execution Time (seconds)")
plt.grid(True, linestyle=':')

plt.legend()
plt.tight_layout()
plt.savefig("goyal_quicksort(Worst).png"")
plt.show()