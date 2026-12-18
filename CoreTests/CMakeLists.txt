project(CoreTests)
add_subdirectory(lib)
include_directories(${gtest_SOURCE_DIR}/include ${gtest_SOURCE_DIR})
include_directories(${gmock_SOURCE_DIR}/include ${gmock_SOURCE_DIR})

add_executable(CoreTests
        domain/shared/StringUtilsTests.cpp
        domain/TestTypeTests.cpp
        domain/ParameterTests.cpp
        domain/EmployeeTests.cpp
        domain/TestTests.cpp
        domain/ClientTests.cpp
        domain/ClinicalAnalysisLaboratoryTests.cpp
        services/LaboratoryServiceTests.cpp
)

target_link_libraries(CoreTests Core)
target_link_libraries(CoreTests gtest gtest_main gmock)