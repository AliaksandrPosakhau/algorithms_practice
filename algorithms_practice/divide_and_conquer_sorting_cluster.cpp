#include <iostream>
#include "serviceModule.h"
#include "sortingModule.h"

void structurizeArrayAsHeap(int* array, int size, int lastNonLeafElementIndex) {

    int leftChildIndex = 2 * lastNonLeafElementIndex + 1;
    int rightChildIndex = 2 * lastNonLeafElementIndex + 2;


    // case 1. There is no right child for the element 
    if (rightChildIndex >= size) {
        // in this case we just checking left child element and root and swap if needed    
        if (leftChildIndex < size) {
            if (array[lastNonLeafElementIndex] < array[leftChildIndex]) {
                swapValues(array[lastNonLeafElementIndex], array[leftChildIndex]);
                structurizeArrayAsHeap(array, size, leftChildIndex);
            }
        }
    }

    //case 2. if there are two childs, we need to check who is the largest one
    else if ((rightChildIndex < size)) {

        ArrayElement leftChild(array[leftChildIndex], leftChildIndex);
        ArrayElement rightChild(array[rightChildIndex], rightChildIndex);

        int largestChildElementIndex = getLargestElementIndex(leftChild, rightChild);

        if (array[lastNonLeafElementIndex] < array[largestChildElementIndex]) {
            swapValues(array[lastNonLeafElementIndex], array[largestChildElementIndex]);
            structurizeArrayAsHeap(array, size, largestChildElementIndex);

        }
    }
}

/**
 * The main idea of this sorting algorithm lies in such approach - every array may be
 * transformed - or counted - as a tree.
 *
 * Our first move will be to find last non-leaf element of the tree.
 * For this we use formula LNLE index = (arraySize-1)/2
 *
 * Then we put this array to special function what: (PHASE ONE)
 *  - starts from last non-leaf element of the array, checking its childs :
 *  - it takes the largest of the childs
 *  - then in checks is largest child is bigger then parent - if so, swaps the parent and child
 *  - and moves further till reach root of the tree - element [0] of the array
 *
 *  After that goes stage two: (PHASE TWO)
 *  - we swapping root and the last element of the array
 *  - then we bar last element of the array - meaning that we will no further operate with it
 *  - and again structurizing the array like a tree as in phase one, except last element (see point above)
 *  - so moving recurseively to the root - first element of array.
 */
void heapSortArrayAsc(int* array, int size) {
    if (size == 1) {
        return;
    }

    if (size == 2) {
        if (array[0] > array[1]) {
            swapValues(array[0], array[1]);
        }
        return;
    }

    int lastNonLeafElementIndex = (size / 2) - 1;

    // Common phase 01. Building heap based on array values
    for (int i = lastNonLeafElementIndex; i >= 0; i--) {
        structurizeArrayAsHeap(array, size, i);
    }

    // Common phase 02. Sorting array 
    for (int barrierElement = size - 1; barrierElement > 0;barrierElement--) {
        swapValues(array[0], array[barrierElement]);
        structurizeArrayAsHeap(array, barrierElement, 0);
    }    
}

// NB - THIS METHOD WORKS ONLY WITH PREVIOUSLY SORTED ARRAYS! IF ARRAYS NOT BE SORTED THE RESULTS OF THIS METHOD WILL BE INCORRECT!
void mergeTwoArraysWithSorting(int* targetArray, int* firstArray, int sizeOfFirstArray, int* secondArray, int sizeOfSecondArray)
{
    int sizeOfSummaryArray = sizeOfFirstArray + sizeOfSecondArray;
    int i = 0, j = 0, k = 0;

    while (i < sizeOfFirstArray && j < sizeOfSecondArray)
    {
        if (firstArray[i] <= secondArray[j])
        {
            targetArray[k] = firstArray[i];
            i++;
        }
        else
        {
            targetArray[k] = secondArray[j];
            j++;
        }
        k++;
    }

    while (i < sizeOfFirstArray)
    {
        targetArray[k] = firstArray[i];
        i++;
        k++;
    }

    while (j < sizeOfSecondArray)
    {
        targetArray[k] = secondArray[j];
        j++;
        k++;
    } 
}

void mergeSortArrayAsc(int* array, int size)
{
    if (size == 2)
    {
        if (array[0] > array[1])
        {
            swapValuesInArrayByIndex(array, 0, 1);
        }
    }
    else if (size == 1)
    {
        return;
    }
    else
    {
        int middlePont = size / 2;
        int leftArraySize = middlePont;
        int rightArraySize = size - middlePont;

        int* leftPartSubArray = new int[leftArraySize];
        int* rightPartSubArray = new int[rightArraySize];

        for (int i = 0; i < leftArraySize; ++i)
        {          
            leftPartSubArray[i] = array[i];
        }

        int rightArrayInitialPosition = 0;
        for (int j = middlePont; j < size; ++j)
        {          
            rightPartSubArray[rightArrayInitialPosition] = array[j];
            ++rightArrayInitialPosition;
        }       

        mergeSortArrayAsc(leftPartSubArray, leftArraySize);
        mergeSortArrayAsc(rightPartSubArray, rightArraySize);
        mergeTwoArraysWithSorting(array, leftPartSubArray, leftArraySize, rightPartSubArray, rightArraySize);
    }     
}


int getCorrectPivotIndex(int* currentArray, int arraySize)
{
    int specialIndex = -1;
    int iterationIndex = 0;

    int pivotPosition = arraySize - 1;
    for (iterationIndex = 0; iterationIndex < arraySize; ++iterationIndex)
    {
        if (currentArray[iterationIndex] <= currentArray[pivotPosition])
        {
            ++specialIndex;
            swapValuesInArrayByIndex(currentArray, iterationIndex, specialIndex);
        }
    }

    return specialIndex;
}

void quickSortArrayAsc(int* array, int size)
{
    if (size == 0)
    {
        return;
    }
    if (size == 1)
    {
        return;
    }
    else if (size == 2)
    {
        if (array[0] > array[1])
        {
            swapValuesInArrayByIndex(array, 0, 1);
        }         
    }
    else
    {
        int pivotSettledIndex = getCorrectPivotIndex(array, size);         
        int pivotElement = array[pivotSettledIndex];
        int smallerArraySize = pivotSettledIndex;
        int* smallerArray = new int[smallerArraySize];

        int biggerArraySize = size - pivotSettledIndex - 1;
        int* biggerArray = new int[biggerArraySize];

        int totalCopyIndex = 0;

        for (int i = 0; i < smallerArraySize; i++)
        {
            smallerArray[i] = array[totalCopyIndex];
            totalCopyIndex++;
        }

        for (int j = 0; j < biggerArraySize; j++)
        {
            biggerArray[j] = array[totalCopyIndex + 1];
            totalCopyIndex++;
        }          

        quickSortArrayAsc(smallerArray, smallerArraySize);
        quickSortArrayAsc(biggerArray, biggerArraySize);

        totalCopyIndex = 0;
        for (int i = 0; i < smallerArraySize; ++i)
        {
            array[totalCopyIndex] = smallerArray[i];
            totalCopyIndex++;
        }

        array[totalCopyIndex] = pivotElement;
        totalCopyIndex++;

        for (int i = 0; i < biggerArraySize; ++i)
        {
            array[totalCopyIndex] = biggerArray[i];
            totalCopyIndex++;
        }
    }
}