// find minimum and maximum from a list 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

/* ---------------- CONFIGURATION ---------------- */
#define START_SIZE   10000
#define END_SIZE     200000
#define STEP_SIZE    5000
#define TRIALS       50000
#define MAX_VALUE    (2 * END_SIZE)

/* ---------------- ARRAY STRUCT ---------------- */
typedef struct {
    int *data;
    int size;
} Array;

/* ---------------- RANDOM GENERATOR ---------------- */
/* Large range random number (same logic as your binary code) */
int get_large_rand() {
    return (int)(((unsigned long long)rand() << 15 | rand()) % MAX_VALUE);
}

/* ---------------- ARRAY CREATION ---------------- */
Array create_array(int n) {
    Array a;
    a.size = n;
    a.data = (int*)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++) {
        a.data[i] = get_large_rand();
    }
    return a;
}

void free_array(Array *a) {
    if (a->data) {
        free(a->data);
    }
    a->data = NULL;
    a->size = 0;
}

/* ---------------- MIN MAX ALGORITHM ---------------- */
/* Linear scan min & max */
void find_min_max(const Array *a, int *min_val, int *max_val) {

    *min_val = a->data[0];
    *max_val = a->data[0];

    for (int i = 1; i < a->size; i++) {

        if (a->data[i] < *min_val)
            *min_val = a->data[i];

        if (a->data[i] > *max_val)
            *max_val = a->data[i];
    }
}

/* ---------------- ANALYSIS FUNCTION ---------------- */
void run_analysis(FILE *fout, const Array *a, LARGE_INTEGER freq) {

    LARGE_INTEGER start, end;

    int min_val = 0, max_val = 0;

    QueryPerformanceCounter(&start);

    /* Repeat multiple trials to get stable timing */
    for (int i = 0; i < TRIALS; i++) {
        find_min_max(a, &min_val, &max_val);
    }

    QueryPerformanceCounter(&end);

    double total_time = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
    double avg_time = total_time / TRIALS;

    /* CSV Output */
    fprintf(fout, "%d,%d,%d,%.10f\n",
            a->size, min_val, max_val, avg_time);

    printf("Size: %d | Min: %d | Max: %d | AvgTime: %.10f\n",
           a->size, min_val, max_val, avg_time);
}

/* ---------------- MAIN DRIVER ---------------- */
int main() {

    srand((unsigned)time(NULL));

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    FILE *fout = fopen("minmax_results.csv", "w");
    fprintf(fout, "ArraySize,MinValue,MaxValue,AvgTime\n");

    printf("MIN-MAX ALGORITHM PERFORMANCE ANALYSIS\n");
    printf("===========================================\n");

    for (int n = START_SIZE; n <= END_SIZE; n += STEP_SIZE) {

        Array arr = create_array(n);

        run_analysis(fout, &arr, freq);

        free_array(&arr);
    }

    fclose(fout);
    return 0;
}
