
#include <iostream>
#include <cmath>
#include <complex>
#include <string>
#include "matrix.h"


bool nearlyEqual(float actual, float expected) {
    return std::abs(actual - expected) < 0.0001f;
}

int main() {
    
    Matrix<int> addLeft(2, 2);
    Matrix<int> addRight(2, 2);
    Matrix<int> numbers(2, 3);

    numbers(0, 0) = 7;
    numbers(0, 1) = 8;
    numbers(1, 0) = 42;
    numbers(1, 1) = 43;
    numbers(1, 2) = 42;

    addLeft(0, 0) = 1;
    addLeft(0, 1) = 2;
    addLeft(1, 0) = 3;
    addLeft(1, 1) = 4;

    addRight(0, 0) = 5;
    addRight(0, 1) = 6;
    addRight(1, 0) = 7;
    addRight(1, 1) = 8;

    const Matrix<int> addResult = addLeft.add(addRight);
    if (addResult(0, 0) != 6 || addResult(0, 1) != 8
        || addResult(1, 0) != 10 || addResult(1, 1) != 12) {
        std::cerr << "Matrix addition test failed\n";
        return 1;
    }
    std::cout << "addition test passed\n";

    const Matrix<int> subResult = addRight.sub(addLeft);
    if (subResult(0, 0) != 4 || subResult(0, 1) != 4
        || subResult(1, 0) != 4 || subResult(1, 1) != 4) {
        std::cerr << "Matrix subtraction test failed\n";
        return 1;
    }
    std::cout << "subtraction test passed\n";

    const Matrix<int> transposed = numbers.transpose();
    if (transposed.getRows() != 3 || transposed.getColumns() != 2
        || transposed(0, 0) != 7 || transposed(0, 1) != 42
        || transposed(1, 0) != 8 || transposed(1, 1) != 43
        || transposed(2, 0) != 0 || transposed(2, 1) != 42) {
        std::cerr << "Matrix transpose test failed\n";
        return 1;
    }
    std::cout << "transpose test passed\n";

}