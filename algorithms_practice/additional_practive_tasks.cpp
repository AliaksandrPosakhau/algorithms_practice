#include<iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <fstream>
#include <string>
#include "serviceModule.h"
#include "sortingModule.h"

class ArrayBundle {
public:
	std::vector<std::vector<int>>m_separateArraysContainer;
	std::vector<int> m_trackerArray;
	
	std::vector<int> getSeparateArray(int* array, int size, int startPosition, int endPosition, int bufferSize ) {	
		std::vector<int>separatedArray;
		int separatedArrayIndex = 0;
		for (int i = startPosition;i < endPosition;++i) {			
			separatedArray.push_back(array[i]);
				separatedArrayIndex++;				
		}
		std::sort(separatedArray.begin(), separatedArray.end());
		separatedArray.push_back(INT_MAX);		
		return separatedArray;
	}

	void formSeparateArrays(int* array, int size, int bufferSize) {
		int startBufferPosition = 0;
		int endBufferPosition = bufferSize;
		float amountOfBuffers = size / bufferSize;
		if (size%bufferSize==0) {
			for (int j = 0;j < amountOfBuffers;++j) {
				std::vector<int> separatedArray = getSeparateArray(array,size,startBufferPosition,endBufferPosition,bufferSize);
				m_separateArraysContainer.push_back(separatedArray);
				startBufferPosition = endBufferPosition;
				endBufferPosition += bufferSize;
			}			 	
		}
		else {
			float reminder = size % bufferSize;	 
			int amountOfSeparatedArrays = size / bufferSize;
			
			for (int j = 0;j < amountOfSeparatedArrays;++j) {
				std::vector<int>separatedArray = getSeparateArray(array, size, startBufferPosition, endBufferPosition, bufferSize);
				m_separateArraysContainer.push_back(separatedArray);
				startBufferPosition = endBufferPosition;
				endBufferPosition += bufferSize;
			}

			int sizeOfLastSeparatedArray = reminder + 1;
			std::vector<int> lastSeparatedArray;				
			int lastSeparatedArrayStartPosition = (amountOfSeparatedArrays * bufferSize);
			
			for (int i = lastSeparatedArrayStartPosition;i < size;++i) {
				lastSeparatedArray.push_back(array[i]);				
			}
			lastSeparatedArray.push_back(INT_MAX);
			std::sort(lastSeparatedArray.begin(),lastSeparatedArray.end());
			m_separateArraysContainer.push_back(lastSeparatedArray); 
		}
	}

	ArrayBundle (int* array, int size, int bufferSize) {
		formSeparateArrays(array,size,bufferSize);
	};

	int getBundleSize() {
		int totalSize = 0;
		for (int i = 0;i < m_separateArraysContainer.size();++i) {
			for (int j = 0;j < m_separateArraysContainer[i].size();++j) {
				totalSize++;
			}
		}
		return totalSize;
	}


	std::vector<int>& getTrackerArray() {
		for (int i = 0;i < m_separateArraysContainer.size();++i) {			
			m_trackerArray.push_back(m_separateArraysContainer[i][0]);
		}		 
		return m_trackerArray;
	}
};

int getMinimumElementFromTrackerArray(std::vector<int> trackerArray) {
	int minimum = trackerArray[0];
	for (int i = 0;i < trackerArray.size();++i) {
		if (trackerArray[i]<minimum)
			minimum = trackerArray[i];
	}
	return minimum;
}

int getMinimumElementPositionInTrackerArray(std::vector<int> trackerArray) {
	int minimum = trackerArray[0];
	int minimumIndex = 0;
	for (int i = 0;i < trackerArray.size();++i) {
		if (trackerArray[i] < minimum)
		{
			minimum = trackerArray[i];
			minimumIndex = i;
		}
	}
	return minimumIndex;
}

int getNextElementFollowingMinimimInSeparateArray(std::vector<int> separatedArray, int indexOfFirstFollowingElement) {
	return separatedArray[indexOfFirstFollowingElement + 1];
}

void updateNextElementPositionInTracingMatrix (std::vector<int>& traceMatrixVector, int indexOfPreviousElement, int separatedVectorSize) {
	if (indexOfPreviousElement < separatedVectorSize) {
		traceMatrixVector[indexOfPreviousElement]++;		 
	}	
}

bool isTrackerArrayCycleCompleted(std::vector<int>& trackerArray) {
	for (int i = 0;i < trackerArray.size();++i) {
		if (trackerArray[i]!=INT_MAX) {
			return false;
		}
	}
	return true;
}

/* Given array of integers of size N. Create sorting mechanism of this array using external sort mechanism,
*  if number of buffers may be M. 
*/
void cogitatorSortArrayAsc(int* array, int size, int bufferSize) {
	if (size==0 || size == 1) {
		return;
	}
	else if (size == 2) {
		if (array[0]>array[1]) {
			swapValues(array[0],array[1]);
		}
		return;
	}
	else if (bufferSize >= size) {
		quickSortArrayAsc(array,size);
	}
	else {
		int originalArrayIterator = 0;
		ArrayBundle arraysBundle(array, size, bufferSize);		 
		std::vector <int> trackerArray = arraysBundle.getTrackerArray();
		std::vector<int>positionsTrackerVector;  

		for (int i = 0;i < trackerArray.size();++i) {
			positionsTrackerVector.push_back(1);
		}

		int arrayOutputIterator = 0;
		int MNME = getMinimumElementFromTrackerArray(trackerArray);
		int MNME_index = getMinimumElementPositionInTrackerArray(trackerArray);

		int nextElement;
		int nextElementPositionInOneOfSeparatedArrays= positionsTrackerVector[MNME_index];
		
		while (arrayOutputIterator < arraysBundle.getBundleSize()) {
			 MNME = getMinimumElementFromTrackerArray(trackerArray);
			 MNME_index = getMinimumElementPositionInTrackerArray(trackerArray); 
 
			if (MNME!=INT_MAX) {
				if (arrayOutputIterator<size) {
					array[arrayOutputIterator] = MNME;	
				}				
				arrayOutputIterator++;			 
			}
			else {
				break;
			}
			 
			nextElementPositionInOneOfSeparatedArrays = positionsTrackerVector[MNME_index];			 			 
				nextElement = arraysBundle.m_separateArraysContainer[MNME_index][nextElementPositionInOneOfSeparatedArrays];
				trackerArray[MNME_index] = nextElement;
				updateNextElementPositionInTracingMatrix(positionsTrackerVector, MNME_index, arraysBundle.m_separateArraysContainer[MNME_index].size());			 
		} 	 
	}
}


