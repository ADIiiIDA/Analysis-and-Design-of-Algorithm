import pandas as pd
import matplotlib.pyplot as plt
import numpy as np

# Load CSV
df = pd.read_csv("linear_time3.csv")

n = df["ArraySize"].values
t = df["AvgTime"].values

# Choose c slightly above the maximum observed slope
c = max(t / n) * 1.05   # small safety margin (> max slope)

upper_bound = c * n

# Find n0: first n after which T(n) <= c*n holds for all later points
n0 = None
for i in range(len(n)):
    if np.all(t[i:] <= upper_bound[i:]):
        n0 = n[i]
        break

# Plot
plt.figure(figsize=(10, 6))
plt.plot(n, t, label="Measured T(n)")
plt.plot(n, upper_bound, '--', label="c · n (Upper Bound)")

plt.xlabel("Array Size (n)")
plt.ylabel("Time (seconds)")
plt.title("Experimental Proof of O(n) for Linear Search")
plt.legend()
plt.grid(True)
plt.tight_layout()
plt.show()

# Print results
print(f"Chosen constant c  = {c:.6e}")
print(f"Estimated n0       = {n0}")