#ifndef REPOSITORYFACTORY_H
#define REPOSITORYFACTORY_H

#include <memory>
#include "IParameterRepository.h"
#include "ITestTypeRepository.h"
#include "IEmployeeRepository.h"
#include "ILaboratoryRepository.h"
#include "IClientRepository.h"
#include "ITestRepository.h"

class RepositoryFactory {
public:
    virtual ~RepositoryFactory() = default;

    virtual std::shared_ptr<IParameterRepository> getParameterRepository() = 0;
    virtual std::shared_ptr<ITestTypeRepository> getTestTypeRepository() = 0;
    virtual std::shared_ptr<IEmployeeRepository> getEmployeeRepository() = 0;
    virtual std::shared_ptr<ILaboratoryRepository> getLaboratoryRepository() = 0;
    virtual std::shared_ptr<IClientRepository> getClientRepository() = 0;
    virtual std::shared_ptr<ITestRepository> getTestRepository() = 0;
};

#endif // REPOSITORYFACTORY_H
