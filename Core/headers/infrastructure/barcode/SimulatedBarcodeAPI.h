#ifndef SIMULATED_BARCODE_API_H
#define SIMULATED_BARCODE_API_H

#include "IBarcodeAPI.h"
#include <cstdint>
#include <string>

class SimulatedBarcodeAPI : public IBarcodeAPI {
private:
    uint64_t nextSequence = 1;

public:
    SimulatedBarcodeAPI() = default;
    std::string generateBarcode() override;
};

#endif // SIMULATED_BARCODE_API_H