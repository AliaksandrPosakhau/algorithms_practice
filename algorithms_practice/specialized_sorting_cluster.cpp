#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include "serviceModule.h"
#include "sortingModule.h"


// shell sort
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

// pancake sort
// bogo sort