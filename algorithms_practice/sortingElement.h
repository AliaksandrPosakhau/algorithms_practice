#pragma once
class SortingElement {
private:
    int originalValue;
    int currentValue;

public:

    SortingElement(int original, int current);
    SortingElement() {};

    int getOriginalValue() const;
    int getCurrentValue() const;
};