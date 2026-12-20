#include "../../headers/domain/Report.h"
#include <stdexcept>

Report::Report(const std::string& diagnosis,
               const std::string& date,
               const std::string& doctorName)
    : diagnosis(diagnosis), date(date), doctorName(doctorName) {
    if (diagnosis.find_first_not_of(" \t\r\n") == std::string::npos) {
        throw std::invalid_argument("Diagnosis report cannot be empty.");
    }
}

std::string Report::getDiagnosis() const { return diagnosis; }
std::string Report::getDate() const { return date; }
std::string Report::getDoctorName() const { return doctorName; }
