#pragma once
#include "ArrayElement.h"
#include <vector>
 

void log(const char* text);
void log(const std::string& text);
void log(int number);
void log(char symbol);
void const printArray(const int* arrayForPrinting, int size);
void const printArrayCluster(const int* arrayForPrinting, int startPoint, int endPoint);
void printArrayWithIndexes(const int* array, const int size);
void printVector(const std::vector<int>& vector);
void swapValues(int& a, int& b);
void swapValuesInArrayByIndex(int* array, int firstValuePosition, int secondValuePosition);
void mergeTwoArraysWithSorting(int* targetArray, int* firstArray, int sizeOfFirstArray, int* secondArray, int sizeOfSecondArray);
const int getMinimumInSegment(int* array, int startPosition, int arraySize);
const int getLargestElement(int a, int b);
const int getLargestElementIndex(ArrayElement& a, ArrayElement& b);
const int getArrayMinimum(int* array, int size);
const int getArrayMaximum(int* array, int size);
ArrayElement getMaximumArrayelement(const int* array, int size);
ArrayElement getMinimumArrayElement(const int* array, int size);
void copyArray(int* array, int* arraySecond, int size);
const int getDigitByIndex(int number, int index);
const int getAmountOfDigits(int number);
void reverseSubarray(int* array, int startPosition, int endPosition);
bool isArraySortedAsc(int* array, int size);