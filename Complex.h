#ifndef COMPLEX_H
#define COMPLEX_H

#include <string>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <cmath>

using namespace std;

class Complex {

private:
    float real;
    float imag;

    // Convert a string to float and reject invalid characters
    static float parseFloat(const string& s) {

        if (s.empty()) {
            throw invalid_argument("Empty number");
        }

        size_t pos = 0;
        float value = stof(s, &pos);

        if (pos != s.length()) {
            throw invalid_argument("Invalid number");
        }

        if (!isfinite(value)) {
            throw invalid_argument("Non-finite number");
        }

        return value;
    }

public:

    // Constructor
    Complex(float r = 0, float i = 0) {
        real = r;
        imag = i;
    }

    // Getters
    float getReal() const {
        return real;
    }

    float getImag() const {
        return imag;
    }

    // Addition
    Complex operator+(const Complex& other) const {
        return Complex(real + other.real,
                       imag + other.imag);
    }

    // Subtraction
    Complex operator-(const Complex& other) const {
        return Complex(real - other.real,
                       imag - other.imag);
    }

    // Multiplication
    Complex operator*(const Complex& other) const {
        return Complex(
            real * other.real - imag * other.imag,
            real * other.imag + imag * other.real
        );
    }

    // Division
    Complex operator/(const Complex& other) const {

        float denominator =
            other.real * other.real +
            other.imag * other.imag;

        if (denominator == 0) {
            throw runtime_error("Division by zero");
        }

        float newReal =
            (real * other.real + imag * other.imag)
            / denominator;

        float newImag =
            (imag * other.real - real * other.imag)
            / denominator;

        return Complex(newReal, newImag);
    }

    // Greater than (compare magnitudes)
    bool operator>(const Complex& other) const {
        return real * real + imag * imag >
               other.real * other.real +
               other.imag * other.imag;
    }

    // Equal to (compare magnitudes)
    bool operator==(const Complex& other) const {
        return other.real == real && other.imag == imag;
    }
    // abs function
    float absolute() const {
        return std::sqrt(real * real + imag * imag);
    }
    // Less than (compare magnitudes)
    bool operator<(const Complex& other) const {
        return real * real + imag * imag <
               other.real * other.real +
               other.imag * other.imag;
    }
    // Check zero
    bool isZero() const {
        return real == 0 && imag == 0;
    }

    // Parse complex number from string
    static Complex parse(const string& s) {

        if (s.empty()) {
            throw invalid_argument("Empty complex number");
        }

        // Check that i appears at most once and only at the end
        size_t iPos = s.find('i');

        if (iPos != string::npos) {

            if (iPos != s.length() - 1) {
                throw invalid_argument("Invalid i position");
            }

            if (s.find('i', iPos + 1) != string::npos) {
                throw invalid_argument("Multiple i characters");
            }
        }

        // Real number
        if (iPos == string::npos) {
            return Complex(parseFloat(s), 0);
        }

        // Remove final i
        string num = s.substr(0, s.length() - 1);

        // Find separator between real and imaginary parts
        size_t pos = string::npos;

        for (size_t j = 1; j < num.length(); j++) {
            if (num[j] == '+' || num[j] == '-') {
                pos = j;
                break;
            }
        }

        // Pure imaginary number
        if (pos == string::npos) {

            if (num.empty() || num == "+") {
                return Complex(0, 1);
            }

            if (num == "-") {
                return Complex(0, -1);
            }

            return Complex(0, parseFloat(num));
        }

        // Split real and imaginary parts
        string realPart = num.substr(0, pos);
        string imagPart = num.substr(pos);

        // Handle 3+i and 3-i
        if (imagPart == "+") {
            imagPart = "1";
        }
        else if (imagPart == "-") {
            imagPart = "-1";
        }

        return Complex(
            parseFloat(realPart),
            parseFloat(imagPart)
        );
    }

    // Convert complex number to string
    string toString() const {

        ostringstream out;

        if (imag == 0) {
            out << real;
        }
        else if (real == 0) {
            out << imag << "i";
        }
        else {
            out << real;

            if (imag > 0) {
                out << "+";
            }

            out << imag << "i";
        }

        return out.str();
    }
};

#endif