#include <gtest.h>
#include "TArithmetic.h"
#include <string>

TEST(TFormulaTest, Constructor_SetsFormula) {
    TFormula f("1+2");
    EXPECT_STREQ(f.GetFormula(), "1+2");
}

TEST(TFormulaTest, SetFormula_UpdatesFormula) {
    TFormula f;
    f.SetFormula("3*4");
    EXPECT_STREQ(f.GetFormula(), "3*4");
}

TEST(TFormulaTest, FormulaChecker_ValidExpression_ReturnsZero) {
    TFormula f("(1+2)*(3-4)");
    EXPECT_EQ(f.FormulaChecker(), 0);
    EXPECT_EQ(f.GetErrorCount(), 0);
}

TEST(TFormulaTest, FormulaChecker_MissingClosingBracket_ReturnsError) {
    TFormula f("(1+2");
    EXPECT_GT(f.FormulaChecker(), 0);
    EXPECT_GT(f.GetErrorCount(), 0);
}

TEST(TFormulaTest, FormulaChecker_MissingOpeningBracket_ReturnsError) {
    TFormula f("1+2)");
    EXPECT_GT(f.FormulaChecker(), 0);
    EXPECT_GT(f.GetErrorCount(), 0);
}

TEST(TFormulaTest, FormulaChecker_NestedBrackets_ReturnsZero) {
    TFormula f("((1+2)*(3-4))/5");
    EXPECT_EQ(f.FormulaChecker(), 0);
    EXPECT_EQ(f.GetErrorCount(), 0);
}

TEST(TFormulaTest, FormulaConverter_SimpleExpression_ConvertsCorrectly) {
    TFormula f("1+2");
    f.FormulaChecker();
    EXPECT_EQ(f.FormulaConverter(), 0);
    std::string postfix = f.GetPostfixForm();

    EXPECT_TRUE(postfix.find('1') != std::string::npos);
    EXPECT_TRUE(postfix.find('2') != std::string::npos);
    EXPECT_TRUE(postfix.find('+') != std::string::npos);
}

TEST(TFormulaTest, FormulaConverter_ExpressionWithPriority) {
    TFormula f("1+2*3");
    f.FormulaChecker();
    EXPECT_EQ(f.FormulaConverter(), 0);

    EXPECT_TRUE(strlen(f.GetPostfixForm()) > 0);
}

TEST(TFormulaTest, FormulaConverter_WithBrackets) {
    TFormula f("(1+2)*3");
    f.FormulaChecker();
    EXPECT_EQ(f.FormulaConverter(), 0);
    EXPECT_TRUE(strlen(f.GetPostfixForm()) > 0);
}

TEST(TFormulaTest, FormulaCalculator_SimpleAddition_ReturnsCorrectResult) {
    TFormula f("1+2");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 3.0);
}

TEST(TFormulaTest, FormulaCalculator_SimpleMultiplication) {
    TFormula f("2*3");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 6.0);
}

TEST(TFormulaTest, FormulaCalculator_SimpleSubtraction) {
    TFormula f("5-3");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 2.0);
}

TEST(TFormulaTest, FormulaCalculator_Division) {
    TFormula f("6/2");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 3.0);
}

TEST(TFormulaTest, FormulaCalculator_DivisionByZero_ThrowsException) {
    TFormula f("1/0");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_THROW(f.FormulaCalculator(), std::runtime_error);
}

TEST(TFormulaTest, FormulaCalculator_ComplexExpression) {
    TFormula f("(1+2)*3-4/2");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 7.0);
}

TEST(TFormulaTest, FormulaCalculator_ExpressionWithDecimalNumbers) {
    TFormula f("1.5+2.5");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 4.0);
}

TEST(TFormulaTest, FormulaConverter_ReturnsErrorForInvalidBrackets) {
    TFormula f("((1+2)");
    f.FormulaChecker();
    EXPECT_EQ(f.FormulaConverter(), -1);
}

TEST(TFormulaTest, FormulaChecker_CorrectBracketPairs) {
    TFormula f("(1+(2*3))-4");
    EXPECT_EQ(f.FormulaChecker(), 0);
}

TEST(TFormulaTest, FormulaChecker_ComplexBracketMismatch) {
    TFormula f("((1+2)*3-4");
    EXPECT_GT(f.FormulaChecker(), 0);
}

TEST(TFormulaTest, StackBasicOperations) {
    TStack<int> stack(5);
    EXPECT_TRUE(stack.IsEmpty());

    stack.Put(10);
    EXPECT_FALSE(stack.IsEmpty());
    EXPECT_EQ(stack.GetDataCount(), 1);

    stack.Put(20);
    stack.Put(30);
    EXPECT_EQ(stack.GetDataCount(), 3);

    EXPECT_EQ(stack.Get(), 30);
    EXPECT_EQ(stack.GetDataCount(), 2);

    EXPECT_EQ(stack.Get(), 20);
    EXPECT_EQ(stack.Get(), 10);
    EXPECT_TRUE(stack.IsEmpty());
}

TEST(TFormulaTest, FormulaWithSpaces) {
    TFormula f("1 + 2");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 3.0);
}

TEST(TFormulaTest, UnaryMinus) {
    TFormula f("-5+3");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), -2.0);
}

TEST(TFormulaTest, MultipleOperationsSimple) {
    TFormula f("2+3*4");
    f.FormulaChecker();
    f.FormulaConverter();
    EXPECT_DOUBLE_EQ(f.FormulaCalculator(), 14.0);
}
