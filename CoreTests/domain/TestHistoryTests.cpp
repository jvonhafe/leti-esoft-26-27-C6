#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Test.h"
#include "../../Core/headers/domain/InMemoryTestRepository.h"
#include "../../Core/headers/domain/services/TestService.h"
#include "../../Core/headers/controllers/ViewTestHistoryController.h"

class US31TestHistoryFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryTestRepository> testRepo;
    std::shared_ptr<TestService> testService;

    ClinicalAnalysisLaboratory lab{"LAB01", "Rua da Alegria 100", "221234567", "porto@uklabs.co.uk", "08:00", "18:00"};
    Client clientA{"12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male"};
    Client clientB{"87654321", "111222333", "444555666", "1990-01-01", "911111111", "ana@email.com", "Ana Costa", "Female"};
    Parameter hb{"HB001", "Hemoglobin", "Blood hemoglobin", "g/dL", true, 13.0, 17.0};
    Parameter cv{"CV001", "Covid Result", "PCR result", "pos/neg", false};
    TestType bloodType{"1001", "BLD01", "Blood Test", {hb}};
    TestType covidType{"1002", "COV01", "Covid-19 Test", {cv}};

    void SetUp() override {
        testRepo = std::make_shared<InMemoryTestRepository>();
        testService = std::make_shared<TestService>(testRepo);
    }
};

TEST_F(US31TestHistoryFixture, ReportCannotBeAddedWithoutAllParameterResults) {
    ::Test t("000000000001", "NHS000000001", clientA, lab, bloodType, {hb}, "2026-12-10 09:00");
    EXPECT_THROW(t.setReport(Report("Normal", "2026-12-10 12:00")), std::invalid_argument);
}

TEST_F(US31TestHistoryFixture, EmptyDiagnosisReportThrowsException) {
    EXPECT_THROW(Report("", "2026-12-10 12:00"), std::invalid_argument);
    EXPECT_THROW(Report("   ", "2026-12-10 12:00"), std::invalid_argument);
}

TEST_F(US31TestHistoryFixture, ReturnsOnlyCompletedTestsOfAuthenticatedClientSortedDescending) {
    ::Test older("000000000001", "NHS000000001", clientA, lab, bloodType, {hb}, "2026-12-10 09:00");
    older.addResult(TestResult("HB001", "14.5", "2026-12-10", "13:00"));
    older.setReport(Report("Healthy", "2026-12-10 15:00", "Dr. Rui"));
    testRepo->save(older);

    ::Test newer("000000000002", "NHS000000002", clientA, lab, covidType, {cv}, "2026-12-18 11:00");
    newer.addResult(TestResult("CV001", "Negative", "2026-12-18", "14:00"));
    newer.setReport(Report("Negative result", "2026-12-18 16:00", "Dr. Rui"));
    testRepo->save(newer);

    // Incomplete test (no report) - must NOT appear
    ::Test incomplete("000000000003", "NHS000000003", clientA, lab, bloodType, {hb}, "2026-12-19 10:00");
    testRepo->save(incomplete);

    // Completed test of another client - must NOT appear
    ::Test otherClientTest("000000000004", "NHS000000004", clientB, lab, bloodType, {hb}, "2026-12-19 11:00");
    otherClientTest.addResult(TestResult("HB001", "15.0", "2026-12-19", "14:00"));
    otherClientTest.setReport(Report("Normal", "2026-12-19 16:00", "Dr. Rui"));
    testRepo->save(otherClientTest);

    ViewTestHistoryController controller(testService, UserSession{"Client", "12345678"});
    auto list = controller.getClientCompletedTests();

    ASSERT_EQ(list.size(), 2u);
    EXPECT_EQ(list[0].getInternalCode(), "000000000002"); // Most recent first (AC31-2)
    EXPECT_EQ(list[1].getInternalCode(), "000000000001");
    ASSERT_TRUE(list[0].hasReport());
    EXPECT_EQ(list[0].getReport()->getDiagnosis(), "Negative result"); // AC31-1
}

TEST_F(US31TestHistoryFixture, ReturnsEmptyListWhenClientHasNoCompletedTests) {
    ViewTestHistoryController controller(testService, UserSession{"Client", "12345678"});
    EXPECT_TRUE(controller.getClientCompletedTests().empty());
    EXPECT_TRUE(controller.getLastError().empty());
}

TEST_F(US31TestHistoryFixture, RejectsAccessForNonClientRole) {
    ViewTestHistoryController controller(testService, UserSession{"Administrator", "admin"});
    EXPECT_TRUE(controller.getClientCompletedTests().empty());
    EXPECT_FALSE(controller.getLastError().empty());
}
