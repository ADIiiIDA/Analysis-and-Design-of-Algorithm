#include <iostream>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <fstream>

using namespace std;
using namespace std::chrono;

struct Item{
    int profit;
    int weight;
    double ratio;
};

// ---------- SORT BY PROFIT/WEIGHT ----------
bool cmp(Item a, Item b){
    return a.ratio > b.ratio;
}

// ---------- GREEDY FRACTIONAL KNAPSACK ----------
double greedyKnapsack(vector<Item> items, int capacity){

    sort(items.begin(), items.end(), cmp);

    double totalProfit = 0;

    for(auto &it : items){

        if(capacity >= it.weight){
            capacity -= it.weight;
            totalProfit += it.profit;
        }
        else{
            totalProfit += it.profit * ((double)capacity / it.weight);
            break;
        }
    }

    return totalProfit;
}


// ---------- MAIN ----------
int main(){

    // ===== USER CONTROL SECTION =====
    int startSize = 1000;
    int maxSize = 500000;
    int stepSize = 2000;
    int trials = 5;
    int capacity = 500;
    // =================================

    ofstream outFile("knapsack_analysis.txt");

    if(!outFile){
        cout << "Error creating file!" << endl;
        return 1;
    }

    srand(time(0));
    outFile << "Size,Time_microseconds\n";
    cout << "\nProcessing...\n";
    for(int size = startSize; size <= maxSize; size += stepSize)
    {
        long long totalTime = 0;
        for(int t = 0; t < trials; t++)
        {
            vector<Item> items(size);

            for(int i = 0; i < size; i++)
            {
                items[i].profit = rand()%100 + 1;
                items[i].weight = rand()%50 + 1;
                items[i].ratio = (double)items[i].profit / items[i].weight;
            }

            auto start = high_resolution_clock::now();
            greedyKnapsack(items, capacity);
            auto stop = high_resolution_clock::now();

            auto duration = duration_cast<microseconds>(stop - start);
            totalTime += duration.count();
        }

        double averageTime = (double)totalTime / trials;

        outFile << size << "," << averageTime << "\n";

        cout << "Completed size: " << size << endl;
    }

    outFile.close();

    cout << "\nData successfully stored in knapsack_analysis.txt" << endl;

    return 0;
}