#include <gtest/gtest.h>
#include <stdexcept>
#include "../../Core/headers/domain/TestType.h"
#include "../../Core/headers/domain/TestTypeRepository.h"

class TestTypeFixture : public ::testing::Test {
protected:
    std::vector<Parameter> validParams;
    void SetUp() override {
        validParams.push_back(Parameter("P0001", "Name", "Desc", "mg/L", true, 10.0, 20.0)); // Adicionado 'true'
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
    TestTypeRepository repo;
    std::vector<Parameter> p;
    TestType baseType("1234", "NHS12", "Base Test", p);
    repo.save(baseType);

    TestType duplicateInternal("1234", "NHS99", "Another Test", p);
    EXPECT_FALSE(repo.save(duplicateInternal));

    TestType duplicateNHS("9999", "NHS12", "Another Test", p);
    EXPECT_FALSE(repo.save(duplicateNHS)); 
}