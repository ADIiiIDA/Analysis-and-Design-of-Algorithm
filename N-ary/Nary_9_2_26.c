#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

/* ---------------- CONFIG ---------------- */
#define ARRAY_SIZE   2000000
#define MAX_K        21
#define SEARCHES     40000
#define MAX_VALUE    (2 * ARRAY_SIZE)

/* ---------------- ARRAY STRUCT ---------------- */
typedef struct {
    int *data;
    int size;
} Array;

/* ---------------- RANDOM ---------------- */
int get_large_rand() {
    return (int)(((unsigned long long)rand() << 15 | rand()) % MAX_VALUE);
}

/* ---------------- COMPARATOR ---------------- */
int cmp(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

/* ---------------- CREATE ARRAY ---------------- */
Array create_array(int n) {
    Array a;
    a.size = n;
    a.data = (int*)malloc(sizeof(int)*n);

    for(int i=0;i<n;i++)
        a.data[i] = get_large_rand();

    qsort(a.data, n, sizeof(int), cmp);
    return a;
}

/* ---------------- N-ARY SEARCH ---------------- */
int nary_search(const Array *a, int key, int k, int *boundaries) {

    int low = 0, high = a->size - 1;

    while(low <= high){

        /* Small region → linear scan */
        if((high - low) < k){
            for(int i = low; i <= high; i++)
                if(a->data[i] == key)
                    return i;
            return -1;
        }

        /* compute boundaries (NO malloc here anymore) */
        double step = (double)(high - low) / k;

        for(int i = 1; i < k; i++)
            boundaries[i-1] = low + (int)(i * step);

        /* check boundaries */
        for(int i = 0; i < k-1; i++)
            if(a->data[boundaries[i]] == key)
                return boundaries[i];

        /* choose region */
        if(key < a->data[boundaries[0]])
            high = boundaries[0] - 1;

        else if(key > a->data[boundaries[k-2]])
            low = boundaries[k-2] + 1;

        else{
            for(int i=0;i<k-2;i++){
                if(key > a->data[boundaries[i]] &&
                   key < a->data[boundaries[i+1]]){
                    low = boundaries[i] + 1;
                    high = boundaries[i+1] - 1;
                    break;
                }
            }
        }
    }
    return -1;
}

/* ---------------- ANALYSIS ---------------- */
void analyze_k(FILE *fout, const Array *arr, LARGE_INTEGER freq){

    int *boundaries = (int*)malloc(sizeof(int)*(MAX_K-1));

    for(int k=2; k<=MAX_K; k++){

        int hits = 0, misses = 0;

        LARGE_INTEGER start,end;

        /* cache warmup */
        volatile int warm = arr->data[rand()%arr->size];

        QueryPerformanceCounter(&start);

        int last_key = arr->data[rand()%arr->size];

        for(int i=0;i<SEARCHES;i++){

            int key;
            int r = rand()%10;

            /* -------- Locality-aware workload -------- */
            if(r < 5)
            {
                /* 50% repeated searches (temporal locality) */
                key = last_key;
            }
            else if(r < 8)
            {
                /* 30% nearby searches (spatial locality) */
                int base = rand()%arr->size;
                int offset = (rand()%21) - 10;

                int idx = base + offset;

                if(idx < 0) idx = 0;
                if(idx >= arr->size) idx = arr->size-1;

                key = arr->data[idx];
            }
            else
            {
                /* 20% random misses */
                key = get_large_rand();
            }

            last_key = key;

            int pos = nary_search(arr,key,k,boundaries);

            if(pos!=-1) hits++;
            else misses++;
        }

        QueryPerformanceCounter(&end);

        double total_time = (double)(end.QuadPart-start.QuadPart)/freq.QuadPart;
        double avg_time = total_time/SEARCHES;
        double hit_percent = (double)hits*100/SEARCHES;

        fprintf(fout,"%d,%.12f,%.2f\n",k,avg_time,hit_percent);

        printf("k=%d | avg_time=%e sec | hits=%.2f%%\n",
               k,avg_time,hit_percent);
    }

    free(boundaries);
}

/* ---------------- MAIN ---------------- */
int main(){

    srand((unsigned)time(NULL));

    LARGE_INTEGER freq;
    QueryPerformanceFrequency(&freq);

    FILE *fout=fopen("nary_k_results.csv","w");
    fprintf(fout,"K,AvgTime,HitPercent\n");

    printf("Generating array...\n");

    Array arr=create_array(ARRAY_SIZE);

    analyze_k(fout,&arr,freq);

    free(arr.data);
    fclose(fout);

    printf("\nCSV file generated: nary_k_results.csv\n");
    return 0;
}
