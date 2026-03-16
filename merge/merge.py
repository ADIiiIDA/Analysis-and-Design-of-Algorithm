import matplotlib.pyplot as plt
import math

sizes = []
merge_times = []

# -------- READ DATA (COMMA SEPARATED) --------
with open("merge_sort_analysis.txt", "r") as f:
    next(f)  # Skip header
    for line in f:
        s, t = line.strip().split(",")   # FIXED
        sizes.append(int(s))
        merge_times.append(float(t))

# -------- THEORETICAL n log n --------
nlogn = [n * math.log2(n) for n in sizes]

# Better scaling using first point (more stable)
scale_factor = merge_times[0] / nlogn[0] * 0.9
nlogn_scaled = [x * scale_factor for x in nlogn]

# -------- PLOT --------
plt.figure(figsize=(10, 6))

plt.plot(sizes, merge_times, label="Merge Sort (Experimental)")
plt.plot(sizes, nlogn_scaled, linestyle="dashed", label="Theoretical O(n log n)")

plt.xlabel("Array Size")
plt.ylabel("Time (microseconds)")
plt.title("Merge Sort Time Complexity Analysis")
plt.legend()
plt.grid(True)

plt.show()