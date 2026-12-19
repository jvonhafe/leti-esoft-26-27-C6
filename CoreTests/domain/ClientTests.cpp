#include <gtest/gtest.h>
#include <memory>
#include "../../Core/headers/domain/Client.h"
#include "../../Core/headers/domain/InMemoryClientRepository.h"
#include "../../Core/headers/domain/services/ClientService.h"
#include "../../Core/headers/controllers/RegisterClientController.h"

// ---------- Domain validation (AC20-1 format, AC20-2, additional criteria) ----------

TEST(ClientTest, ValidClientWithAllFieldsIsCreated) {
    EXPECT_NO_THROW(Client("12345678", "987654321", "234567890", "1995-05-20",
                           "912345678", "joao@email.com", "Joao Silva", "Male"));
}

// AC20-2: the Sex field is optional.
TEST(ClientTest, SexIsOptional) {
    Client client("12345678", "987654321", "234567890", "1995-05-20",
                  "912345678", "joao@email.com", "Joao Silva");
    EXPECT_EQ(client.getSex(), "");
}

TEST(ClientTest, SexWhenProvidedMustBeMaleFemaleOrPreferNotToSay) {
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20",
                        "912345678", "joao@email.com", "Joao Silva", "Other"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20",
                        "912345678", "joao@email.com", "Joao Silva", "Robot"), std::invalid_argument);
    EXPECT_NO_THROW(Client("12345678", "987654321", "234567890", "1995-05-20",
                           "912345678", "joao@email.com", "Joao Silva", "Prefer not to say"));
}

// AC20-2: all the other fields are mandatory.
TEST(ClientTest, MandatoryFieldsCannotBeEmpty) {
    EXPECT_THROW(Client("", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "", "234567890", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", ""), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", "   "), std::invalid_argument);
}

TEST(ClientTest, IdentificationNumbersMustContainOnlyDigitsWithoutFixedLength) {
    EXPECT_NO_THROW(Client("123", "9876543", "234567890123", "1995-05-20", "912345678", "a@b.com", "Joao"));
    EXPECT_THROW(Client("1234567A", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "98765432X", "234567890", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "23456789X", "1995-05-20", "912345678", "a@b.com", "Joao"), std::invalid_argument);
}

TEST(ClientTest, PhoneNumberMustContainOnlyDigitsUpToFifteenDigits) {
    EXPECT_NO_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "91234", "a@b.com", "Joao"));
    EXPECT_NO_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "123456789012345", "a@b.com", "Joao"));
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "1234567890123456", "a@b.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "91234567A", "a@b.com", "Joao"), std::invalid_argument);
}

TEST(ClientTest, EmailMustBeWellFormed) {
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "joaoemail.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "@email.com", "Joao"), std::invalid_argument);
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "joao@email", "Joao"), std::invalid_argument);
}

TEST(ClientTest, NameCannotExceed35Characters) {
    EXPECT_NO_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", std::string(35, 'A')));
    EXPECT_THROW(Client("12345678", "987654321", "234567890", "1995-05-20", "912345678", "a@b.com", std::string(36, 'A')), std::invalid_argument);
}

TEST(ClientTest, BirthDateMustBeARealDateInAcceptedFormats) {
    EXPECT_NO_THROW(Client::validateBirthDate("1995-05-20"));
    EXPECT_NO_THROW(Client::validateBirthDate("20/05/1995"));
    EXPECT_NO_THROW(Client::validateBirthDate("2000-02-29"));      // leap year
    EXPECT_THROW(Client::validateBirthDate("1999-02-29"), std::invalid_argument);
    EXPECT_THROW(Client::validateBirthDate("1995-13-01"), std::invalid_argument);
    EXPECT_THROW(Client::validateBirthDate("yesterday"), std::invalid_argument);
    EXPECT_THROW(Client::validateBirthDate("2999-01-01"), std::invalid_argument);  // future
}

// ---------- Repository (AC20-1 uniqueness) ----------

class ClientRepositoryFixture : public ::testing::Test {
protected:
    std::shared_ptr<InMemoryClientRepository> repo = std::make_shared<InMemoryClientRepository>();
    ClientService service{repo};

    void SetUp() override {
        ASSERT_TRUE(repo->save(Client("12345678", "987654321", "234567890", "1995-05-20",
                                      "912345678", "joao@email.com", "Joao Silva", "Male")));
    }
};

TEST_F(ClientRepositoryFixture, CreatesClientWithoutStoringIt) {
    Client c = service.create("11111111", "111111111", "111111111", "1990-01-01",
                              "911111111", "ana@email.com", "Ana");
    EXPECT_EQ(c.getName(), "Ana");
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(ClientRepositoryFixture, SavesClientWithDistinctNumbers) {
    Client c("11111111", "111111111", "111111111", "1990-01-01",
             "911111111", "ana@email.com", "Ana");
    EXPECT_TRUE(repo->save(c));
    EXPECT_EQ(repo->getAll().size(), 2u);
}

TEST_F(ClientRepositoryFixture, RejectsDuplicateCitizenCardNumber) {
    Client c("12345678", "111111111", "111111111", "1990-01-01",
             "911111111", "ana@email.com", "Ana");
    EXPECT_FALSE(repo->save(c));
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST_F(ClientRepositoryFixture, RejectsDuplicateNhsNumber) {
    Client c("11111111", "987654321", "111111111", "1990-01-01",
             "911111111", "ana@email.com", "Ana");
    EXPECT_FALSE(repo->save(c));
}

TEST_F(ClientRepositoryFixture, RejectsDuplicateTin) {
    Client c("11111111", "111111111", "234567890", "1990-01-01",
             "911111111", "ana@email.com", "Ana");
    EXPECT_FALSE(repo->save(c));
}

TEST_F(ClientRepositoryFixture, FindsClientsByEachNumber) {
    EXPECT_TRUE(repo->findByCitizenCardNumber("12345678").has_value());
    EXPECT_TRUE(repo->findByNhsNumber("987654321").has_value());
    EXPECT_TRUE(repo->findByTin("234567890").has_value());
    EXPECT_FALSE(repo->findByTin("000000000").has_value());
}

// ---------- Controller (US20 flow with ClientService) ----------

TEST(RegisterClientControllerTest, CreatesAndSavesClientWithoutSex) {
    auto repo = std::make_shared<InMemoryClientRepository>();
    auto service = std::make_shared<ClientService>(repo);
    RegisterClientController controller(service);

    ASSERT_TRUE(controller.createClient("12345678", "987654321", "234567890", "1995-05-20",
                                        "912345678", "joao@email.com", "Joao Silva"));
    EXPECT_TRUE(controller.saveClient());
    ASSERT_EQ(repo->getAll().size(), 1u);
    EXPECT_EQ(repo->getAll()[0].getSex(), "");
}

TEST(RegisterClientControllerTest, CreatesAndSavesClientWithSex) {
    auto repo = std::make_shared<InMemoryClientRepository>();
    auto service = std::make_shared<ClientService>(repo);
    RegisterClientController controller(service);

    ASSERT_TRUE(controller.createClient("12345678", "987654321", "234567890", "1995-05-20",
                                        "912345678", "joao@email.com", "Joao Silva", "Male"));
    EXPECT_TRUE(controller.saveClient());
    EXPECT_EQ(repo->getAll()[0].getSex(), "Male");
}

TEST(RegisterClientControllerTest, InvalidDataIsReportedAndNothingIsSaved) {
    auto repo = std::make_shared<InMemoryClientRepository>();
    auto service = std::make_shared<ClientService>(repo);
    RegisterClientController controller(service);

    EXPECT_FALSE(controller.createClient("123A", "987654321", "234567890", "1995-05-20",
                                         "912345678", "joao@email.com", "Joao Silva"));
    EXPECT_FALSE(controller.getLastError().empty());
    EXPECT_FALSE(controller.saveClient());
    EXPECT_TRUE(repo->getAll().empty());
}

TEST(RegisterClientControllerTest, DuplicateNumbersAreReportedOnSave) {
    auto repo = std::make_shared<InMemoryClientRepository>();
    auto service = std::make_shared<ClientService>(repo);
    RegisterClientController first(service);
    ASSERT_TRUE(first.createClient("12345678", "987654321", "234567890", "1995-05-20",
                                   "912345678", "joao@email.com", "Joao Silva"));
    ASSERT_TRUE(first.saveClient());

    RegisterClientController second(service);
    ASSERT_TRUE(second.createClient("11111111", "987654321", "111111111", "1990-01-01",
                                    "911111111", "ana@email.com", "Ana"));
    EXPECT_FALSE(second.saveClient());
    EXPECT_NE(second.getLastError().find("NHS"), std::string::npos);
    EXPECT_EQ(repo->getAll().size(), 1u);
}

TEST(RegisterClientControllerTest, SaveWithoutCreateFails) {
    auto repo = std::make_shared<InMemoryClientRepository>();
    auto service = std::make_shared<ClientService>(repo);
    RegisterClientController controller(service);
    EXPECT_FALSE(controller.saveClient());
}