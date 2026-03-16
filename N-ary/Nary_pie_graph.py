import pandas as pd
import matplotlib.pyplot as plt

def plot_hitmiss(filename):
    df = pd.read_csv(filename)

    total_hits = df['Hits'].sum()
    total_misses = df['Misses'].sum()

    plt.figure(figsize=(7,7))

    plt.pie(
        [total_hits, total_misses],
        labels=['Hits', 'Misses'],
        autopct='%1.1f%%',
        explode=(0.05,0),
        shadow=True,
        startangle=140
    )

    plt.title("N-ary Search Hit vs Miss Distribution")

    plt.savefig("nary_hitmiss.png", bbox_inches='tight')
    plt.show()

plot_hitmiss("nary_search_results.csv")
