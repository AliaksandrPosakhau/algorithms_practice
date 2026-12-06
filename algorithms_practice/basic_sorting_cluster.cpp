 
#include <iostream>
#include "serviceModule.h"
#include "sortingModule.h"

void bubbleSortArrayAsc(int* array, int size) { 
	if (!array || size <= 1) return;
	bool isSwapped = false;

	for (int i = 0;i < size-1;++i) {
		if (array[i]>array[i+1]) {
			swapValues(array[i],array[i+1]);
			isSwapped = true;
		}		
	}
	if (isSwapped) {
		bubbleSortArrayAsc(array, size - 1);
	}	
}

void insertionSortArrayAsc(int* array, int size)
{
	if (!array || size <= 1) return;

	if (size==2) {
		if (array[0]>array[1]) {
			swapValues(array[0],array[1]);
		}
	}

	for (int i = 1; i < size; ++i) {
		int currentElementIndex = i;
		int previousElementIndex = i - 1;
		bool isSwapped = false;
	
		if (array[currentElementIndex] < array[currentElementIndex - 1])
		{
			swapValuesInArrayByIndex(array, currentElementIndex, previousElementIndex);
			isSwapped = true;
		}

		if (isSwapped) {
			insertionSortArrayAsc(array,size);
		}
	}	 
}

void selectionSortArrayAsc(int* array, int size)
{
	int minimumSegmentumValue;
	int valueTemporalStorage;

	for (int i = 0; i < size; ++i)
	{
		minimumSegmentumValue = getMinimumInSegment(array, i, size);

		for (int j = i; j < size; ++j)
		{
			if (array[j] == minimumSegmentumValue)
			{
				valueTemporalStorage = array[i];
				array[i] = minimumSegmentumValue;
				array[j] = valueTemporalStorage;
			}
		}		
	}
}