#ifndef IBARCODE_API_H
#define IBARCODE_API_H

#include <string>

class IBarcodeAPI {
public:
    virtual ~IBarcodeAPI() = default;
    // Generates a unique Code 128 barcode string.
    virtual std::string generateBarcode() = 0;
};

#endif // IBARCODE_API_H