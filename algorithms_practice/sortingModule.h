#pragma once

// BASIC SORTINC CLUSTER
void bubbleSortArrayAsc(int* array, int size);
void insertionSortArrayAsc(int* array, int size);
void selectionSortArrayAsc(int* array, int size);

// DIVIDE AND CONQUER SORTING CLUSTER
void heapSortArrayAsc(int* array, int size);
void mergeSortArrayAsc(int* array, int size);
void quickSortArrayAsc(int* array, int size);

// NON-COMPARISON SORTING CLUSTER
void countingSortArrayAsc(int* array, int size);
void radixSortArrayAsc(int* array, int size);
void bucketSortArrayAsc(int* array, int size);

// ADVANCED AND HYBRID SORTING CLUSTER
void timSortArrayAsc(int* array, int size);
void introSortArrayAsc(int* array, int size);

// SPECIALIZED SORTING CLUSTER
void shellSortArrayAsc(int* array, int size);
void pancakeSortArrayAsc(int* array, int size);
void bogoSortArrayAsc(int* array, int size);
void externalSortArrayAsc(int* array, int size);

// ADDITIONAL SORTING TASK
void cogitatorSortArrayAsc(int* array, int size, int bufferSize);