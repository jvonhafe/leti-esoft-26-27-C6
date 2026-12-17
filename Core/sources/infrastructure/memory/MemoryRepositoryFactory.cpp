#include "../../../headers/infrastructure/memory/MemoryRepositoryFactory.h"

std::shared_ptr<IParameterRepository> MemoryRepositoryFactory::getParameterRepository() {
    return parameters;
}

std::shared_ptr<ITestTypeRepository> MemoryRepositoryFactory::getTestTypeRepository() {
    return testTypes;
}

std::shared_ptr<IEmployeeRepository> MemoryRepositoryFactory::getEmployeeRepository() {
    return employees;
}

std::shared_ptr<ILaboratoryRepository> MemoryRepositoryFactory::getLaboratoryRepository() {
    return laboratories;
}

std::shared_ptr<IClientRepository> MemoryRepositoryFactory::getClientRepository() {
    return clients;
}

std::shared_ptr<ITestRepository> MemoryRepositoryFactory::getTestRepository() {
    return tests;
}
