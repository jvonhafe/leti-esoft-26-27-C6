#ifndef RESULTENTRY_H
#define RESULTENTRY_H

#include <string>

// Raw data of one result typed by the Clinical Chemistry Technologist (US50).
// It is a plain data holder: the Test (which contains the results) is the one
// that validates it and creates the corresponding TestResult (Creator).
struct ResultEntry {
    std::string parameterCode;
    std::string value;
    std::string date;   // date of the chemical analysis (YYYY-MM-DD)
    std::string time;   // time of the chemical analysis (HH:mm)
};

#endif // RESULTENTRY_H
