#include <gtest/gtest.h>
#include <stdexcept>
#include "../../Core/headers/domain/Parameter.h"
#include "../../Core/headers/domain/ParameterRepository.h"

// Testes para o AC11-1 (Código exatamente com 5 caracteres alfanuméricos)
TEST(ParameterTest, CodeHasExactly5AlphanumericChars) {
    EXPECT_NO_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5));
}

TEST(ParameterTest, CodeThrowsWhenLengthIsInvalid) {
    EXPECT_THROW(Parameter("P001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5), std::invalid_argument);
    EXPECT_THROW(Parameter("P00001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, CodeThrowsWhenContainsSpecialChars) {
    EXPECT_THROW(Parameter("P0-01", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5), std::invalid_argument);
}

// Testes para o AC11-2 (Nome, Descrição e Métrica não podem ser vazios)
TEST(ParameterTest, ThrowsWhenNameIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "", "Red Blood Cells", "10^6/uL", 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, ThrowsWhenDescriptionIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "RBC", "", "10^6/uL", 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterTest, ThrowsWhenMetricIsEmpty) {
    EXPECT_THROW(Parameter("P0001", "RBC", "Red Blood Cells", "", 4.0, 5.5), std::invalid_argument);
}

TEST(ParameterRepositoryTest, CannotSaveWithDuplicateCode) {
    ParameterRepository repo;

    // 1. Criar e guardar o primeiro parâmetro (deve retornar true)
    Parameter firstParam("P0001", "RBC", "Red Blood Cells", "10^6/uL", 4.0, 5.5);
    EXPECT_TRUE(repo.save(firstParam));

    // 2. Criar um segundo parâmetro com o MESMO código ("P0001")
    Parameter duplicateParam("P0001", "WBC", "White Blood Cells", "10^9/L", 4.5, 11.0);

    // 3. O repositório deve detetar a duplicação e retornar false (AC11-3)
    EXPECT_FALSE(repo.save(duplicateParam));
}