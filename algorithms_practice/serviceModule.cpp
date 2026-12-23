#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include "serviceModule.h"

void log(const char* text) {
	std::cout << text << '\n';
}

void log(const std::string& text) {
	std::cout << text << '\n';
}

void log(int number) {
	std::cout << number << '\n';
}

void log(char symbol) {
	std::cout << symbol << '\n';
}

void const printArray(const int *arrayForPrinting, int size) {
 
	std::cout << "[ ";
		for (int i = 0;i < size;++i) {
			std::cout << " " << arrayForPrinting[i] << " ";
		};
		std::cout << " ]" << std::endl;
}

void const printArrayCluster(const int* arrayForPrinting, int startPoint, int endPoint) {

	std::cout << "[ ";
	for (int i = startPoint;i <= endPoint;++i) {
		std::cout << " " << arrayForPrinting[i] << " ";
	};
	std::cout << " ]" << std::endl;
}

void printArrayWithIndexes(const int* array, const int size) {
	std::cout << " " << std::endl;
	std::cout << " " << std::endl;
	if (array == nullptr || size <= 0) {
		std::cout << "elements : [ ]" << std::endl;
		std::cout << "indexes  : [ ]" << std::endl;
		return;
	}

	int maxTokenLength = 1;
	for (int i = 0; i < size; ++i) {
		int valueLen = static_cast<int>(std::to_string(array[i]).length());
		int indexLen = static_cast<int>(std::to_string(i).length());
		maxTokenLength = std::max({ maxTokenLength, valueLen, indexLen });
	}
		
	const int columnWidth = maxTokenLength + 2;
	
	std::cout << "elements : [";
	for (int i = 0; i < size; ++i) {
		std::cout << std::setw(columnWidth) << array[i];
	}
	std::cout << "  ]" << std::endl;
		
	std::cout << "indexes  : [";
	for (int i = 0; i < size; ++i) {
		std::cout << std::setw(columnWidth) << i;
	}
	std::cout << "  ]" << std::endl; 
}

void printVector(const std::vector<int>& vector) 
{
	std::cout << "[ ";
	for (int i = 0;i < vector.size();++i) {
		std::cout << " " << vector[i] << " ";
	};
	std::cout << " ]" << std::endl;
}

void swapValues(int &a, int &b) {
	int temp = a;
	a = b;
	b = temp;
}

void swapValuesInArrayByIndex(int* array, int posOne, int posTwo)
{
	int temp = array[posOne];
	array[posOne] = array[posTwo];
	array[posTwo] = temp;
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

const int getMinimumInSegment(int* array, int startPosition, int arraySize)
{
	int arrayMinimumValue = array[startPosition];
	for (int i = startPosition; i < arraySize; i++)
	{
		if (array[i] < arrayMinimumValue)
		{
			arrayMinimumValue = array[i];
		}
	}
	return arrayMinimumValue;
}

const int getLargestElement(int a, int b) {
	if (a > b) return a;
	return b;
}

const int getLargestElementIndex(ArrayElement &a, ArrayElement &b) {
	if (a.getValue() > b.getValue()) return a.getIndex();
	return b.getIndex();
};

const int getArrayMinimum(int* array, int size)
{
	int currentMinimum = array[0];

	for (int i = 0; i < size; ++i)
	{
		if (array[i] < currentMinimum)
		{
			currentMinimum = array[i];
		}
	}

	return currentMinimum;
}

const int getArrayMaximum(int* array, int size)
{
	int currentMaximum = array[0];

	for (int i = 0; i < size; ++i)
	{
		if (array[i] > currentMaximum)
		{
			currentMaximum = array[i];
		}
	}

	return currentMaximum;
}

ArrayElement getMaximumArrayelement(const int* array, int size)
{
	int currentMaximum = array[0];
	ArrayElement maximumElement(currentMaximum,0);

	for (int i = 0; i < size; ++i)
	{
		if (array[i] > currentMaximum)
		{
			currentMaximum = array[i];
			maximumElement.setIndex(i);
			maximumElement.setValue(currentMaximum);
		}
	}
	return maximumElement;
}

ArrayElement getMinimumArrayElement(const int* array, int size)
{
	int currentMinimum = array[0];
	ArrayElement minimumElement(currentMinimum, 0);

	for (int i = 0; i < size; ++i)
	{
		if (array[i] < currentMinimum)
		{
			currentMinimum = array[i];
			minimumElement.setIndex(i);
			minimumElement.setValue(currentMinimum);
		}
	}
	return minimumElement;
}

void copyArray(int* array, int* arraySecond, int size) {
	for (int i = 0;i < size;++i) {
		array[i] = arraySecond[i];
	}
}

const int getDigitByIndex(int number, int index) {
	number = std::abs(number);
	for (int i = 0; i < index; i++) {
		number /= 10;
	}
	return number % 10;
}

const int getAmountOfDigits(int number) {
	if (number == 0) {
		return 1;
	}

	number = std::abs(number);
	int count = 0;

	while (number > 0) {
		number /= 10;
		count++;
	}

	return count;
}

void reverseSubarray(int* array, int startPosition, int endPosition) {
	
	if (startPosition == endPosition) {
		return;
	} 
	else if ((endPosition-startPosition)==1) {
		swapValues(array[startPosition], array[endPosition]);
		return;
	}
	else {
		swapValues(array[startPosition], array[endPosition]);
		startPosition++;
		endPosition--;
		reverseSubarray(array, startPosition, endPosition);
	}
}

bool isArraySortedAsc(int* array, int size) {	
	for (int i = 0;i+1 < size;++i) {
		if (array[i] > array[i + 1]) {
			return false;
		}
	}	 
	return true;
}