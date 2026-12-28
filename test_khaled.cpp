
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

    
    Matrix<int> parsedMatrix;
    if (!parsedMatrix.parse("[1 2 3;4 5 6]")) {
        std::cerr << "Integer matrix parse test failed\n";
        return 1;
    }
    if (parsedMatrix.getRows() != 2 || parsedMatrix.getColumns() != 3
        || parsedMatrix(0, 2) != 3 || parsedMatrix(1, 0) != 4
        || parsedMatrix.toString() != "[1 2 3;4 5 6]") {
        std::cerr << "Integer matrix parse/toString test failed\n";
        return 1;
    }
    std::cout << "Integer parse/toString test passed\n";

    if (parsedMatrix.parse("[1 2;3]")
        || parsedMatrix.toString() != "[1 2 3;4 5 6]") {
        std::cerr << "Invalid parse handling test failed\n";
        return 1;
    }
    std::cout << "Invalid parse handling test passed\n";

    Matrix<std::complex<double>> complexMatrix;
    if (!complexMatrix.parse("[1+2i -i;3 4-5i]")
        || complexMatrix.toString() != "[1+2i -i;3 4-5i]") {
        std::cerr << "Complex parse/toString test failed\n";
        return 1;
    }
    std::cout << "Complex parse/toString test passed\n";

}