#include <gtest/gtest.h>
#include "../src/calculator.h"

// ── 测试夹具：所有用例共享同一个 Calculator 实例 ──────────────────────────
class CalculatorTest : public ::testing::Test {
protected:
    Calculator calc;
};

// ── 加法 ──────────────────────────────────────────────────────────────────
TEST_F(CalculatorTest, AddPositiveNumbers) {
    EXPECT_DOUBLE_EQ(calc.add(2.0, 3.0), 5.0);
}

TEST_F(CalculatorTest, AddNegativeNumbers) {
    EXPECT_DOUBLE_EQ(calc.add(-1.0, -4.0), -5.0);
}

TEST_F(CalculatorTest, AddZero) {
    EXPECT_DOUBLE_EQ(calc.add(0.0, 42.0), 42.0);
}

// ── 减法 ──────────────────────────────────────────────────────────────────
TEST_F(CalculatorTest, SubtractPositiveNumbers) {
    EXPECT_DOUBLE_EQ(calc.subtract(10.0, 4.0), 6.0);
}

TEST_F(CalculatorTest, SubtractResultNegative) {
    EXPECT_DOUBLE_EQ(calc.subtract(3.0, 7.0), -4.0);
}

// ── 乘法 ──────────────────────────────────────────────────────────────────
TEST_F(CalculatorTest, MultiplyPositiveNumbers) {
    EXPECT_DOUBLE_EQ(calc.multiply(3.0, 4.0), 12.0);
}

TEST_F(CalculatorTest, MultiplyByZero) {
    EXPECT_DOUBLE_EQ(calc.multiply(999.0, 0.0), 0.0);
}

TEST_F(CalculatorTest, MultiplyNegativeNumbers) {
    EXPECT_DOUBLE_EQ(calc.multiply(-2.0, -3.0), 6.0);
}

// ── 除法 ──────────────────────────────────────────────────────────────────
TEST_F(CalculatorTest, DividePositiveNumbers) {
    EXPECT_DOUBLE_EQ(calc.divide(10.0, 2.0), 5.0);
}

TEST_F(CalculatorTest, DivideResultFraction) {
    EXPECT_DOUBLE_EQ(calc.divide(1.0, 4.0), 0.25);
}

// 除以 0 应该抛出异常（死亡测试的替代方案）
TEST_F(CalculatorTest, DivideByZeroThrows) {
    EXPECT_THROW(calc.divide(5.0, 0.0), std::invalid_argument);
}
