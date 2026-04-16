#pragma once

class Calculator {
public:
    double add(double a, double b);
    double subtract(double a, double b);
    double multiply(double a, double b);
    // 除法：除以 0 时抛出 std::invalid_argument
    double divide(double a, double b);
};
