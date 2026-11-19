#include "Bucket.h"
#include <iostream>
#include <algorithm> 

void Bucket::setLowestTier(int value) {
    lowestTier = value;
}

void Bucket::setHighestTier(int value) {
    highestTier = value;
}

void Bucket::setInitialNumber(int value) {
    initialNumber = value;
}

void Bucket::addValue(int value) {
    BucketValuesHandlerVector.push_back(value);
}

void Bucket::sort() {
    std::sort(BucketValuesHandlerVector.begin(), BucketValuesHandlerVector.end());
}

int Bucket::getSize() const {
    return static_cast<int>(BucketValuesHandlerVector.size());
}

int Bucket::getValueAt(int index) const {
    return BucketValuesHandlerVector[index];
}

int Bucket::getInitialNumber() const {
    return initialNumber;
}

int Bucket::getLowestTier() const {
    return lowestTier;
}

int Bucket::getHighestTier() const {
    return highestTier;
}

void Bucket::assignValueIfInRange(int value) {
    if (value >= lowestTier && value <= highestTier) {
        BucketValuesHandlerVector.push_back(value);       
    }
}


