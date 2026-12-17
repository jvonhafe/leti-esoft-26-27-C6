#include "../../../headers/domain/services/TestTypeService.h"

TestTypeService::TestTypeService(std::shared_ptr<ITestTypeRepository> repo)
    : repo(std::move(repo)) {}

TestType TestTypeService::create(const std::string& internalCode, const std::string& nhsCode,
                                 const std::string& description,
                                 const std::vector<Parameter>& parameters) const {
    return TestType(internalCode, nhsCode, description, parameters);
}

bool TestTypeService::save(const TestType& testType) {
    return repo->save(testType);
}

std::vector<TestType> TestTypeService::getAll() const {
    return repo->getTestTypes();
}
