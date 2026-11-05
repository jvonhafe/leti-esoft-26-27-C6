#ifndef TESTTYPEREPOSITORY_H
#define TESTTYPEREPOSITORY_H

#include <vector>
#include "TestType.h"

class TestTypeRepository {
private:
    std::vector<TestType> testTypes;

public:
    TestTypeRepository() = default;
    
    // Retorna false se o Internal Code ou NHS Code já existirem
    bool save(const TestType& testType);
    
    std::vector<TestType> getTestTypes() const;
};

#endif // TESTTYPEREPOSITORY_H