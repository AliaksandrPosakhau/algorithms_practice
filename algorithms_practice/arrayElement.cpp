#include "ArrayElement.h"

ArrayElement::ArrayElement(int value, int index)
    : currentIndex(index), currentValue(value) {
}

int ArrayElement::getValue() const {
    return currentValue;
}

int ArrayElement::getIndex() const {
    return currentIndex;
}

void ArrayElement::setValue(int value) {
    ArrayElement::currentValue = value;
}
void ArrayElement::setIndex(int index) {
    ArrayElement::currentIndex = index;
}
