#ifndef SAMPLE_H
#define SAMPLE_H

#include <string>

class Sample {
private:
    std::string barcode;

public:
    explicit Sample(const std::string& barcode);
    std::string getBarcode() const;
};

#endif // SAMPLE_H