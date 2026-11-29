#include <gtest/gtest.h>
#include <stdexcept>
#include "../../Core/headers/domain/Parameter.h"
#include "../../Core/headers/domain/ParameterRepository.h"

TEST(ParameterTest, CodeHasExactly5AlphanumericChars) {
    EXPECT_NO_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5));
}

TEST(ParameterTest, CodeThrowsWhenLengthIsInvalid) {
    EXPECT_THROW(Parameter("P001", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5), std::invalid_argument);
    EXPECT_THROW(Parameter("P00001", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, CodeThrowsWhenContainsSpecialChars) {
    EXPECT_THROW(Parameter("P0-01", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, ThrowsWhenNameIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, ThrowsWhenDescriptionIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "RBC", "", "10^6/uL", true, 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, ThrowsWhenMetricIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "", true, 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterRepositoryTest, CannotSaveWithDuplicateCode) {
    ParameterRepository repo;
    Parameter firstParam("P0001", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 5.5);
    EXPECT_TRUE(repo.save(firstParam));

    Parameter duplicateParam("P0001", "WBC", "White Blood Cells", "10^9/L", true, 4.5, 11.0);
    EXPECT_FALSE(repo.save(duplicateParam));
}

TEST(ParameterTest, NonNumericMetricDoesNotRequireReferenceValues) {
    EXPECT_NO_THROW(Parameter("P0002", "Covid Result", "Covid-19 test result", "pos/neg", false));
}

TEST(ParameterTest, NumericMetricRequiresMinimumLessThanMaximum) {
    EXPECT_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", true, 5.5, 4.0), std::invalid_argument);
    EXPECT_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", true, 4.0, 4.0), std::invalid_argument);
}