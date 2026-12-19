#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "../../Core/headers/domain/TestType.h"
#include "../../Core/headers/domain/InMemoryTestTypeRepository.h"
#include "../../Core/headers/domain/InMemoryParameterRepository.h"
#include "../../Core/headers/domain/services/TestTypeService.h"
#include "../../Core/headers/domain/services/ParameterService.h"
#include "../../Core/headers/controllers/TestTypeController.h"

class TestTypeFixture : public ::testing::Test {
protected:
    std::vector<Parameter> validParams;
    void SetUp() override {
        validParams.push_back(Parameter("P0001", "Name", "Desc", "mg/L", true, 10.0, 20.0));
    }
};

TEST_F(TestTypeFixture, InternalCodeHasExactly4Digits) {
    EXPECT_NO_THROW(TestType("1234", "NHS12", "Valid Test", validParams));
}

TEST_F(TestTypeFixture, InternalCodeThrowsWhenLengthIsInvalid) {
    EXPECT_THROW(TestType("123", "NHS12", "Invalid Test", validParams), std::invalid_argument);
    EXPECT_THROW(TestType("12345", "NHS12", "Invalid Test", validParams), std::invalid_argument);
}

TEST_F(TestTypeFixture, InternalCodeThrowsWhenContainsNonDigits) {
    EXPECT_THROW(TestType("12A4", "NHS12", "Invalid Test", validParams), std::invalid_argument);
}

TEST_F(TestTypeFixture, NHSCodeHasExactly5AlphanumericChars) {
    EXPECT_NO_THROW(TestType("1234", "AB345", "Valid Test", validParams));
}

TEST_F(TestTypeFixture, NHSCodeThrowsWhenLengthIsInvalid) {
    EXPECT_THROW(TestType("1234", "AB34", "Invalid Test", validParams), std::invalid_argument);
}

TEST_F(TestTypeFixture, NHSCodeThrowsWhenContainsSpecialChars) {
    EXPECT_THROW(TestType("1234", "AB-45", "Invalid Test", validParams), std::invalid_argument);
}

TEST(TestTypeRepositoryTest, CannotSaveWithDuplicateCodes) {
    InMemoryTestTypeRepository repo;
    std::vector<Parameter> p;
    TestType baseType("1234", "NHS12", "Base Test", p);
    repo.save(baseType);

    TestType duplicateInternal("1234", "NHS99", "Another Test", p);
    EXPECT_FALSE(repo.save(duplicateInternal));

    TestType duplicateNHS("9999", "NHS12", "Another Test", p);
    EXPECT_FALSE(repo.save(duplicateNHS));
}

// ---------- Service as Creator ----------

TEST_F(TestTypeFixture, ServiceCreatesTestTypeWithoutStoringIt) {
    auto repo = std::make_shared<InMemoryTestTypeRepository>();
    TestTypeService service(repo);
    TestType t = service.create("1234", "NHS12", "Blood Test", validParams);
    EXPECT_EQ(t.getDescription(), "Blood Test");
    EXPECT_TRUE(repo->getTestTypes().empty());
}

TEST_F(TestTypeFixture, ServiceCreateThrowsWhenDataIsInvalid) {
    auto repo = std::make_shared<InMemoryTestTypeRepository>();
    TestTypeService service(repo);
    EXPECT_THROW(service.create("12", "NHS12", "Blood Test", validParams), std::invalid_argument);
}


// ---------- Controller (US10 flow with TestTypeService + ParameterService) ----------

TEST_F(TestTypeFixture, ControllerCreatesAndSavesTestType) {
    auto repo = std::make_shared<InMemoryTestTypeRepository>();
    auto paramRepo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<TestTypeService>(repo);
    auto paramService = std::make_shared<ParameterService>(paramRepo);
    TestTypeController controller(service, paramService);

    ASSERT_TRUE(controller.createTestType("1234", "NHS12", "Blood Test", validParams));
    EXPECT_TRUE(controller.saveTestType());
    EXPECT_EQ(repo->getTestTypes().size(), 1u);
}

TEST_F(TestTypeFixture, ControllerReportsInvalidDataAndSavesNothing) {
    auto repo = std::make_shared<InMemoryTestTypeRepository>();
    auto paramRepo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<TestTypeService>(repo);
    auto paramService = std::make_shared<ParameterService>(paramRepo);
    TestTypeController controller(service, paramService);

    EXPECT_FALSE(controller.createTestType("12", "NHS12", "Blood Test", validParams));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveTestType());
    EXPECT_TRUE(repo->getTestTypes().empty());
}

TEST_F(TestTypeFixture, ControllerReportsDuplicateCodeOnSave) {
    auto repo = std::make_shared<InMemoryTestTypeRepository>();
    auto paramRepo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<TestTypeService>(repo);
    auto paramService = std::make_shared<ParameterService>(paramRepo);

    TestTypeController first(service, paramService);
    ASSERT_TRUE(first.createTestType("1234", "NHS12", "Blood Test", validParams));
    ASSERT_TRUE(first.saveTestType());

    TestTypeController second(service, paramService);
    ASSERT_TRUE(second.createTestType("1234", "NHS99", "Other Test", validParams));
    EXPECT_FALSE(second.saveTestType());
    EXPECT_FALSE(second.getLastError().empty());
    EXPECT_EQ(repo->getTestTypes().size(), 1u);
}