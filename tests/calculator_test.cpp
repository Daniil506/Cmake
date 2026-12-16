// Copyright 2026 Daniil506

#include "lib_calculator/expression.h"

#include <gtest/gtest.h>

#include <cmath>
#include <stdexcept>
#include <string>

TEST(CalculatorArithmeticTest, UsesOperatorPrecedence) {
    Expression expression("2 + 3 * 4");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 14.0);
}

TEST(CalculatorArithmeticTest, UsesParentheses) {
    Expression expression("(2 + 3) * 4");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 20.0);
}

TEST(CalculatorArithmeticTest, CalculatesDivision) {
    Expression expression("18 / 3 / 2");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 3.0);
}

TEST(CalculatorArithmeticTest, CalculatesPowerFromRightToLeft) {
    Expression expression("2 ^ 3 ^ 2");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 512.0);
}

TEST(CalculatorArithmeticTest, HandlesUnaryMinus) {
    Expression expression("-3 + 2");
    EXPECT_DOUBLE_EQ(expression.evaluate(), -1.0);
}

TEST(CalculatorArithmeticTest, UnaryMinusHasLowerPriorityThanPower) {
    Expression expression("-2 ^ 2");
    EXPECT_DOUBLE_EQ(expression.evaluate(), -4.0);
}

TEST(CalculatorArithmeticTest, HandlesNegativePowerArgument) {
    Expression expression("2 ^ -2");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 0.25);
}

TEST(CalculatorArithmeticTest, HandlesSeveralUnaryOperators) {
    Expression expression("--3");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 3.0);
}

TEST(CalculatorArithmeticTest, BuildsReversePolishNotation) {
    Expression expression("2 + 3 * 4");
    EXPECT_EQ(expression.rpn_string(), "2 3 4 * +");
}

TEST(CalculatorFunctionsTest, CalculatesSineUsingSeries) {
    Expression expression("sin(1.5707963267948966)");
    EXPECT_NEAR(expression.evaluate(), 1.0, 1e-12);
}

TEST(CalculatorFunctionsTest, CalculatesCosineUsingSeries) {
    Expression expression("cos(0)");
    EXPECT_NEAR(expression.evaluate(), 1.0, 1e-12);
}

TEST(CalculatorFunctionsTest, CalculatesTangent) {
    Expression expression("tg(0.7853981633974483)");
    EXPECT_NEAR(expression.evaluate(), 1.0, 1e-12);
}

TEST(CalculatorFunctionsTest, CalculatesCotangent) {
    Expression expression("ctg(0.7853981633974483)");
    EXPECT_NEAR(expression.evaluate(), 1.0, 1e-12);
}

TEST(CalculatorFunctionsTest, CalculatesAbsoluteValue) {
    Expression expression("abs(-17.25)");
    EXPECT_DOUBLE_EQ(expression.evaluate(), 17.25);
}

TEST(CalculatorFunctionsTest, SupportsNestedFunctions) {
    Expression expression("cos(abs(-0))");
    EXPECT_NEAR(expression.evaluate(), 1.0, 1e-12);
}

TEST(CalculatorFunctionsTest, RejectsTangentAtUndefinedPoint) {
    Expression expression("tg(1.5707963267948966)");
    EXPECT_THROW(expression.evaluate(), std::domain_error);
}

TEST(CalculatorFunctionsTest, RejectsCotangentAtUndefinedPoint) {
    Expression expression("ctg(0)");
    EXPECT_THROW(expression.evaluate(), std::domain_error);
}

TEST(CalculatorVariablesTest, EvaluatesExpressionWithVariables) {
    Expression expression("a * 2 + b");
    expression.set_variable("a", 3.0);
    expression.set_variable("b", 4.0);
    EXPECT_DOUBLE_EQ(expression.evaluate(), 10.0);
}

TEST(CalculatorVariablesTest, SupportsVariablesFromTeacherExample) {
    Expression expression(
        "x_1 * sin(y + 7) + y * (-abs(x_2 - 17) + 23)");
    expression.set_variable("x_1", 2.0);
    expression.set_variable("x_2", 20.0);
    expression.set_variable("y", 1.0);
    EXPECT_NEAR(expression.evaluate(), 20.0 + 2.0 * std::sin(8.0), 1e-12);
}

TEST(CalculatorVariablesTest, RejectsUnassignedVariable) {
    Expression expression("x + 1");
    EXPECT_THROW(expression.evaluate(), std::runtime_error);
}

TEST(CalculatorVariablesTest, RejectsVariableNotUsedInExpression) {
    Expression expression("x + 1");
    EXPECT_THROW(expression.set_variable("y", 2.0), std::out_of_range);
}

TEST(CalculatorVariablesTest, RejectsNonFiniteVariableValue) {
    Expression expression("x + 1");
    EXPECT_THROW(expression.set_variable("x", INFINITY),
                 std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsSeveralDotsInNumber) {
    EXPECT_THROW(Expression("3.14.3"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsUppercaseFunctionName) {
    EXPECT_THROW(Expression("Sin(1)"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsUnknownFunction) {
    EXPECT_THROW(Expression("sqrt(4)"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsMultiCharacterVariable) {
    EXPECT_THROW(Expression("x4 + 1"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsInvalidCharacter) {
    EXPECT_THROW(Expression("2 & 3"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsTwoBinaryOperators) {
    EXPECT_THROW(Expression("2 * + 3"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsExpressionEndingWithOperator) {
    EXPECT_THROW(Expression("2 +"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsEmptyBrackets) {
    EXPECT_THROW(Expression("()"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsUnclosedBracket) {
    EXPECT_THROW(Expression("(2 + 3"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsExtraClosingBracket) {
    EXPECT_THROW(Expression("2 + 3)"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsMissingOperatorBetweenOperands) {
    EXPECT_THROW(Expression("2 3"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsImplicitMultiplication) {
    EXPECT_THROW(Expression("2(3 + 4)"), std::invalid_argument);
}

TEST(CalculatorParserTest, RequiresOpeningBracketAfterFunction) {
    EXPECT_THROW(Expression("sin 1"), std::invalid_argument);
}

TEST(CalculatorParserTest, RejectsEmptyExpression) {
    EXPECT_THROW(Expression("   "), std::invalid_argument);
}

TEST(CalculatorEvaluationTest, RejectsDivisionByZero) {
    Expression expression("5 / (2 - 2)");
    EXPECT_THROW(expression.evaluate(), std::domain_error);
}

TEST(CalculatorEvaluationTest, RejectsInvalidPowerResult) {
    Expression expression("(-2) ^ 0.5");
    EXPECT_THROW(expression.evaluate(), std::domain_error);
}

TEST(CalculatorEvaluationTest, ReplacesExpressionAndVariables) {
    Expression expression("x + 1");
    expression.set_variable("x", 5.0);
    expression.set_expression("y * 2");
    EXPECT_FALSE(expression.is_variable_set("y"));
    expression.set_variable("y", 4.0);
    EXPECT_DOUBLE_EQ(expression.evaluate(), 8.0);
}
