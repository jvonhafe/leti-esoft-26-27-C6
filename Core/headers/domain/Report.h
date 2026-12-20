#ifndef REPORT_H
#define REPORT_H

#include <string>

class Report {
private:
    std::string diagnosis;
    std::string date;
    std::string doctorName;

public:
    Report(const std::string& diagnosis,
           const std::string& date,
           const std::string& doctorName = "");

    std::string getDiagnosis() const;
    std::string getDate() const;
    std::string getDoctorName() const;
};

#endif // REPORT_H
