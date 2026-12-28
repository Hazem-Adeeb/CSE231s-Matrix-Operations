// ============================================================
//  Matrix Operations Project - main program
//
//  Input (no prompts):
//     line 1: first matrix, e.g. [1 2;3 4]
//     line 2: operator:  + - * / ^ T D I
//     line 3: second matrix (+ - * /) or exponent (^)
//  Output: the result, or ERROR
// ============================================================

#include <cctype>
#include <iostream>
#include <stdexcept>
#include <string>
#include "matrix.h"

// ---------------- Input helpers -----------------------------

// Reads one line. Fails if there is no line to read.
std::string readLine()
{
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::invalid_argument("missing input");
    }
    return line;
}

// Reads one line and converts it to a matrix.
Matrix<Complex> readMatrix()
{
    Matrix<Complex> matrix;
    if (!matrix.parse(readLine())) {
        throw std::invalid_argument("bad matrix");
    }
    return matrix;
}

// Reads the operator. The line must be exactly one character.
char readOperator()
{
    std::string line = readLine();
    if (line.size() != 1) {
        throw std::invalid_argument("bad operator");
    }
    return line[0];
}

// Reads the exponent. It must be a positive whole number.
int readExponent()
{
    std::string line = readLine();
    if (line.empty()) {
        throw std::invalid_argument("missing exponent");
    }
    for (unsigned char c : line) {
        if (!std::isdigit(c)) {
            throw std::invalid_argument("exponent is not a whole number");
        }
    }

    int exponent = std::stoi(line);   // throws if the number is too big
    if (exponent == 0) {
        throw std::invalid_argument("exponent must be positive");
    }
    return exponent;
}

// ---------------- Main program ------------------------------

int main()
{
    try {
        // 1. Read the first matrix and the operator
        Matrix<Complex> first = readMatrix();
        char op = readOperator();

        // 2. Perform the operation and print the result
        switch (op)
        {
        // --- Operations with a second matrix ---
        case '+':   // Addition
            std::cout << first.add(readMatrix()).toString() << std::endl;
            break;

        case '-':   // Subtraction
            std::cout << first.sub(readMatrix()).toString() << std::endl;
            break;

        case '*':   // Multiplication
            std::cout << first.multiply(readMatrix()).toString() << std::endl;
            break;

        case '/':   // Division: first * inverse(second)
            std::cout << first.divide(readMatrix()).toString() << std::endl;
            break;

        // --- Operation with an exponent ---
        case '^':   // Power
            std::cout << first.power(readExponent()).toString() << std::endl;
            break;

        // --- Operations on one matrix ---
        case 'T':   // Transpose
            std::cout << first.transpose().toString() << std::endl;
            break;

        case 'D':   // Determinant (a single value)
            std::cout << first.determinant().toString() << std::endl;
            break;

        case 'I':   // Inverse
            std::cout << first.inverse().toString() << std::endl;
            break;

        default:    // Unknown operator
            throw std::invalid_argument("unknown operator");
        }
    }
    // 3. Every error ends up here
    catch (const std::exception&) {
        std::cout << "ERROR" << std::endl;
        return 1;
    }

    return 0;
}