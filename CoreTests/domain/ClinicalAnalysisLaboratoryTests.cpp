#include <gtest/gtest.h>
#include <memory>
#include <stdexcept>
#include "../../Core/headers/domain/ClinicalAnalysisLaboratory.h"
#include "../../Core/headers/domain/InMemoryLaboratoryRepository.h"
#include "../../Core/headers/domain/services/LaboratoryService.h"
#include "../../Core/headers/controllers/RegisterLaboratoryController.h"

// Domain validation

TEST(ClinicalAnalysisLaboratoryTest, ValidLaboratoryCreation) {
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua da Alegria 100", "221234567",
                                               "porto@uklabs.co.uk", "08:00", "18:00"));
}

TEST(ClinicalAnalysisLaboratoryTest, InvalidCodeThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB1", "Rua A", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB001", "Rua A", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LA-01", "Rua A", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LA 01", "Rua A", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("", "Rua A", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
}

TEST(ClinicalAnalysisLaboratoryTest, InvalidAddressThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "   ", "221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
}

TEST(ClinicalAnalysisLaboratoryTest, InvalidPhoneNumberThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "1234567890123456", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "+351221234567", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "22123456A", "a@b.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_NO_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "004412345678901", "a@b.com", "08:00", "18:00"));
}

TEST(ClinicalAnalysisLaboratoryTest, InvalidEmailThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "labemail.com", "08:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "lab@domain", "08:00", "18:00"), std::invalid_argument);
}

TEST(ClinicalAnalysisLaboratoryTest, InvalidOpeningOrClosingHoursThrowsException) {
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "a@b.com", "25:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "a@b.com", "08:60", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "a@b.com", "8:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "a@b.com", "18:00", "18:00"), std::invalid_argument);
    EXPECT_THROW(ClinicalAnalysisLaboratory("LAB01", "Rua A", "221234567", "a@b.com", "18:00", "08:00"), std::invalid_argument);
}

// AC14-1

class LaboratoryRepositoryFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryLaboratoryRepository> repo = std::make_shared<InMemoryLaboratoryRepository>();
    LaboratoryService service{repo};

    void SetUp() override {
        ASSERT_TRUE(repo->save(ClinicalAnalysisLaboratory("LAB01", "Rua da Alegria 100", "221234567",
                                                          "porto@uklabs.co.uk", "08:00", "18:00")));
    }
};

TEST_F(LaboratoryRepositoryFixture, CreatesLaboratoryWithoutStoringIt) {
    ClinicalAnalysisLaboratory lab = service.create("LAB02", "Av. Liberdade 10", "211234567",
                                                    "lisbon@uklabs.co.uk", "08:30", "19:00");
    EXPECT_EQ(lab.getCode(), "LAB02");
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(LaboratoryRepositoryFixture, SavesLaboratoryWithUniqueData) {
    ClinicalAnalysisLaboratory lab("LAB02", "Av. Liberdade 10", "211234567",
                                   "lisbon@uklabs.co.uk", "08:30", "19:00");
    EXPECT_TRUE(repo->save(lab));
    EXPECT_EQ(repo->getAll().size(), 2u);
    EXPECT_TRUE(repo->findByCode("lab02").has_value());
}

TEST_F(LaboratoryRepositoryFixture, RejectsDuplicateCodeCaseInsensitive) {
    ClinicalAnalysisLaboratory duplicateLab("lab01", "Rua B 20", "211234567",
                                            "other@uklabs.co.uk", "08:00", "18:00");
    EXPECT_FALSE(repo->save(duplicateLab));
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(LaboratoryRepositoryFixture, RejectsDuplicatePhoneNumber) {
    ClinicalAnalysisLaboratory duplicatePhone("LAB02", "Rua B 20", "221234567",
                                              "other@uklabs.co.uk", "08:00", "18:00");
    EXPECT_FALSE(repo->save(duplicatePhone));
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(LaboratoryRepositoryFixture, RejectsDuplicateEmailCaseInsensitive) {
    ClinicalAnalysisLaboratory duplicateEmail("LAB02", "Rua B 20", "211234567",
                                              "PORTO@UKLABS.CO.UK", "08:00", "18:00");
    EXPECT_FALSE(repo->save(duplicateEmail));
    EXPECT_EQ(repo->getAll().size(), 1u);
}


// Controller US14 (with Services)

class RegisterLaboratoryControllerFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryLaboratoryRepository> labRepo;
    std::shared_ptr<LaboratoryService> labService;

    void SetUp() override {
        labRepo = std::make_shared<InMemoryLaboratoryRepository>();
        labService = std::make_shared<LaboratoryService>(labRepo);
    }
};

TEST_F(RegisterLaboratoryControllerFixture, CreatesAndSavesValidLaboratory) {
    RegisterLaboratoryController controller(labService);

    ASSERT_TRUE(controller.createLaboratory("LAB01", "Rua da Alegria 100", "221234567",
                                            "porto@uklabs.co.uk", "08:00", "18:00"));
    EXPECT_TRUE(controller.saveLaboratory());
    ASSERT_EQ(labRepo->getAll().size(), 1u);
}

TEST_F(RegisterLaboratoryControllerFixture, RejectsInvalidDataAndSavesNothing) {
    RegisterLaboratoryController controller(labService);

    EXPECT_FALSE(controller.createLaboratory("BAD", "Rua da Alegria 100", "221234567",
                                             "porto@uklabs.co.uk", "08:00", "18:00"));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveLaboratory());
    EXPECT_TRUE(labRepo->getAll().empty());
}

TEST_F(RegisterLaboratoryControllerFixture, ReportsDuplicateCodePhoneOrEmailOnSave) {
    RegisterLaboratoryController first(labService);
    ASSERT_TRUE(first.createLaboratory("LAB01", "Rua da Alegria 100", "221234567",
                                       "porto@uklabs.co.uk", "08:00", "18:00"));
    ASSERT_TRUE(first.saveLaboratory());

    RegisterLaboratoryController dupCode(labService);
    ASSERT_TRUE(dupCode.createLaboratory("lab01", "Av. Republica 50", "229876543",
                                         "gaia@uklabs.co.uk", "08:00", "18:00"));
    EXPECT_FALSE(dupCode.saveLaboratory());
    EXPECT_NE(dupCode.getLastError().find("Code"), std::string::npos);

    RegisterLaboratoryController dupPhone(labService);
    ASSERT_TRUE(dupPhone.createLaboratory("LAB02", "Av. Republica 50", "221234567",
                                          "gaia@uklabs.co.uk", "08:00", "18:00"));
    EXPECT_FALSE(dupPhone.saveLaboratory());
    EXPECT_NE(dupPhone.getLastError().find("Phone"), std::string::npos);

    RegisterLaboratoryController dupEmail(labService);
    ASSERT_TRUE(dupEmail.createLaboratory("LAB03", "Av. Republica 50", "229876543",
                                          "PORTO@uklabs.co.uk", "08:00", "18:00"));
    EXPECT_FALSE(dupEmail.saveLaboratory());
    EXPECT_NE(dupEmail.getLastError().find("E-mail"), std::string::npos);
    EXPECT_EQ(labRepo->getAll().size(), 1u);
}

TEST_F(RegisterLaboratoryControllerFixture, SaveWithoutCreateFails) {
    RegisterLaboratoryController controller(labService);
    EXPECT_FALSE(controller.saveLaboratory());
}