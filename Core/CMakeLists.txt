project(Core)

add_library(Core headers/domain/shared/Result.h headers/domain/shared/StringUtils.h sources/domain/shared/Result.cpp sources/domain/shared/StringUtils.cpp
        headers/domain/TestType.h
        headers/domain/TestTypeRepository.h
        headers/controllers/TestTypeController.h
        headers/domain/Parameter.h
        sources/controllers/TestTypeController.cpp
        sources/controllers/ParameterController.cpp
        sources/domain/shared/Result.cpp
        sources/domain/shared/StringUtils.cpp
        sources/domain/TestType.cpp
        sources/domain/TestTypeRepository.cpp
        sources/domain/Parameter.cpp
        sources/domain/ParameterRepository.cpp
)
