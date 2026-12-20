#include "../../headers/controllers/App.h"
#include "../../headers/controllers/ConfigFileReader.h"
#include "../../headers/infrastructure/memory/MemoryRepositoryFactory.h"
#include "../../headers/infrastructure/barcode/SimulatedBarcodeAPI.h"

App* App::instance{nullptr};
std::mutex App::mutex;

App::App() {
    ConfigFileReader reader;
    ConfigObject cfg = reader.readConfig("config.ini");
    this->repoFactory = createRepositoryFactory(cfg.persistenceMode);
    this->barcodeAPI = std::make_shared<SimulatedBarcodeAPI>();
}

App* App::getInstance() {
    std::lock_guard<std::mutex> lock(mutex);
    if (instance == nullptr) {
        instance = new App();
    }
    return instance;
}

std::shared_ptr<RepositoryFactory> App::createRepositoryFactory(const std::string& persistenceMode) {
    (void)persistenceMode;
    return std::make_shared<MemoryRepositoryFactory>();
}

std::shared_ptr<ParameterService> App::getParameterService() {
    return std::make_shared<ParameterService>(repoFactory->getParameterRepository());
}

std::shared_ptr<TestTypeService> App::getTestTypeService() {
    return std::make_shared<TestTypeService>(repoFactory->getTestTypeRepository());
}

std::shared_ptr<EmployeeService> App::getEmployeeService() {
    return std::make_shared<EmployeeService>(repoFactory->getEmployeeRepository());
}

std::shared_ptr<LaboratoryService> App::getLaboratoryService() {
    return std::make_shared<LaboratoryService>(repoFactory->getLaboratoryRepository());
}

std::shared_ptr<ClientService> App::getClientService() {
    return std::make_shared<ClientService>(repoFactory->getClientRepository());
}

std::shared_ptr<TestService> App::getTestService() {
    return std::make_shared<TestService>(repoFactory->getTestRepository());
}

void App::setUserSession(const std::string& role, const std::string& userId) {
    currentSession.role = role;
    currentSession.userId = userId;
}

UserSession App::getUserSession() const {
    return currentSession;
}

std::shared_ptr<IBarcodeAPI> App::getBarcodeAPI() const {
    return barcodeAPI;
}