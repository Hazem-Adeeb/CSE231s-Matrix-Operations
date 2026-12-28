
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

if (numbers.getRows() == 2 && numbers.getColumns() == 3)
{
    std::cout << "size test passed\n";
}


    Matrix<int> square(3, 3);
if (square.isSquare() && !numbers.isSquare())
{
    std::cout << "Square matrix test passed\n";
}

    Matrix<float> floatMatrix(3, 3);
    floatMatrix(0, 0) = 1.0f;
    floatMatrix(0, 1) = 2.0f;
    floatMatrix(0, 2) = 3.0f;
    floatMatrix(1, 0) = 0.0f;
    floatMatrix(1, 1) = 1.0f;
    floatMatrix(1, 2) = 4.0f;
    floatMatrix(2, 0) = 5.0f;
    floatMatrix(2, 1) = 6.0f;
    floatMatrix(2, 2) = 0.0f;



    const float determinant = floatMatrix.determinant();
if(std::abs(determinant - 1.0f) < 0.0001f){
    std::cout << "determinant test passed\n";
}

}