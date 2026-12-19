#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Test.h"
#include "../../Core/headers/domain/InMemoryTestRepository.h"
#include "../../Core/headers/domain/InMemoryLaboratoryRepository.h"
#include "../../Core/headers/domain/InMemoryClientRepository.h"
#include "../../Core/headers/domain/InMemoryTestTypeRepository.h"
#include "../../Core/headers/domain/services/TestService.h"
#include "../../Core/headers/domain/services/LaboratoryService.h"
#include "../../Core/headers/domain/services/ClientService.h"
#include "../../Core/headers/domain/services/TestTypeService.h"
#include "../../Core/headers/controllers/RegisterTestController.h"

class TestUS21Fixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryTestRepository> testRepo;
    std::shared_ptr<InMemoryLaboratoryRepository> labRepo;
    std::shared_ptr<InMemoryClientRepository> clientRepo;
    std::shared_ptr<InMemoryTestTypeRepository> ttRepo;

    std::shared_ptr<TestService> testService;
    std::shared_ptr<LaboratoryService> labService;
    std::shared_ptr<ClientService> clientService;
    std::shared_ptr<TestTypeService> ttService;

    ClinicalAnalysisLaboratory sampleLab{"LAB01", "Rua da Alegria 100", "221234567", "porto@uklabs.co.uk", "08:00", "18:00"};
    Client sampleClient{"12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email.com", "Joao Silva", "Male"};
    Parameter sampleParam{"HB001", "Hemoglobin", "Blood hemoglobin level", "g/dL", true, 13.0, 17.0};
    TestType sampleTestType{"1001", "BLD01", "Blood Analysis", {sampleParam}};

    void SetUp() override {
        testRepo = std::make_shared<InMemoryTestRepository>();
        labRepo = std::make_shared<InMemoryLaboratoryRepository>();
        clientRepo = std::make_shared<InMemoryClientRepository>();
        ttRepo = std::make_shared<InMemoryTestTypeRepository>();

        testService = std::make_shared<TestService>(testRepo);
        labService = std::make_shared<LaboratoryService>(labRepo);
        clientService = std::make_shared<ClientService>(clientRepo);
        ttService = std::make_shared<TestTypeService>(ttRepo);

        labRepo->save(sampleLab);
        clientRepo->save(sampleClient);
        ttRepo->save(sampleTestType);
    }
};

// 1. Testar criação e gravação com sucesso (AC21-1 e AC21-2)
TEST_F(TestUS21Fixture, CreateAndSaveValidTestSucceeds) {
    RegisterTestController controller(testService, labService, clientService, ttService);

    bool created = controller.createTest("NHS123456789", sampleClient, sampleLab, sampleTestType, {sampleParam});
    ASSERT_TRUE(created);
    EXPECT_TRUE(controller.saveTest());

    auto allTests = testRepo->getAll();
    ASSERT_EQ(allTests.size(), 1);
    EXPECT_EQ(allTests[0].getInternalCode(), "000000000001");
    EXPECT_EQ(allTests[0].getNhsCode(), "NHS123456789");
    EXPECT_EQ(allTests[0].getLaboratory().getCode(), "LAB01");
    EXPECT_EQ(allTests[0].getClient().getTin(), "234567890");
    EXPECT_EQ(allTests[0].getParameters().size(), 1);
}

// 2. Testar rejeição de código NHS com tamanho inválido (< 12 ou > 12)
TEST_F(TestUS21Fixture, InvalidNhsCodeLengthThrowsException) {
    EXPECT_THROW(
        ::Test("000000000001", "SHORT123", sampleClient, sampleLab, sampleTestType, {sampleParam}, "2026-11-29 17:00"),
        std::invalid_argument
    );
}

// 3. Testar rejeição de código NHS não alfanumérico
TEST_F(TestUS21Fixture, NonAlphanumericNhsCodeThrowsException) {
    EXPECT_THROW(
        ::Test("000000000001", "NHS-12345678", sampleClient, sampleLab, sampleTestType, {sampleParam}, "2026-11-29 17:00"),
        std::invalid_argument
    );
}

// 4. Testar rejeição quando não há parâmetros selecionados
TEST_F(TestUS21Fixture, EmptyParametersThrowsException) {
    EXPECT_THROW(
        ::Test("000000000001", "NHS123456789", sampleClient, sampleLab, sampleTestType, {}, "2026-11-29 17:00"),
        std::invalid_argument
    );
}

// 5. Testar rejeição de código NHS duplicado no repositório
TEST_F(TestUS21Fixture, DuplicateNhsCodeFails) {
    RegisterTestController controller(testService, labService, clientService, ttService);

    ASSERT_TRUE(controller.createTest("NHS123456789", sampleClient, sampleLab, sampleTestType, {sampleParam}));
    ASSERT_TRUE(controller.saveTest());

    bool secondCreated = controller.createTest("NHS123456789", sampleClient, sampleLab, sampleTestType, {sampleParam});
    EXPECT_FALSE(secondCreated);
}

// 6. Testar rejeição de código NHS com mais de 12 caracteres
TEST_F(TestUS21Fixture, NhsCodeTooLongThrowsException) {
    EXPECT_THROW(
        ::Test("000000000001", "NHS123456789012", sampleClient, sampleLab, sampleTestType, {sampleParam}, "2026-11-29 17:00"),
        std::invalid_argument
    );
}

// 7. Testar chamar saveTest() sem ter chamado createTest() primeiro
TEST_F(TestUS21Fixture, SaveTestWithoutCreatingFirstReturnsFalse) {
    RegisterTestController controller(testService, labService, clientService, ttService);

    EXPECT_FALSE(controller.saveTest());
    EXPECT_TRUE(testRepo->getAll().empty());
}

// 8. Testar associação ao laboratório exato escolhido (AC21-1 e AC21-2)
TEST_F(TestUS21Fixture, AssociatesSelectedLaboratoryWhenMultipleExist) {
    ClinicalAnalysisLaboratory secondLab{"LAB02", "Av. da Republica 50", "229876543", "gaia@uklabs.co.uk", "08:30", "19:00"};
    labRepo->save(secondLab);

    RegisterTestController controller(testService, labService, clientService, ttService);
    auto labs = controller.getLaboratories();
    ASSERT_EQ(labs.size(), 2);

    ASSERT_TRUE(controller.createTest("NHS987654321", sampleClient, labs[1], sampleTestType, {sampleParam}));
    ASSERT_TRUE(controller.saveTest());

    auto allTests = testRepo->getAll();
    ASSERT_EQ(allTests.size(), 1);
    EXPECT_EQ(allTests[0].getLaboratory().getCode(), "LAB02");
    EXPECT_EQ(allTests[0].getLaboratory().getAddress(), "Av. da Republica 50");
}

// 9. O cliente é encontrado pelo Citizen Card Number
TEST_F(TestUS21Fixture, ClientIsFoundByCitizenCardNumber) {
    RegisterTestController controller(testService, labService, clientService, ttService);

    auto found = controller.getClientByCitizenCardNumber("12345678");
    ASSERT_TRUE(found.has_value());
    EXPECT_EQ(found->getName(), "Joao Silva");
    EXPECT_FALSE(controller.getClientByCitizenCardNumber("00000000").has_value());
}

// 10. AC21-2: só se pode escolher um laboratório registado
TEST_F(TestUS21Fixture, UnregisteredLaboratoryIsRejected) {
    RegisterTestController controller(testService, labService, clientService, ttService);
    ClinicalAnalysisLaboratory unknownLab{"LAB99", "Rua Nenhuma 1", "221111111", "unknown@uklabs.co.uk", "09:00", "17:00"};

    EXPECT_FALSE(controller.createTest("NHS123456789", sampleClient, unknownLab, sampleTestType, {sampleParam}));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_EQ(controller.getCurrentTest(), nullptr);
}

// 11. O teste só pode ser registado para um cliente registado
TEST_F(TestUS21Fixture, UnregisteredClientIsRejected) {
    RegisterTestController controller(testService, labService, clientService, ttService);
    Client unknown{"87654321", "123456789", "123456789", "1980-01-01", "923456789", "x@y.com", "Maria"};

    EXPECT_FALSE(controller.createTest("NHS123456789", unknown, sampleLab, sampleTestType, {sampleParam}));
    EXPECT_FALSE(controller.getLastError().empty());
}

// 12. Os parâmetros escolhidos têm de pertencer ao tipo de teste
TEST_F(TestUS21Fixture, ParameterOutsideTestTypeThrowsException) {
    Parameter other{"WB001", "White Blood Cells", "WBC count", "10^9/L", true, 4.0, 11.0};
    EXPECT_THROW(
        ::Test("000000000001", "NHS123456789", sampleClient, sampleLab, sampleTestType, {other}, "2026-11-29 17:00"),
        std::invalid_argument
    );
}

// 13. O serviço cria o teste (Creator) mas só o repositório o guarda em save()
TEST_F(TestUS21Fixture, ServiceCreatesTestWithoutStoringIt) {
    ::Test t = testService->create("NHS123456789", sampleClient, sampleLab, sampleTestType, {sampleParam});
    EXPECT_EQ(t.getInternalCode(), "000000000001");
    EXPECT_FALSE(t.getRegistrationDate().empty());
    EXPECT_TRUE(testRepo->getAll().empty());
    EXPECT_TRUE(testRepo->save(t));
    EXPECT_EQ(testRepo->generateNextCode(), "000000000002");
}