#include <iostream>
#include <vector>
#include <algorithm>
#include "serviceModule.h"
#include "sortingModule.h"
#include "sortingElement.h"
#include "Bucket.h"
 

// ==============================================     COUNTING SORT ALGORITHM IMPLEMENTATION
int getCounterArraySize(int* array, int arraySize)
{
    return getArrayMaximum(array, arraySize) - getArrayMinimum(array, arraySize) + 1;
}

int* getCounterArray(int* originalArray, int arraySize)
{
    int counterArraySize = getCounterArraySize(originalArray, arraySize);
    int* counterArray = new int[counterArraySize];
    for (int i = 0; i < counterArraySize; ++i)
    {
        counterArray[i] = 0;
    }
    return counterArray;
}

int getAmountOfDuplicatedValues(int* originalArray, int arraySize, int valueToDetect)
{
    int amountOfDuplicatedValues = 0;

    for (int i = 0; i < arraySize; ++i)
    {
        if (originalArray[i] == valueToDetect)
        {
            ++amountOfDuplicatedValues;
        }
    }
    return amountOfDuplicatedValues;
}

int* getCumulativeArray(int* counterArray, int arraySize)
{
    int* cumulativeArray = new int[arraySize];
    cumulativeArray[0] = counterArray[0];

    for (int i = 1; i < arraySize; i++)
    {
        cumulativeArray[i] = cumulativeArray[i - 1] + counterArray[i];
    }
    return cumulativeArray;
}

/*
The true essence of this intricating sorting mechanism lies deeply and remains hidden in depths of
 mathematical numbers theory. It is mostly based on properties of numbers, not on the pure logic,
  as we observed in all previous mechanisms. Core of those quite weird actions relies the following truth,
   such as :
1. Firs of all, we need to find minimum and maximum value in original array. It is required for creation
 of so called counter array,
 2. And the size of the counter array will definitely be different then size of original array,
 cause main thing here is a range - range between minimum value and maximum value.
3. So our first element would be minimum, and the last one - maximum, and all the rest elements would be
 differ from each one by 1.
4. After this we need to form - to fill this counter array, where every element of it will be a summ
 of occurences of each element of original array. In simple words - how many times element repeats in
  original array.
5 After we go through all range of values of counter array - so we taking value from counter array
 and see how much times it presents in original array - we forming so called cumulative array.
6. Forming this array we following another specific mechanism - we summarizing previous element
 of cumuative array with the element of counter array.
7. After this, we in a very specific manner retrieving position of the each element of original
 arrray in sorted array. For this we again taking element from original array, extracting from it
  minimal value, and by that index retrieving element from cumulative array , in turn extracting 1.
   and it is an index for the element of unsorted array in sorted array. After that we reducing
    element in position of cumulative array by 1.
*/
void countingSortArrayAsc(int* array, int arraySize)
{
    if (arraySize == 0)
    {
        return;
    }
    if (arraySize == 1)
    {
        return;
    }
    else if (arraySize == 2)
    {
        if (array[0] > array[1])
        {
            swapValuesInArrayByIndex(array, 0, 1);
        }
    }
    else
    {
        int counterArraySize = getCounterArraySize(array, arraySize);
        int* counterArray = getCounterArray(array, arraySize);

        int counterArrayIndex;
        int originalArrayMinimumValue = getArrayMinimum(array, arraySize);
        int originalArrayMaxValue = getArrayMaximum(array, arraySize);

        // Mapping Values to Counter Array Indices
        int counterArrayIteratorIndex = 0;
        int amountOfValueRepetitions = 0;

        for (int i = originalArrayMinimumValue; i <= originalArrayMaxValue; ++i)
        {
            amountOfValueRepetitions = getAmountOfDuplicatedValues(array, arraySize, i);
            counterArray[counterArrayIteratorIndex] = amountOfValueRepetitions;
            counterArrayIteratorIndex++;
        }

        // [1,0,2,2,0,2,0,1,1,0,0,1]
        //std::cout << "COUNTER ARRAY WITH SIZE OF " << counterArraySize << ": " << std::endl;
        //printArray(counterArray, counterArraySize);

        /**
         * So, our COUNTER ARRAY WITH SIZE OF 12:
           1 0 2 2 0 2 0 1 1 0 0 1

           Cumulative array:
           cu[0]=1
           cu[1]=cu[0]+ca[1]=1+0=1
           cu[2]=cu[1]+ca[2]=1+2=3
           cu[3]=cu[2]+ca[3]=3+2=5
           cu[4]=cu[3]+ca[4]=5+0=5
           cu[5]=cu[4]+ca[5]=5+2=7
           cu[6]=cu[5]+ca[6]=7+0=7
           cu[7]=cu[6]+ca[7]=7+1=8
           cu[8]=cu[7]+ca[8]=8+1=9
           cu[9]=cu[8]+ca[9]=9+0=9
           cu[10]=cu[9]+ca[10]=9+0=9
           cu[11]= cu[10]+ca[11]=9+1=10

            {1,1,3,5,5,7,7,8,9,9,9,10}
         */

        int* cumulativeArray = getCumulativeArray(counterArray, counterArraySize);
        int* outputArray = new int[arraySize];
        int positionIndexInCumulativeArray;
        int positionInOutputArray;

        for (int i = arraySize - 1; i >= 0; --i)
        {
            positionIndexInCumulativeArray = array[i] - originalArrayMinimumValue;
            positionInOutputArray = cumulativeArray[positionIndexInCumulativeArray] - 1;
            outputArray[positionInOutputArray] = array[i];
            cumulativeArray[positionIndexInCumulativeArray]--;
        }
        copyArray(array, outputArray, arraySize);
        delete[] outputArray;
        delete[] counterArray;
        delete[] cumulativeArray;

    }
};


// ==============================================     RADIX SORT ALGORITHM IMPLEMENTATION
void printStructure(SortingElement* structure, int size)
{
    std::cout << "[ ";
    for (int i = 0; i < size; ++i) {
        std::cout << "{ " << structure[i].getOriginalValue() << " : " << structure[i].getCurrentValue() << " } ";
    }
    std::cout << "]" << std::endl;
}

SortingElement* getStructure(int* array, int size, int digitIndex) {
    SortingElement* structure = new SortingElement[size];
    for (int i = 0; i < size; ++i) {
        SortingElement element = SortingElement(array[i], getDigitByIndex(array[i], digitIndex));
        structure[i] = element;
    }
    return structure;
}

SortingElement* sortStructure(SortingElement* structure, int size) {
    SortingElement* sortedStructure = new SortingElement[size];
    int count[10] = { 0 };

    for (int i = 0; i < size; ++i) {
        int digit = structure[i].getCurrentValue();
        count[digit]++;
    }

    for (int i = 1; i < 10; ++i) {
        count[i] += count[i - 1];
    }

    for (int i = size - 1; i >= 0; --i) {
        int digit = structure[i].getCurrentValue();
        sortedStructure[count[digit] - 1] = structure[i];
        count[digit]--;
    }
    return sortedStructure;
}

void radixSortArrayAsc(int* array, int size) {
    int arrayMaxValue = getArrayMaximum(array, size);
    int amountOfPasses = getAmountOfDigits(arrayMaxValue);

    for (int i = 0; i < amountOfPasses; ++i) {
        SortingElement* structure = getStructure(array, size, i);
        SortingElement* sortedStructure = sortStructure(structure, size);

        for (int j = 0; j < size; ++j) {
            array[j] = sortedStructure[j].getOriginalValue();
        }       
        
        delete[] structure;
        delete[] sortedStructure;         
    }    
}



// ==============================================    BUCKET SORT ALGORITHM IMPLEMENTATION
void bucketSortArrayAsc(int* array, int size) {

    if (size == 0) {
        return;
    }

    if (size == 1) {
        return;
    }
    else if (size == 2) {
        if (array[0] > array[1]) {
            swapValues(array[0], array[1]);
        }
        return;
    }

    std::vector<Bucket> BucketsVector;

    int arrayMinimum = getArrayMinimum(array, size);
    int arrayMaximum = getArrayMaximum(array, size);
    int valuesRange = arrayMaximum - arrayMinimum;
    int bucketCapacity = valuesRange / size;

    int lowestTier = arrayMinimum;
    int highestTier = lowestTier + bucketCapacity;

    for (int i = 0;i < size;++i) {

        if (i == (size - 1)) {
            highestTier = arrayMaximum;
        }
        else {
            highestTier = lowestTier + bucketCapacity;
        }

        Bucket bucket;
        bucket.setInitialNumber(i + 1);
        bucket.setLowestTier(lowestTier);
        bucket.setHighestTier(highestTier);
        BucketsVector.push_back(bucket);

        lowestTier = highestTier;

    };

    for (int i = 0;i < size;++i) {
        for (int j = 0;j < size;++j) {
            BucketsVector[j].assignValueIfInRange(array[i]);
        }
    }

    for (int i = 0;i < size;++i) {
        BucketsVector[i].sort();
    };

    int pierceIndex = 0;
    for (int i = 0;i < size;++i) {
        for (int j = 0;j < BucketsVector[i].getSize();++j) {
            array[pierceIndex] = BucketsVector[i].getValueAt(j);
            pierceIndex++;
        }
    }
}



