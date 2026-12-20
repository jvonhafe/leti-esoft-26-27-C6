#include "../../../headers/infrastructure/barcode/SimulatedBarcodeAPI.h"
#include <iomanip>
#include <sstream>

std::string SimulatedBarcodeAPI::generateBarcode() {
    std::ostringstream oss;
    // Simulated Code 128 string (alphanumeric, guaranteed unique per instance).
    oss << "C128-" << std::setw(10) << std::setfill('0') << nextSequence++;
    return oss.str();
}