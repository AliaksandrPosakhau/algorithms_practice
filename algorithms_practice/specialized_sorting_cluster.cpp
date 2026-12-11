#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <random>
#include <fstream>
#include <string>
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


int* getBufferArray(int* array, int startPosition, int endPosition) {
	const int actualCount = endPosition - startPosition;
	int* bufferArray = new int[actualCount];

	for (int i = 0; i < actualCount; ++i) {
		bufferArray[i] = array[startPosition + i];
	}
	return bufferArray;
}

void writeBufferToFile(const int* bufferArray, int count, const std::string& filename) {
	std::ofstream outFile(filename);
	if (!outFile.is_open()) {
		std::cerr << "[Error] Could not open file for writing: " << filename << "\n";
		return;
	}

	for (int i = 0; i < count; ++i) {
		outFile << bufferArray[i] << "\n";
	}	 
}

// Opens all temp files into runFiles, allocates trackerArray,
// reads the first integer from each file into trackerArray, and returns it.
int* getTrackerArray(const std::vector<std::string>& tempFilenames, std::vector<std::ifstream>& runFiles) {
	const int k = static_cast<int>(tempFilenames.size());
	runFiles.resize(k);

	int* trackerArray = new int[k];

	for (int i = 0; i < k; ++i) {
		runFiles[i].open(tempFilenames[i]);

		int firstNumber = 0;
		if (runFiles[i].is_open() && (runFiles[i] >> firstNumber)) {
			trackerArray[i] = firstNumber;
		}
		else {
			trackerArray[i] = INT_MAX;
		}
	}
	return trackerArray;
}

void writeValueToFile(std::ofstream& outFile, const int value) {
	if (outFile.is_open()) {
		outFile << value << " ";
	}
}

void externalSortArrayAsc(int* array, int size) {
	const int bufferSize = 3;
	std::vector<std::string> tempFilenames;
	int runIndex = 0;

	for (int startPosition = 0; startPosition < size; startPosition += bufferSize) {
		const int endPosition = std::min(startPosition + bufferSize, size);
		const int actualCount = endPosition - startPosition;

		int* bufferArray = getBufferArray(array, startPosition, endPosition);
		quickSortArrayAsc(bufferArray, actualCount);

		std::string filename = "run_" + std::to_string(runIndex++) + ".txt";
		writeBufferToFile(bufferArray, actualCount, filename);
		tempFilenames.push_back(filename);		
		delete[] bufferArray;
	}

	std::vector<std::ifstream> runFiles;
	int* trackerArray = getTrackerArray(tempFilenames, runFiles);
	const int k = static_cast<int>(tempFilenames.size());

	
	std::ofstream outFile("sorted_output.txt");
	int outputIndex = 0;

	while (true) {
		// 1. Get minimum from tracker array
		ArrayElement minimum = getMinimumArrayElement(trackerArray, k);

		// 2. Stop when every file has reached EOF (INT_MAX)
		if (minimum.getValue() == INT_MAX) {
			break;
		}

		// 3. Record minimum to output file AND back into array
		writeValueToFile(outFile, minimum.getValue());
		array[outputIndex++] = minimum.getValue();

		// 4. Advance horizontally in runFiles[minIndex]
		const int minIndex = minimum.getIndex();
		int nextValue = 0;
		if (runFiles[minIndex] >> nextValue) {
			trackerArray[minIndex] = nextValue;
		}
		else {
			trackerArray[minIndex] = INT_MAX;
		}
	}

	outFile.close();
	delete[] trackerArray;
	for (int i = 0; i < k; ++i) {
		runFiles[i].close();
		std::remove(tempFilenames[i].c_str());
	}	 
}