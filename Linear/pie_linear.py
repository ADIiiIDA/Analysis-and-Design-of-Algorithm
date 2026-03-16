import pandas as pd
import matplotlib.pyplot as plt

# Load CSV files
hits_df = pd.read_csv("linear_hits3.csv")
miss_df = pd.read_csv("linear_misses3.csv")

# Use the last row (largest array size)
hits = hits_df.iloc[-1]["Hits"]
misses = miss_df.iloc[-1]["Misses"]

labels = ["Hits", "Misses"]
sizes = [hits, misses]

plt.figure()
plt.pie(
    sizes,
    labels=labels,
    autopct="%1.1f%%",
    startangle=90
)

plt.title("Linear Search: Hit vs Miss Distribution (Average Case)")
plt.axis("equal")  # Makes pie circular
plt.show()