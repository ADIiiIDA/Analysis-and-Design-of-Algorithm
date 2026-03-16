#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ---------------- CONFIGURATION ---------------- */
#define ARRAY_SIZE   200000
#define MAX_VALUE    (2 * ARRAY_SIZE)
#define BUCKETS      10

/* ---------------- ARRAY STRUCT ---------------- */
typedef struct {
    int *data;
    int size;
} Array;

/* ---------------- RANDOM GENERATOR ---------------- */
/* same large range random logic used in your other codes */
int get_large_rand() {
    return (int)(((unsigned long long)rand() << 15 | rand()) % MAX_VALUE);
}

/* ---------------- ARRAY CREATION ---------------- */
Array create_array(int n) {
    Array a;
    a.size = n;
    a.data = (int*)malloc(sizeof(int) * n);

    for (int i = 0; i < n; i++)
        a.data[i] = get_large_rand();

    return a;
}

void free_array(Array *a) {
    if (a->data)
        free(a->data);
    a->data = NULL;
}

/* ---------------- SORT (for duplicate counting) ---------------- */
int cmp(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

/* ---------------- ANALYSIS ---------------- */
void analyze_array(const Array *a) {

    /* ---- MIN, MAX, MEAN ---- */
    int min = a->data[0];
    int max = a->data[0];
    long long sum = 0;

    for (int i = 0; i < a->size; i++) {
        if (a->data[i] < min) min = a->data[i];
        if (a->data[i] > max) max = a->data[i];
        sum += a->data[i];
    }

    double mean = (double)sum / a->size;

    /* ---- DUPLICATE COUNT ---- */
    qsort(a->data, a->size, sizeof(int), cmp);

    int duplicates = 0;
    for (int i = 1; i < a->size; i++) {
        if (a->data[i] == a->data[i - 1])
            duplicates++;
    }

    int unique = a->size - duplicates;
    double dup_percent = ((double)duplicates / a->size) * 100.0;

    /* ---- HISTOGRAM BUCKET TEST ---- */
    int bucket_count[BUCKETS] = {0};
    int bucket_size = MAX_VALUE / BUCKETS;

    for (int i = 0; i < a->size; i++) {
        int bucket = a->data[i] / bucket_size;
        if (bucket >= BUCKETS) bucket = BUCKETS - 1;
        bucket_count[bucket]++;
    }

    /* ---- OUTPUT ---- */
    printf("\nARRAY QUALITY ANALYSIS\n");
    printf("=====================================\n");
    printf("Array Size: %d\n", a->size);
    printf("Unique Elements: %d\n", unique);
    printf("Duplicate Elements: %d\n", duplicates);
    printf("Duplicate Percentage: %.2f%%\n", dup_percent);
    printf("Minimum Value: %d\n", min);
    printf("Maximum Value: %d\n", max);
    printf("Mean Value: %.2f\n", mean);

    printf("\nHistogram (Uniformity Check):\n");
    for (int i = 0; i < BUCKETS; i++) {
        printf("Bucket %d: %d\n", i, bucket_count[i]);
    }

    /* ---- SAVE TO FILE ---- */
    FILE *fout = fopen("array_quality_report.txt", "w");

    fprintf(fout, "ARRAY QUALITY ANALYSIS REPORT\n");
    fprintf(fout, "Array Size: %d\n", a->size);
    fprintf(fout, "Unique Elements: %d\n", unique);
    fprintf(fout, "Duplicate Elements: %d\n", duplicates);
    fprintf(fout, "Duplicate Percentage: %.2f%%\n", dup_percent);
    fprintf(fout, "Minimum Value: %d\n", min);
    fprintf(fout, "Maximum Value: %d\n", max);
    fprintf(fout, "Mean Value: %.2f\n\n", mean);

    fprintf(fout, "Histogram Buckets:\n");
    for (int i = 0; i < BUCKETS; i++)
        fprintf(fout, "Bucket %d: %d\n", i, bucket_count[i]);

    fclose(fout);
}

/* ---------------- MAIN ---------------- */
int main() {

    srand((unsigned)time(NULL));

    printf("Generating random array...\n");

    Array arr = create_array(ARRAY_SIZE);

    analyze_array(&arr);

    free_array(&arr);

    printf("\nReport saved as: array_quality_report.txt\n");

    return 0;
}
