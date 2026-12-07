#pragma once

class ArrayElement {
private:
    int currentIndex;
    int currentValue;

public:
    ArrayElement(int value, int index);

    int getValue() const;
    int getIndex() const;

    void setValue(int value);
    void setIndex(int index);
}; 
