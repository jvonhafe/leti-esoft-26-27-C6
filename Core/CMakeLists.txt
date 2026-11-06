add_library(Core
        # Headers - Shared
        headers/domain/shared/Result.h
        headers/domain/shared/StringUtils.h
        # Headers - Domain
        headers/domain/TestType.h
        headers/domain/TestTypeRepository.h
        headers/domain/Parameter.h
        headers/domain/ParameterRepository.h
        headers/domain/Employee.h
        headers/domain/EmployeeRepository.h
        headers/domain/SpecialistDoctor.h
        # Headers - Controllers
        headers/controllers/TestTypeController.h
        headers/controllers/ParameterController.h
        headers/controllers/EmployeeController.h

        # Sources - Shared
        sources/domain/shared/Result.cpp
        sources/domain/shared/StringUtils.cpp
        # Sources - Domain
        sources/domain/TestType.cpp
        sources/domain/TestTypeRepository.cpp
        sources/domain/Parameter.cpp
        sources/domain/ParameterRepository.cpp
        sources/domain/Employee.cpp
        sources/domain/EmployeeRepository.cpp
        sources/domain/SpecialistDoctor.cpp
        # Sources - Controllers
        sources/controllers/TestTypeController.cpp
        sources/controllers/ParameterController.cpp
        sources/controllers/EmployeeController.cpp
)