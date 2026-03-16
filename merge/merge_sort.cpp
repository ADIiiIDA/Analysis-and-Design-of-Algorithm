#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <fstream>

using namespace std;
using namespace std::chrono;

// ---------- MERGE FUNCTION ----------
void merge(vector<int> &arr, int left, int mid, int right)
{
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<int> L(n1), R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2)
    {
        if (L[i] <= R[j])
            arr[k++] = L[i++];
        else
            arr[k++] = R[j++];
    }
    while (i < n1)
        arr[k++] = L[i++];
    while (j < n2)
        arr[k++] = R[j++];
}

// ---------- MERGE SORT ----------
void mergeSort(vector<int> &arr, int left, int right)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// ---------- MAIN ----------
int main()
{

    // ===== USER CONTROL SECTION =====
    int startSize = 1000;
    int maxSize = 300000;
    int stepSize = 2000;
    int trials = 1;
    // =================================

    ofstream outFile("merge_sort_analysis.txt");
    if (!outFile){
        cout << "Error creating file!" << endl;
        return 1;
    }

    srand(time(0));
    outFile << "Size,Average_Time_microseconds\n";
    cout << "\nProcessing...\n";

    for (int size = startSize; size <= maxSize; size += stepSize)
    {
        long long totalTime = 0;
        for (int t = 0; t < trials; t++)
        {
            vector<int> arr(size);
            for (int i = 0; i < size; i++)
                arr[i] = rand();

            auto start = high_resolution_clock::now();
            mergeSort(arr, 0, size - 1);
            auto stop = high_resolution_clock::now();
            auto duration = duration_cast<microseconds>(stop - start);
            totalTime += duration.count();
        }

        double averageTime = (double)totalTime / trials;
        outFile << size << "," << averageTime << "\n";
        cout << "Completed size: " << size << endl;
    }

    outFile.close();
    cout << "\nData successfully stored in merge_sort_analysis.txt" << endl;
    return 0;
}