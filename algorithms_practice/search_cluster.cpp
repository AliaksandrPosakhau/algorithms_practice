#include <iostream> 
#include "serviceModule.h" 
#include "searchModule.h"

int linearSearchArray(const int* array, const int size, const int target) {
	int targetElementIndex = -1;
	for (int i = 0;i < size;++i) {
		if (array[i]==target) {
			targetElementIndex = i;
			break;
		} 
	}
	return targetElementIndex;
}

int binarySearchArray(const int* array, const int size, const int target) {
	if (size==0) {
		return -1;
	}
	else if (size==1) {
		if (array[0] == target) {
			return 0;
		}
		else return -1;			
	}
	else if (size ==2) {
		for (int i = 0;i < size;++i) {
			if (array[i] == target) {
				return i;
			}			
		}
		return -1;
	}
	else {
		int startPointer = 0;
		int endPointer = size-1;
		int middlePointer = size / 2;
		int bufferSize = size;
  
		while (startPointer <= endPointer) {
			int middlePointer = startPointer + (endPointer - startPointer) / 2;
			if (target<array[middlePointer]) {
				endPointer = middlePointer - 1;							
			} else if (target > array[middlePointer]) {
				startPointer = middlePointer + 1;		
			} else if (array[middlePointer] == target) {
				return middlePointer;
			}
		}		 
	}
	return -1;
}