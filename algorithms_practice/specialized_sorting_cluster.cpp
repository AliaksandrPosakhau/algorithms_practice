#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include "serviceModule.h"
#include "sortingModule.h"
 
void shellSortArrayAsc(int* array, int size) {
	if (size == 0) {
		return;
	}
	else if (size == 1) {
		return;
	}
	else if (size == 2) {
		if (array[0] > array[1]) {
			swapValues(array[0], array[1]);
			return;
		}
	}
	else {
		int gap = size / 2;
		
		while (gap>1) {
			for (int i = 0;i+gap<size;++i) {
				if (array[i]>array[gap+1]) {
					swapValues(array[i], array[i+gap]);
				}
			}
			gap = gap / 2;
		}
		if (gap==1) {
			insertionSortArrayAsc(array,size);
		}
	}
}

void pancakeSortArrayAsc(int* array, int size) {
	for (int i = size;i > 1;--i) {
		ArrayElement maximum = getMaximumArrayelement(array, i);
		reverseSubarray(array, 0, maximum.getIndex());
		reverseSubarray(array, 0, i - 1);
	}
}

void bogoSortArrayAsc(int* array, int size) {
	bool isArraySorted = isArraySortedAsc(array, size);
	if (isArraySorted) {
		return;
	}
	else 		 	
	{
				std::random_device rd;
				std::mt19937 rng(rd());
				std::uniform_int_distribution<int> dist(0, size-1);

				while (isArraySorted==false) {
					for (int i = size - 1;i > 0;i--) {						
						const int j = dist(rng);
						swapValues(array[i], array[j]);
						isArraySorted = isArraySortedAsc(array, size);
				}				
		}				 		 
	}		 
}