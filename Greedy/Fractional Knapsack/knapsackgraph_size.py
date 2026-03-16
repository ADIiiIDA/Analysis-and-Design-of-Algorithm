import matplotlib.pyplot as plt
import math

sizes = []
times = []

# -------- READ DATA --------
with open("knapsack_analysis.txt", "r") as f:
    next(f)  # skip header
    for line in f:
        s, t = line.strip().split(",")
        sizes.append(int(s))
        times.append(float(t))

# -------- THEORETICAL n log n --------
nlogn = [n * math.log2(n) for n in sizes]

# Scale theoretical curve to match experimental values
scale_factor = times[0] / nlogn[0] * 0.9
nlogn_scaled = [x * scale_factor for x in nlogn]

# -------- PLOT --------
plt.figure(figsize=(10,6))

plt.plot(sizes, times, label="Greedy Knapsack (Experimental)")
plt.plot(sizes, nlogn_scaled, linestyle="dashed", label="Theoretical O(n log n)")

plt.xlabel("Number of Items")
plt.ylabel("Execution Time (microseconds)")
plt.title("Greedy Fractional Knapsack Complexity Analysis (Profit/Weight Ratio)")
plt.legend()
plt.grid(True)

plt.show()