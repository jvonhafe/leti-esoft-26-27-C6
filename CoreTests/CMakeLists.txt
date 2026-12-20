project(CoreTests)
add_subdirectory(lib)

add_executable(CoreTests
        domain/shared/StringUtilsTests.cpp
        domain/TestTypeTests.cpp
        domain/ParameterTests.cpp
        domain/EmployeeTests.cpp
        domain/TestTests.cpp
        domain/ClientTests.cpp
        domain/ClinicalAnalysisLaboratoryTests.cpp
        mocks/MockLaboratoryRepository.h
        services/LaboratoryServiceTests.cpp
        domain/TestHistoryTests.cpp
        domain/SampleTests.cpp
        domain/RecordResultsTests.cpp
)

target_include_directories(CoreTests PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/lib/googletest/include
        ${CMAKE_CURRENT_SOURCE_DIR}/lib/googlemock/include
)

target_link_libraries(CoreTests Core gmock gtest gtest_main)
