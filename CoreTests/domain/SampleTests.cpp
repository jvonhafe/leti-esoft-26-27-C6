#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Sample.h"
#include "../../Core/headers/domain/Test.h"
#include "../../Core/headers/domain/InMemoryTestRepository.h"
#include "../../Core/headers/domain/services/TestService.h"
#include "../../Core/headers/infrastructure/barcode/SimulatedBarcodeAPI.h"
#include "../../Core/headers/controllers/RecordSamplesController.h"

class US40Fixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryTestRepository> testRepo;
    std::shared_ptr<TestService> testService;
    std::shared_ptr<SimulatedBarcodeAPI> barcodeAPI;
    std::shared_ptr<RecordSamplesController> controller;

    ClinicalAnalysisLaboratory lab1{"LAB01", "Rua 1", "221234567", "l1@uklabs.co.uk", "08:00", "18:00"};
    ClinicalAnalysisLaboratory lab2{"LAB02", "Rua 2", "229876543", "l2@uklabs.co.uk", "08:00", "18:00"};
    Client client{"12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male"};
    Parameter param{"HB001", "Hemoglobin", "HB desc", "g/dL", true, 12.0, 16.0};
    TestType testType{"1001", "NHS01", "Blood Test", {param}};

    void SetUp() override {
        testRepo = std::make_shared<InMemoryTestRepository>();
        testService = std::make_shared<TestService>(testRepo);
        barcodeAPI = std::make_shared<SimulatedBarcodeAPI>();
        controller = std::make_shared<RecordSamplesController>(testService, barcodeAPI);

        ::Test t1 = testService->create("NHS000000001", client, lab1, testType, {param});
        ::Test t2 = testService->create("NHS000000002", client, lab2, testType, {param});
        testRepo->save(t1);
        testRepo->save(t2);
    }
};

TEST_F(US40Fixture, ListsOnlyTestsAwaitingSamplesInTechnicianLab) {
    auto pendingLab1 = controller->getTestsAwaitingSamples("LAB01");
    ASSERT_EQ(pendingLab1.size(), 1u);
    EXPECT_EQ(pendingLab1[0].getLaboratory().getCode(), "LAB01");
}

TEST_F(US40Fixture, RejectsZeroOrNegativeSamples) {
    auto pending = controller->getTestsAwaitingSamples("LAB01");
    ASSERT_FALSE(pending.empty());
    EXPECT_FALSE(controller->recordSamples(pending[0].getInternalCode(), 0));
    EXPECT_FALSE(controller->recordSamples(pending[0].getInternalCode(), -2));
}

TEST_F(US40Fixture, RecordsMultipleSamplesAllAtOnceWithUniqueBarcodes) {
    auto pending = controller->getTestsAwaitingSamples("LAB01");
    ASSERT_EQ(pending.size(), 1u);

    ASSERT_TRUE(controller->recordSamples(pending[0].getInternalCode(), 2));
    EXPECT_TRUE(controller->getTestsAwaitingSamples("LAB01").empty());

    auto saved = testRepo->getAll()[0];
    ASSERT_EQ(saved.getSamples().size(), 2u);
    EXPECT_NE(saved.getSamples()[0].getBarcode(), saved.getSamples()[1].getBarcode());
}

TEST_F(US40Fixture, CannotAddMoreSamplesLater) {
    auto pending = controller->getTestsAwaitingSamples("LAB01");
    ASSERT_TRUE(controller->recordSamples(pending[0].getInternalCode(), 1));
    EXPECT_FALSE(controller->recordSamples(pending[0].getInternalCode(), 1));
}

TEST_F(US40Fixture, AnySampleBarcodeFindsAssociatedTestForUS50) {
    auto pending = controller->getTestsAwaitingSamples("LAB01");
    ASSERT_TRUE(controller->recordSamples(pending[0].getInternalCode(), 2));

    auto saved = testRepo->getAll()[0];
    std::string secondBarcode = saved.getSamples()[1].getBarcode();
    auto found = testService->findBySampleBarcode(secondBarcode);
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->getInternalCode(), saved.getInternalCode());
}