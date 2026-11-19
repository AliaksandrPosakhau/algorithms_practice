#pragma once
#include <vector>

class Bucket {
private:
    std::vector<int> BucketValuesHandlerVector;

    int lowestTier = 0;
    int highestTier = 0;
    int initialNumber = 0;

public:
    void setLowestTier(int value);
    void setHighestTier(int value);
    void setInitialNumber(int value);

    void addValue(int value);
    void sort();

    int getSize() const;
    int getValueAt(int index) const;
    int getInitialNumber() const;
    int getLowestTier() const;
    int getHighestTier() const;

    void assignValueIfInRange(int value);
};


