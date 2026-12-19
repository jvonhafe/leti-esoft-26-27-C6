#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "../../Core/headers/domain/Parameter.h"
#include "../../Core/headers/domain/InMemoryParameterRepository.h"
#include "../../Core/headers/domain/services/ParameterService.h"
#include "../../Core/headers/controllers/ParameterController.h"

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
    InMemoryParameterRepository repo;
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

// ---------- Service as Creator ----------

TEST(ParameterServiceTest, CreatesNumericParameterWithoutStoringIt) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    ParameterService service(repo);
    Parameter p = service.create("P0001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5);
    EXPECT_TRUE(p.getIsNumericMetric());
    EXPECT_EQ(p.getMinimumReferenceValue(), 4.0);
    EXPECT_TRUE(repo->getParameters().empty());
}

TEST(ParameterServiceTest, CreatesNonNumericParameter) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    ParameterService service(repo);
    Parameter p = service.create("P0002", "Covid Result", "Covid-19 test result", "pos/neg");
    EXPECT_FALSE(p.getIsNumericMetric());
}

TEST(ParameterServiceTest, CreateThrowsWhenDataIsInvalid) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    ParameterService service(repo);
    EXPECT_THROW(service.create("P1", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5), std::invalid_argument);
}


// ---------- Controller (US11 flow with ParameterService) ----------

TEST(ParameterControllerTest, CreatesAndSavesNumericParameter) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<ParameterService>(repo);
    ParameterController controller(service);

    ASSERT_TRUE(controller.createParameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5));
    EXPECT_TRUE(controller.saveParameter());
    EXPECT_EQ(repo->getParameters().size(), 1u);
}

TEST(ParameterControllerTest, CreatesAndSavesNonNumericParameter) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<ParameterService>(repo);
    ParameterController controller(service);

    ASSERT_TRUE(controller.createParameter("P0002", "Covid Result", "Covid-19 test result", "pos/neg"));
    EXPECT_TRUE(controller.saveParameter());
    EXPECT_FALSE(repo->getParameters()[0].getIsNumericMetric());
}

TEST(ParameterControllerTest, InvalidDataIsReportedAndNothingIsSaved) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<ParameterService>(repo);
    ParameterController controller(service);

    EXPECT_FALSE(controller.createParameter("P1", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveParameter());
    EXPECT_TRUE(repo->getParameters().empty());
}

TEST(ParameterControllerTest, DuplicateCodeIsReportedOnSave) {
    auto repo = std::make_shared<InMemoryParameterRepository>();
    auto service = std::make_shared<ParameterService>(repo);
    ParameterController first(service);
    ASSERT_TRUE(first.createParameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5));
    ASSERT_TRUE(first.saveParameter());

    ParameterController second(service);
    ASSERT_TRUE(second.createParameter("P0001", "WBC", "White Blood Cells", "10^9/L", 4.5, 11.0));
    EXPECT_FALSE(second.saveParameter());
    EXPECT_FALSE(second.getLastError().empty());
    EXPECT_EQ(repo->getParameters().size(), 1u);
}