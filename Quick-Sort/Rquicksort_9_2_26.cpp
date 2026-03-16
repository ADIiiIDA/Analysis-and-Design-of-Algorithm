#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <windows.h>
#include <fstream>

using namespace std;

/* ---------------- SETTINGS ---------------- */

const int START_SIZE = 10000;
const int END_SIZE   = 200000;
const int STEP_SIZE  = 10000;
const int TRIALS     = 5;

/* ---------------- TIMER ---------------- */

double getTimeSeconds() {
    static LARGE_INTEGER freq;
    static bool initialized=false;
    if(!initialized){
        QueryPerformanceFrequency(&freq);
        initialized=true;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / freq.QuadPart;
}

/* ---------------- SORTED ARRAY GENERATION ---------------- */

vector<int> generate_sorted_array(int n){

    vector<int> arr(n);
    for(int i=0;i<n;i++)
        arr[i]=i;     // already sorted

    return arr;
}

/* ---------------- RANDOMIZED PARTITION ---------------- */

int randomized_partition(vector<int>& a, int low, int high){

    static mt19937 rng(random_device{}());
    uniform_int_distribution<int> dist(low,high);
    // choose random pivot
    int pivotIndex = dist(rng);
    swap(a[pivotIndex], a[high]);
    int pivot = a[high];
    int i = low - 1;
    for(int j=low;j<high;j++){
        if(a[j] <= pivot){
            i++;
            swap(a[i],a[j]);
        }
    }
    swap(a[i+1],a[high]);
    return i+1;
}

/* ---------------- RANDOMIZED QUICK SORT ---------------- */

void randomized_quicksort(vector<int>& a, int low, int high){
    if(low < high){
        int p = randomized_partition(a,low,high);
        randomized_quicksort(a,low,p-1);
        randomized_quicksort(a,p+1,high);
    }
}

/* ---------------- EXPERIMENT ---------------- */

int main(){
    ofstream file("randomized_quicksort_results.csv");
    file<<"ArraySize,AvgTime\n";
    cout<<"Running Randomized Quick Sort Worst-Case Test (Sorted Input)\n\n";
    for(int n=START_SIZE;n<=END_SIZE;n+=STEP_SIZE){
        double total_time=0;
        for(int t=0;t<TRIALS;t++){
            vector<int> arr = generate_sorted_array(n);
            volatile int warm = arr[rand()%n];
            double start=getTimeSeconds();
            randomized_quicksort(arr,0,n-1);
            double end=getTimeSeconds();
            total_time += (end-start);
        }
        double avg_time=total_time/TRIALS;
        file<<n<<","<<avg_time<<"\n";
        cout<<"n="<<n<<"  avg_time="<<avg_time<<" sec\n";
    }
    file.close();
    cout<<"\nCSV Generated: random_quicksort.csv\n";
    return 0;
}