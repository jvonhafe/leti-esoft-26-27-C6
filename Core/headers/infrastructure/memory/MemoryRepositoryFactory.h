#ifndef MEMORYREPOSITORYFACTORY_H
#define MEMORYREPOSITORYFACTORY_H

#include <memory>
#include "../../domain/RepositoryFactory.h"
#include "../../domain/InMemoryParameterRepository.h"
#include "../../domain/InMemoryTestTypeRepository.h"
#include "../../domain/InMemoryEmployeeRepository.h"
#include "../../domain/InMemoryLaboratoryRepository.h"
#include "../../domain/InMemoryClientRepository.h"
#include "../../domain/InMemoryTestRepository.h"

class MemoryRepositoryFactory : public RepositoryFactory {
private:
    std::shared_ptr<IParameterRepository> parameters = std::make_shared<InMemoryParameterRepository>();
    std::shared_ptr<ITestTypeRepository> testTypes = std::make_shared<InMemoryTestTypeRepository>();
    std::shared_ptr<IEmployeeRepository> employees = std::make_shared<InMemoryEmployeeRepository>();
    std::shared_ptr<ILaboratoryRepository> laboratories = std::make_shared<InMemoryLaboratoryRepository>();
    std::shared_ptr<IClientRepository> clients = std::make_shared<InMemoryClientRepository>();
    std::shared_ptr<ITestRepository> tests = std::make_shared<InMemoryTestRepository>();

public:
    MemoryRepositoryFactory() = default;

    std::shared_ptr<IParameterRepository> getParameterRepository() override;
    std::shared_ptr<ITestTypeRepository> getTestTypeRepository() override;
    std::shared_ptr<IEmployeeRepository> getEmployeeRepository() override;
    std::shared_ptr<ILaboratoryRepository> getLaboratoryRepository() override;
    std::shared_ptr<IClientRepository> getClientRepository() override;
    std::shared_ptr<ITestRepository> getTestRepository() override;
};

#endif // MEMORYREPOSITORYFACTORY_H
