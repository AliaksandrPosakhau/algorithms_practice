#include "SortingElement.h"

SortingElement::SortingElement(int original, int current)
    : originalValue(original), currentValue(current) {
}


int SortingElement::getOriginalValue() const {
    return originalValue;
}

int SortingElement::getCurrentValue() const {
    return currentValue;
}
 