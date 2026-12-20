add_library(Core
        # Headers - Shared
        headers/domain/shared/Result.h
        headers/domain/shared/StringUtils.h
        # Headers - Domain
        headers/domain/TestType.h
        headers/domain/ITestTypeRepository.h
        headers/domain/InMemoryTestTypeRepository.h
        headers/domain/Parameter.h
        headers/domain/IParameterRepository.h
        headers/domain/InMemoryParameterRepository.h
        headers/domain/Employee.h
        headers/domain/IEmployeeRepository.h
        headers/domain/InMemoryEmployeeRepository.h
        headers/domain/SpecialistDoctor.h
        headers/domain/ClinicalAnalysisLaboratory.h
        headers/domain/ILaboratoryRepository.h
        headers/domain/InMemoryLaboratoryRepository.h
        headers/domain/Client.h
        headers/domain/IClientRepository.h
        headers/domain/InMemoryClientRepository.h
        headers/domain/Test.h
        headers/domain/ITestRepository.h
        headers/domain/InMemoryTestRepository.h
        headers/domain/RepositoryFactory.h
        headers/domain/TestResult.h
        headers/domain/Report.h
        # Headers - Controllers
        headers/controllers/TestTypeController.h
        headers/controllers/ParameterController.h
        headers/controllers/EmployeeController.h
        headers/controllers/RegisterTestController.h
        headers/controllers/RegisterClientController.h
        headers/controllers/RegisterLaboratoryController.h
        headers/controllers/ConfigFileReader.h
        headers/infrastructure/memory/MemoryRepositoryFactory.h
        headers/controllers/UserSession.h
        headers/controllers/ViewTestHistoryController.h
        # Headers - Services
        headers/domain/services/ParameterService.h
        headers/domain/services/TestTypeService.h
        headers/domain/services/EmployeeService.h
        headers/domain/services/LaboratoryService.h
        headers/domain/services/ClientService.h
        headers/domain/services/TestService.h

        headers/controllers/App.h

        # Sources - Shared
        sources/domain/shared/Result.cpp
        sources/domain/shared/StringUtils.cpp
        # Sources - Domain
        sources/domain/TestType.cpp
        sources/domain/InMemoryTestTypeRepository.cpp
        sources/domain/Parameter.cpp
        sources/domain/InMemoryParameterRepository.cpp
        sources/domain/Employee.cpp
        sources/domain/InMemoryEmployeeRepository.cpp
        sources/domain/SpecialistDoctor.cpp
        sources/domain/ClinicalAnalysisLaboratory.cpp
        sources/domain/InMemoryLaboratoryRepository.cpp
        sources/domain/Client.cpp
        sources/domain/InMemoryClientRepository.cpp
        sources/domain/Test.cpp
        sources/domain/InMemoryTestRepository.cpp
        sources/domain/TestResult.cpp
        sources/domain/Report.cpp
        # Sources - Controllers
        sources/controllers/TestTypeController.cpp
        sources/controllers/ParameterController.cpp
        sources/controllers/EmployeeController.cpp
        sources/controllers/RegisterTestController.cpp
        sources/controllers/RegisterClientController.cpp
        sources/controllers/RegisterLaboratoryController.cpp
        sources/infrastructure/memory/MemoryRepositoryFactory.cpp
        sources/controllers/ViewTestHistoryController.cpp
        # Sources - Services
        sources/domain/services/ParameterService.cpp
        sources/domain/services/TestTypeService.cpp
        sources/domain/services/EmployeeService.cpp
        sources/domain/services/LaboratoryService.cpp
        sources/domain/services/ClientService.cpp
        sources/domain/services/TestService.cpp

        sources/controllers/App.cpp
        headers/domain/Sample.h
        sources/domain/Sample.cpp
        headers/infrastructure/barcode/IBarcodeAPI.h
        headers/infrastructure/barcode/SimulatedBarcodeAPI.h
        sources/infrastructure/barcode/SimulatedBarcodeAPI.cpp
        headers/controllers/RecordSamplesController.h
        headers/controllers/RecordResultsController.h
        headers/domain/ResultEntry.h
        sources/controllers/RecordSamplesController.cpp
        sources/controllers/RecordResultsController.cpp
)