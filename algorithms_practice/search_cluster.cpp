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

int binarySearchArrayFragment(const int* array, const int target, int startPoint, int endPoint) {
		int size = (endPoint - startPoint)+1;	 
		int startPointer = startPoint;
		int endPointer = endPoint;
		int middlePointer = size / 2; 

		while (startPointer <= endPointer) {
			int middlePointer = startPointer + (endPointer - startPointer) / 2;
			if (target < array[middlePointer]) {
				endPointer = middlePointer - 1;
			}
			else if (target > array[middlePointer]) {
				startPointer = middlePointer + 1;
			}
			else if (array[middlePointer] == target) {
				return middlePointer;
			}
		}	 
	return -1;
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

int exponentiallySearchArray(const int* array, const int size, const int target) {
	if (size <= 0) {
		return -1;
	}
	else if (size == 1) {
		if (array[0]==target) {
			return 0;
		} 
	}
	else if (size == 2) {
		for (int i = 0;i < size;++i) {
			if (array[i] == target) {
				return i;
			}
		}
		return -1;
	}
	else {
		int currentMarker = 1;
		int previousMarker = currentMarker;
		int startPoint = 0;
		int endPoint = 0;

		while (currentMarker < size && array[currentMarker] < target) {
			previousMarker = currentMarker;
			currentMarker *= 2;
		}

		startPoint = previousMarker;
		endPoint = std::min(currentMarker,(size-1));
		return binarySearchArrayFragment(array,target,startPoint,endPoint);		
	}
		return -1;
}

int interpolationSearchArray(const int* array, const int size, const int target) {
	if (size == 0) {
		return -1;
	}
	else if (size == 1) {
		if (array[0] == target) {
			return 0;
		}
		else return -1;
	}
	else if (size == 2) {
		for (int i = 0;i < size;++i) {
			if (array[i] == target) {
				return i;
			}
		}
		return -1;
	}
	else {
		int startPointer = 0;
		int endPointer = size - 1;
		int interpolationProbePointer = startPointer + static_cast<int>(
			(static_cast<long long>(target - array[startPointer]) * (endPointer - startPointer)) /
			(array[endPointer] - array[startPointer])
			);

		while (startPointer <= endPointer && target >= array[startPointer] && target <= array[endPointer]) {

			if (array[startPointer] == array[endPointer]) {
				if (array[startPointer] == target) {
					return startPointer;
				}
				return -1;
			}

			interpolationProbePointer = startPointer + static_cast<int>(
				(static_cast<long long>(target - array[startPointer]) * (endPointer - startPointer)) /
				(array[endPointer] - array[startPointer])
				);
			if (target < array[interpolationProbePointer]) {
				endPointer = interpolationProbePointer - 1;
			}
			else if (target > array[interpolationProbePointer]) {
				startPointer = interpolationProbePointer + 1;
			}
			else if (array[interpolationProbePointer] == target) {
				return interpolationProbePointer;
			}
		}
	}
	return -1;
}