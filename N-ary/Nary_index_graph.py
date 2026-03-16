import pandas as pd
import matplotlib.pyplot as plt

def plot_index(filename):
    df = pd.read_csv(filename)
    df = df.sort_values('ArraySize')

    plt.figure(figsize=(12,7))

    plt.plot(df['ArraySize'], df['AvgFoundIndex'], linewidth=2, label="Measured Avg Index")
    plt.plot(df['ArraySize'], df['ArraySize']/2, linestyle='--', linewidth=2, label="Theoretical n/2")

    plt.title("N-ary Search Average Found Index Verification")
    plt.xlabel("Array Size (n)")
    plt.ylabel("Index Position")
    plt.grid(True, linestyle=':')
    plt.legend()

    plt.savefig("nary_avg_index.png", bbox_inches='tight')
    plt.show()

plot_index("nary_search_results.csv")
