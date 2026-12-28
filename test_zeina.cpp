
#include <iostream>
#include <cmath>
#include <complex>
#include <string>
#include "matrix.h"


bool nearlyEqual(float actual, float expected) {
    return std::abs(actual - expected) < 0.0001f;
}

int main() {
    Matrix<int> numbers(2, 3);

    numbers(0, 0) = 7;
    numbers(0, 1) = 8;
    numbers(1, 0) = 42;
    numbers(1, 1) = 43;
    numbers(1, 2) = 42;


    Matrix<int> multiplyLeft(2, 3);
    multiplyLeft(0, 0) = 1;
    multiplyLeft(0, 1) = 2;
    multiplyLeft(0, 2) = 3;
    multiplyLeft(1, 0) = 4;
    multiplyLeft(1, 1) = 5;
    multiplyLeft(1, 2) = 6;

    Matrix<int> multiplyRight(3, 2);
    multiplyRight(0, 0) = 7;
    multiplyRight(0, 1) = 8;
    multiplyRight(1, 0) = 9;
    multiplyRight(1, 1) = 10;
    multiplyRight(2, 0) = 11;
    multiplyRight(2, 1) = 12;

    const Matrix<int> product = multiplyLeft.multiply(multiplyRight);
    if (product.getRows() != 2 || product.getColumns() != 2
        || product(0, 0) != 58 || product(0, 1) != 64
        || product(1, 0) != 139 || product(1, 1) != 154) {
        std::cerr << "Matrix multiplication test failed\n";
        return 1;
    }
    std::cout << "Matrix multiplication test passed\n";

    Matrix<int> powerBase(2, 2);
    powerBase(0, 0) = 1;
    powerBase(0, 1) = 2;
    powerBase(1, 0) = 3;
    powerBase(1, 1) = 4;

    const Matrix<int> cubed = powerBase.power(3);
    if (cubed.getRows() != 2 || cubed.getColumns() != 2
        || cubed(0, 0) != 37 || cubed(0, 1) != 54
        || cubed(1, 0) != 81 || cubed(1, 1) != 118
        || powerBase(0, 0) != 1) {
        std::cerr << "Matrix power test failed\n";
        return 1;
    }
    std::cout << "Matrix power test passed\n";

    try {
        powerBase.power(0);
        std::cerr << "Matrix power should reject exponent zero\n";
        return 1;
    } catch (const std::logic_error&) {
        std::cout << "Invalid matrix power test passed\n";
    }

}