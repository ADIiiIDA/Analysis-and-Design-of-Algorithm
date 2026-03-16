#include <iostream>
#include <vector>
#include <algorithm>
#include <random>
#include <windows.h>
#include <fstream>

// startsize 10k endsize 100k stepsize 5k ----> for worst case

using namespace std;

/* ---------------- EXPERIMENT SETTINGS ---------------- */

const int START_SIZE = 10000;
const int END_SIZE   = 200000;
const int STEP_SIZE  = 10000;
const int TRIALS     = 5;     // repeat to reduce noise

/* ---------------- HIGH RESOLUTION TIMER ---------------- */

double getTimeSeconds() {
    static LARGE_INTEGER freq;
    static bool initialized = false;
    if(!initialized){
        QueryPerformanceFrequency(&freq);
        initialized = true;
    }
    LARGE_INTEGER now;
    QueryPerformanceCounter(&now);
    return (double)now.QuadPart / freq.QuadPart;
}
/* ---------------- RANDOM ARRAY GENERATION ---------------- */
//  vector<int> generate_array(int n){
//      // fixed seed gives stable average-case behaviour
//      static mt19937 rng(42);
//      uniform_int_distribution<int> dist(0, 2*n);
//      vector<int> arr(n);
//      for(int i=0;i<n;i++)
//          arr[i] = dist(rng);
//      return arr;
// }
// WORST CASE: already sorted array
 vector<int> generate_array(int n)
 {
     vector<int> arr(n);

     // already sorted increasing order
     for(int i = 0; i < n; i++)
         arr[i] = i;

     return arr;
 }
/* ---------------- GOYAL PARTITION ----------------
   Pivot = first element (deterministic pivot)
--------------------------------------------------- */
int goyal_partition(vector<int>& a, int low, int high){

    int pivot = a[low];
    int i = low + 1;
    int j = high;
    while(true){
        while(i<=high && a[i] <= pivot)
            i++;
        while(a[j] > pivot)
            j--;
        if(i < j)
            swap(a[i], a[j]);
        else
            break;
    }

    swap(a[low], a[j]);
    return j;
}

/* ---------------- CONVENTIONAL QUICK SORT ---------------- */

void quicksort(vector<int>& a, int low, int high){
    if(low < high){
        int p = goyal_partition(a, low, high);
        quicksort(a, low, p-1);
        quicksort(a, p+1, high);
    }
}

/* ---------------- EXPERIMENT ---------------- */

int main(){

    ofstream file("goyal_quicksort(Worst).csv");//---->type goyal_quicksort(Worst).csv here for sorted array
    file<<"ArraySize,AvgTime\n";
    cout<<"Running Conventional Quick Sort (Goyal Partition) Analysis...\n\n";
    for(int n = START_SIZE; n <= END_SIZE; n += STEP_SIZE){
        double total_time = 0;
        for(int t=0; t<TRIALS; t++){
            vector<int> arr = generate_array(n);
            // cache warmup
            volatile int warm = arr[rand()%n];
            double start = getTimeSeconds();
            quicksort(arr, 0, n-1);
            double end = getTimeSeconds();
            total_time += (end-start);
        }
        double avg_time = total_time / TRIALS;
        file<<n<<","<<avg_time<<"\n";
        cout<<"n = "<<n<<"   avg_time = "<<avg_time<<" sec"<<endl;
    }
    
    file.close();
    cout<<"\nCSV Generated: goyal_quicksort_results.csv\n";
    return 0;
}