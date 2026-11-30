#include <iostream>
#include <vector>
#include <algorithm>
#include "serviceModule.h"
#include "sortingModule.h"

// ==============================================    TIM SORT ALGORITHM IMPLEMENTATION

struct Chunk {
	int startPosition;
	int lastPosition;
	int length;	

	Chunk(int startPosition, int length, int lastPosition) :
		startPosition(startPosition), length(length), lastPosition(lastPosition)
	{};
};

Chunk getChunk(int* array, int size, int startPosition) {	 
	if (startPosition >= size - 1) {
		return Chunk(startPosition, 1, size - 1);
	}

	int chunkLength = 2;
	if (array[startPosition] > array[startPosition + 1]) {
		swapValues(array[startPosition], array[startPosition + 1]);
	}
	 
	for (int i = startPosition + 1; i + 1 < size; ++i) {
		if (array[i] <= array[i + 1]) {
			chunkLength++;
		}
		else {
			 
			chunkLength++;
			return Chunk(startPosition, chunkLength, i + 1);
		}
	}	 
	return Chunk(startPosition, chunkLength, size - 1);
}

void sortChunk(const Chunk& chunk, int* array) {
	if (chunk.length > 1) {
		insertionSortArrayAsc(array + chunk.startPosition, chunk.length);
	}
}

Chunk mergeTwoChunks(int* array, const Chunk& left, const Chunk& right, std::vector<int>& scratch) {
	 
	for (int i = 0; i < left.length; ++i) {
		scratch[i] = array[left.startPosition + i];
	}

	int i = 0;                        
	int j = right.startPosition;      
	int k = left.startPosition;      
	const int rightEnd = right.lastPosition;

	 
	while (i < left.length && j <= rightEnd) {
		if (scratch[i] <= array[j]) {
			array[k++] = scratch[i++];
		}
		else {
			array[k++] = array[j++];
		}
	}
	 
	while (i < left.length) {
		array[k++] = scratch[i++];
	}	 

	return Chunk(left.startPosition, left.length + right.length, right.lastPosition);
}

/*
This very specific sorting based on several distinctive steps.

Step 1. We need to go through original array and detect segments of array what might be already sorted.
It might be fragments of any length. When we detect such fragment - we form so called "Chunk" - this is a fragment of array where elements 
already sorted and it touches next element what not sorted - it simply been taken into chunk to be sorted later by using already existed 
insertionSortArrayAsc() sorting method. So chunk - it is a set already sorted elements like 0,6,9 and plus one who breaks the sort - 5 - so chunk 
will hold  0,6,9,5 - then to be put in sorting and became 0,5,6,9 - and then put to array of other chunks.
If array is completely unsorted - we take minimal chunk as two elements and sorting them simply by swapping them. 

Step 2. After we formed array of chunks - chunks is not subarrays - it is a data structures which DESCRIBES - just describes sorting order of elements 
in array - each one having starting position, length and ending position - our task became to somehow merge those array of chunks until it became sorted array.
Note again - that we need to do some actions upon original array based on array of chunk data structures. Here it implemented like tournament recursive merge - 
when chunk 1 merges with chunk 2 and we receiving summary chunk. 
those summary chunks we pushing into another vector array and after every cycle we move this summarized vector to original one, by that rewriting original one as summarized. 
So original one became summarized.
 */
void timSortArrayAsc(int* array, int size) {
	if (size==0) {
		return;
	}
	else if (size ==1) {
		return;
	}
	else if (size ==2) {
		if (array[0]>array[1]) {
			swapValues(array[0],array[1]);
			return;
		}
	}
	else {
		int startPosition = 0;
		std::vector<Chunk> chunksVector;	

		// STEP 1 - FORMING CHUNKS
		while (startPosition<size) {
			Chunk chunk = getChunk(array, size, startPosition);
			sortChunk(chunk, array);
			chunksVector.push_back(chunk);
			startPosition = chunk.lastPosition + 1;
		}

		// STEP 2 - MERGING CHUNKS INTO ONE ARRAY
		if (chunksVector.size() == 1) {
			return;
		};

		std::vector<int> scratch(size);

		while (chunksVector.size() > 1) {
			std::vector<Chunk> nextPass;
			for (size_t i = 0; i < chunksVector.size(); i += 2) {
				if (i + 1 < chunksVector.size()) {
					nextPass.push_back(mergeTwoChunks(array, chunksVector[i], chunksVector[i + 1], scratch));
				}
				else {					 
					nextPass.push_back(chunksVector[i]);
				}
			}
			chunksVector = std::move(nextPass);
		}
		
	}	
}