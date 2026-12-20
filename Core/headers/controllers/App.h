#ifndef APP_H
#define APP_H

#include <memory>
#include <mutex>
#include <string>
#include "../domain/RepositoryFactory.h"
#include "../domain/services/ParameterService.h"
#include "../domain/services/TestTypeService.h"
#include "../domain/services/EmployeeService.h"
#include "../domain/services/LaboratoryService.h"
#include "../domain/services/ClientService.h"
#include "../domain/services/TestService.h"
#include "UserSession.h"
#include "../infrastructure/barcode/IBarcodeAPI.h"

class App {
private:
    static App* instance;
    static std::mutex mutex;
    std::shared_ptr<RepositoryFactory> repoFactory;

    std::shared_ptr<RepositoryFactory> createRepositoryFactory(const std::string& persistenceMode);
    UserSession currentSession;

    std::shared_ptr<IBarcodeAPI> barcodeAPI;

protected:
    App();
    ~App() = default;

public:
    App(App& other) = delete;
    void operator=(const App&) = delete;

    static App* getInstance();

    std::shared_ptr<ParameterService> getParameterService();
    std::shared_ptr<TestTypeService> getTestTypeService();
    std::shared_ptr<EmployeeService> getEmployeeService();
    std::shared_ptr<LaboratoryService> getLaboratoryService();
    std::shared_ptr<ClientService> getClientService();
    std::shared_ptr<TestService> getTestService();
    void setUserSession(const std::string& role, const std::string& userId);
    UserSession getUserSession() const;
    std::shared_ptr<IBarcodeAPI> getBarcodeAPI() const;
};

#endif // APP_H
