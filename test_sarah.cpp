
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


 Matrix<float> matrix(2, 2);
    matrix(0, 0) = 4.0f;
    matrix(0, 1) = 7.0f;
    matrix(1, 0) = 2.0f;
    matrix(1, 1) = 6.0f;

    const Matrix<float> inverse = matrix.inverse();
    if (!nearlyEqual(inverse(0, 0), 0.6f)
        || !nearlyEqual(inverse(0, 1), -0.7f)
        || !nearlyEqual(inverse(1, 0), -0.2f)
        || !nearlyEqual(inverse(1, 1), 0.4f)
        || matrix(0, 0) != 4.0f) {
        std::cerr << "Matrix inverse test failed\n";
        return 1;
    }
    std::cout << "Matrix inverse test passed\n";

    Matrix<float> identity(2, 2);
    identity(0, 0) = 1.0f;
    identity(1, 1) = 1.0f;

    const Matrix<float> quotient = identity.divide(matrix);
    if (!nearlyEqual(quotient(0, 0), 0.6f)
        || !nearlyEqual(quotient(0, 1), -0.7f)
        || !nearlyEqual(quotient(1, 0), -0.2f)
        || !nearlyEqual(quotient(1, 1), 0.4f)) {
        std::cerr << "Matrix division test failed\n";
        return 1;
    }
    std::cout << "Matrix division test passed\n";

}