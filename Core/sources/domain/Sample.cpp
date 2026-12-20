#include "../../headers/domain/Sample.h"
#include <stdexcept>

Sample::Sample(const std::string& barcode) : barcode(barcode) {
    if (barcode.empty()) {
        throw std::invalid_argument("Sample barcode cannot be empty.");
    }
}

std::string Sample::getBarcode() const {
    return barcode;
}