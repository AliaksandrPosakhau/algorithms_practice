#include <iostream>
#include "serviceModule.h"
#include "sortingModule.h"
#include "searchModule.h"
#include <GLFW/glfw3.h>
#include <string>
#include <functional>
#include <vector>


int main()
{   
     // SECTOR I. SORTING ALGORITHMS
    {
        // 0. STATIC LINKING LIB CHECK: 
        int staticLinkLibStatus = glfwInit();
        std::cout << "STATIC LINKING LIB CHECK STATUS :" << staticLinkLibStatus << std::endl;

        // 1. BUBBLE SORT CHECK
        int arrayForBubbleSort[] = { 1,5,9,3,4,2 };
        bubbleSortArrayAsc(arrayForBubbleSort, 6);
        std::cout << "1. BUBBLE SORTED ARRAY :" << std::endl;
        printArray(arrayForBubbleSort, 6);

        // 2. INSERTION SORT CHECK
        int arrayForInsertionSort[] = { 8,17,0,55,17,4,7,8 };
        insertionSortArrayAsc(arrayForInsertionSort, 8);
        std::cout << "2. INSERTION SORTED ARRAY: " << std::endl;
        printArray(arrayForInsertionSort, 8);

        // 3. SELECTION SORT CHECK
        int arrayForSelectionSort[] = { 15,154,17,2,47,8,5,3 };
        selectionSortArrayAsc(arrayForSelectionSort, 8);
        std::cout << "3. SELECTION SORTED ARRAY: " << std::endl;
        printArray(arrayForSelectionSort, 8);

        // 4. HEAP SORT CHECK
        int arrayForHeapSort[] = { 560,25,18,2,0,1,1,3 };
        heapSortArrayAsc(arrayForHeapSort, 8);
        std::cout << "4. HEAP SORTED ARRAY: " << std::endl;
        printArray(arrayForHeapSort, 8);

        // 5. MERGE SORT CHECK
        int arrayForMergeSort[] = { 17,14,143,2, 0,22 };
        mergeSortArrayAsc(arrayForMergeSort, 6);
        std::cout << "5. MERGE SORTED ARRAY: " << std::endl;
        printArray(arrayForMergeSort, 6);

        // 6. QUICK SORT CHECK
        int arrayForQuickSort[] = { 25,4,156,2,0,1,1,3 };
        quickSortArrayAsc(arrayForQuickSort, 8);
        std::cout << "6. QUICK SORTED ARRAY: " << std::endl;
        printArray(arrayForQuickSort, 8);

        // 7. COUNTING SORT CHECK
        int arrayForCountSort[] = { 5,5,6,11,456,9,15,152,0,0 };
        countingSortArrayAsc(arrayForCountSort, 10);
        std::cout << "7. COUNTING SORTED ARRAY: " << std::endl;
        printArray(arrayForCountSort, 10);

        // 8. RADIX SORT CHECK
        int arrayForRadixSort[] = { 18,32,14,58,29,176,18,0,0,3 };
        radixSortArrayAsc(arrayForRadixSort, 10);
        std::cout << "8. RADIX SORTED ARRAY: " << std::endl;
        printArray(arrayForRadixSort, 10);

        // 9. BUCKET SORT CHECK
        int arrayForBucketSort[] = { 6,4,4,18,526,79,78,0,0,0,1 };
        bucketSortArrayAsc(arrayForBucketSort, 11);
        std::cout << "9. BUCKET SORTED ARRAY: " << std::endl;
        printArray(arrayForBucketSort, 11);

        // 10. TIM SORT CHECK
        int arrayForTimSort[] = { 1239,9,15,18,4,0,0,4,6 };
        timSortArrayAsc(arrayForTimSort, 9);
        std::cout << "10. TIM SORTED ARRAY: " << std::endl;
        printArray(arrayForTimSort, 9);

        // 11. INTROSPECTIVE SORT CHECK
        int arrayForIntroSort[] = { 17,15,18,26,72,14,3,5,9,18,5,0,0,0,3 };
        introSortArrayAsc(arrayForIntroSort, 15);
        std::cout << "11. INTROSPECTIVE SORTED ARRAY: " << std::endl;
        printArray(arrayForIntroSort, 15);

        // 12. SHELL SORT CHECK
        int arrayForShellSort[] = { 7,15,1,0,8,6,562,4,7,222 };
        shellSortArrayAsc(arrayForShellSort, 10);
        std::cout << "12. SHELL SORTED ARRAY: " << std::endl;
        printArray(arrayForShellSort, 10);

        // 13. PANCAKE SORT CHECK
        int arrayForPancakeSort[] = { 8,13,0,0,6,26,15,1,4,2,3,6 };
        pancakeSortArrayAsc(arrayForPancakeSort, 12);
        std::cout << "13. PANCAKE SORTED ARRAY: " << std::endl;
        printArray(arrayForPancakeSort, 12);

        // 14. BOGO SORT CHECK
        int arrayForBogoSort[] = { 6,8,7 };
        bogoSortArrayAsc(arrayForBogoSort, 3);
        std::cout << "14. BOGO SORTED ARRAY: " << std::endl;
        printArray(arrayForBogoSort, 3);

        // 15. EXTERNAL SORT CHECK
        int arrayForExternalSort[] = { 1,4,3,  7,8,9,  0,6,5,  10,95,72 };
        externalSortArrayAsc(arrayForExternalSort, 12);
        std::cout << "15. EXTERNAL SORTED ARRAY: " << std::endl;
        printArray(arrayForExternalSort, 12);

        // 16. COGITATOR SORT CHECK    
        int arrayForCogitatorlSort[] = { 0,6,2,1,5,8,    4,6,2,9,17,11,     23,15,4 };
        cogitatorSortArrayAsc(arrayForCogitatorlSort, 15, 6);
        std::cout << "15. COGITATOR SORTED ARRAY: " << std::endl;
        printArray(arrayForCogitatorlSort, 15);
    }
    
    // SECTOR II. SEARCH ALGORITHMS
    {
        int exemplaryArray[] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24};

        // 2.1. LINEAR SEARCH
        int linearSearchTarget = 128;
        int arrayForLinearSearch[]= {7,5,14,0,1,128,1,8,9,3};
        int linearTargetIndex = linearSearchArray(arrayForLinearSearch,10, linearSearchTarget);
        printArrayWithIndexes(arrayForLinearSearch, 10);
        std::cout << "ELEMENT " << linearSearchTarget << " FOUND IN LINEAR SEARCH ARRAY AT INDEX " << linearTargetIndex << std::endl;

        // 2.2. BINARY SEARCH
        int binaryrSearchTarget = 4;
        int arrayForBinarySearch[] = { 1,7,0,11,26,14,5,6,4,56,8,25,122,35,24 };        
        quickSortArrayAsc(arrayForBinarySearch,15);
        printArrayWithIndexes(arrayForBinarySearch,15);
        int binaryTargetIndex = binarySearchArray(arrayForBinarySearch, 15, binaryrSearchTarget);
        std::cout << "ELEMENT " << binaryrSearchTarget << " FOUND IN BINARY SEARCH ARRAY AT INDEX " << binaryTargetIndex << std::endl;

        // 2.3. EXPONENTIAL SEARCH
        int exponentialSearchTarget =18;
        int arrayForExponentialSearch[] = { 175,261,14,25,76,  1,4,5,6,8,   17,23,96,9,0,  0,0,0,7,4,  2,18,26,35,4};
        quickSortArrayAsc(arrayForExponentialSearch, 25);
        printArrayWithIndexes(arrayForExponentialSearch, 25);
        int exponentialTargetIndex = exponentiallySearchArray(arrayForExponentialSearch, 25, exponentialSearchTarget);
        std::cout << "ELEMENT " << exponentialSearchTarget << " FOUND IN EXPONENTIAL SEARCH ARRAY AT INDEX " << exponentialTargetIndex << std::endl;

        // 2.3. INTERPOLATION SEARCH
        int interpolationSearchTarget = 129;
        int arrayForInterpolationSearch[] = { 7,5,14,25,2,  1,4,5,6,8,   1,23,2,9,0,  0,0,0,7,4,  2,18,26,35,4 };
        quickSortArrayAsc(arrayForInterpolationSearch, 25);
        printArrayWithIndexes(arrayForInterpolationSearch, 25);
        int interpolationTargetIndex = interpolationSearchArray(arrayForInterpolationSearch, 25, interpolationSearchTarget);
        std::cout << "ELEMENT " << interpolationSearchTarget << " FOUND IN INTERPOLATION SEARCH ARRAY AT INDEX " << interpolationTargetIndex << std::endl;
    }
}

