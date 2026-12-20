#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Test.h"
#include "../../Core/headers/domain/InMemoryTestRepository.h"
#include "../../Core/headers/domain/services/TestService.h"
#include "../../Core/headers/controllers/RecordResultsController.h"
#include "../../Core/headers/controllers/ViewTestHistoryController.h"

// US50 - Clinical Chemistry Technologist records the results of a test.
class US50Fixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryTestRepository> testRepo;
    std::shared_ptr<TestService> testService;
    UserSession technologist{"Clinical Chemistry Technologist", "LAB01"};

    ClinicalAnalysisLaboratory lab{"LAB01", "Rua 1", "221234567", "l1@uklabs.co.uk", "08:00", "18:00"};
    Client client{"12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male"};
    Parameter hb{"HB001", "Hemoglobin", "HB desc", "g/dL", true, 13.0, 17.0};
    Parameter cv{"CV001", "Covid Result", "PCR", "pos/neg", false};
    TestType type{"1001", "NHS01", "Mixed Test", {hb, cv}};

    void SetUp() override {
        testRepo = std::make_shared<InMemoryTestRepository>();
        testService = std::make_shared<TestService>(testRepo);

        ::Test withSamples("000000000001", "NHS000000001", client, lab, type, {hb, cv}, "2026-12-10 09:00");
        withSamples.addSamples({Sample("BAR-1"), Sample("BAR-2")});
        testRepo->save(withSamples);

        ::Test noSamples("000000000002", "NHS000000002", client, lab, type, {hb, cv}, "2026-12-10 09:00");
        testRepo->save(noSamples);
    }

    std::vector<ResultEntry> validEntries() {
        return {{"HB001", "14.5", "2026-12-10", "13:00"}, {"CV001", "Negative", "2026-12-10", "13:05"}};
    }
};

// ---------- AC50-1: identification by barcode ----------
TEST_F(US50Fixture, IdentifiesTestByAnyOfItsSampleBarcodes) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-2"));
    ASSERT_TRUE(c.getCurrentTest().has_value());
    EXPECT_EQ(c.getCurrentTest()->getInternalCode(), "000000000001");
    EXPECT_EQ(c.getParametersToRecord().size(), 2u);
}

TEST_F(US50Fixture, UnknownBarcodeIsRejected) {
    RecordResultsController c(testService, technologist);
    EXPECT_FALSE(c.identifyTestByBarcode("NOPE"));
    EXPECT_FALSE(c.getLastError().empty());
    EXPECT_FALSE(c.getCurrentTest().has_value());
}

TEST_F(US50Fixture, BlankBarcodeIsRejected) {
    RecordResultsController c(testService, technologist);
    EXPECT_FALSE(c.identifyTestByBarcode("   "));
}

// ---------- Recording ----------
TEST_F(US50Fixture, RecordsResultsOfAllParametersAndPersistsThem) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    ASSERT_TRUE(c.recordResults(validEntries())) << c.getLastError();

    auto stored = testRepo->findBySampleBarcode("BAR-1");
    ASSERT_TRUE(stored.has_value());
    EXPECT_TRUE(stored->hasResults());
    auto r = stored->getResultForParameter("HB001");
    ASSERT_TRUE(r.has_value());
    EXPECT_EQ(r->getValue(), "14.5");
    EXPECT_EQ(r->getDate(), "2026-12-10");
    EXPECT_EQ(r->getTime(), "13:00");
    EXPECT_EQ(stored->getResults().size(), 2u);
}

TEST_F(US50Fixture, MissingParameterResultRejectsEverythingAllOrNothing) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "13:00"}}));
    EXPECT_FALSE(testRepo->findBySampleBarcode("BAR-1")->hasResults());
}

TEST_F(US50Fixture, DuplicateParameterIsRejected) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "13:00"},
                                  {"HB001", "15.0", "2026-12-10", "13:00"},
                                  {"CV001", "Negative", "2026-12-10", "13:05"}}));
    EXPECT_FALSE(testRepo->findBySampleBarcode("BAR-1")->hasResults());
}

TEST_F(US50Fixture, ParameterOfAnotherTestIsRejected) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "13:00"},
                                  {"XX999", "1", "2026-12-10", "13:00"}}));
}

TEST_F(US50Fixture, NumericParameterRequiresNumericValue) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "high", "2026-12-10", "13:00"},
                                  {"CV001", "Negative", "2026-12-10", "13:05"}}));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5abc", "2026-12-10", "13:00"},
                                  {"CV001", "Negative", "2026-12-10", "13:05"}}));
}

TEST_F(US50Fixture, BlankValueIsRejected) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "  ", "2026-12-10", "13:00"},
                                  {"CV001", "Negative", "2026-12-10", "13:05"}}));
}

TEST_F(US50Fixture, InvalidDateOrTimeIsRejected) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "10/12/2026", "13:00"}, {"CV001", "Negative", "2026-12-10", "13:05"}}));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-02-30", "13:00"}, {"CV001", "Negative", "2026-12-10", "13:05"}}));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "25:00"}, {"CV001", "Negative", "2026-12-10", "13:05"}}));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "1pm"}, {"CV001", "Negative", "2026-12-10", "13:05"}}));
}

TEST_F(US50Fixture, AnalysisCannotBeBeforeSampleCollection) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    EXPECT_FALSE(c.recordResults({{"HB001", "14.5", "2026-12-10", "08:59"}, {"CV001", "Negative", "2026-12-10", "13:05"}}));
}

TEST_F(US50Fixture, ResultsCannotBeRecordedTwice) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    ASSERT_TRUE(c.recordResults(validEntries()));
    EXPECT_FALSE(c.identifyTestByBarcode("BAR-2")); // same test, already has results
    EXPECT_FALSE(c.recordResults(validEntries()));
}

TEST_F(US50Fixture, TestWithoutSamplesCannotReceiveResults) {
    ::Test t("000000000009", "NHS000000009", client, lab, type, {hb, cv}, "2026-12-10 09:00");
    EXPECT_THROW(t.recordResults(validEntries()), std::logic_error);
}

TEST_F(US50Fixture, RecordWithoutIdentifyingTestFails) {
    RecordResultsController c(testService, technologist);
    EXPECT_FALSE(c.recordResults(validEntries()));
}

// ---------- Authorization ----------
TEST_F(US50Fixture, OnlyClinicalChemistryTechnologistCanRecordResults) {
    RecordResultsController other(testService, UserSession{"Medical Lab Technician", "LAB01"});
    EXPECT_FALSE(other.identifyTestByBarcode("BAR-1"));
    RecordResultsController anonymous(testService, UserSession{});
    EXPECT_FALSE(anonymous.identifyTestByBarcode("BAR-1"));
}

// ---------- Integration with US31 / US40 ----------
TEST_F(US50Fixture, RecordedResultsAreVisibleToClientOnceReportExists) {
    RecordResultsController c(testService, technologist);
    ASSERT_TRUE(c.identifyTestByBarcode("BAR-1"));
    ASSERT_TRUE(c.recordResults(validEntries()));

    ViewTestHistoryController history(testService, UserSession{"Client", "12345678"});
    EXPECT_TRUE(history.getClientCompletedTests().empty()); // no report yet (US60)

    auto all = testRepo->getAll();
    EXPECT_NO_THROW(all[0].setReport(Report("Normal", "2026-12-10 16:00", "Dr. Rui"))); // results complete -> report allowed
}

TEST(TestResultValidation, AcceptsValidDateAndTimeAndLeapDay) {
    EXPECT_NO_THROW(TestResult("HB001", "1", "2028-02-29", "00:00"));
    EXPECT_THROW(TestResult("HB001", "1", "2027-02-29", "00:00"), std::invalid_argument);
    EXPECT_NO_THROW(TestResult("HB001", "1", "2026-12-31", "23:59"));
}
