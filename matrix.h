// ================================================================
//  matrix.h - Matrix class for the CSE231s Matrix Operations Project
//
//  Who wrote what (search for the name to jump to that part):
//     Rana    class Complex                     (in Complex.h)
//     Khaled  parse, toString, input checks     (Parts A, C, I)
//     Riad    add, sub, transpose               (Part D)
//     Zeina   multiply, power                   (Part E)
//     Hazem   determinant, main()               (Part F, main.cpp)
//     Sarah   inverse, divide                   (Part G)
//     Shared  data, constructors, access        (Parts B, H)
// ================================================================

#ifndef MATRIX_H
#define MATRIX_H

#include <cctype>
#include <cmath>
#include <complex>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>
#include "Complex.h"

// ################################################################
//  PART A - KHALED: helpers for reading and printing values
// ################################################################

// Removes spaces from both ends
inline std::string trim(const std::string& s) {
    const char* spaces = " \t\r\n";
    std::size_t first = s.find_first_not_of(spaces);

    if (first == std::string::npos) {
        return "";
    }

    std::size_t last = s.find_last_not_of(spaces);
    return s.substr(first, last - first + 1);
}

// Reads a number without a sign (12, 2.5, .5, 1e3) starting at position p
inline bool readNumber(const std::string& s, std::size_t& p, double& value) {
    auto isDigit = [](char c) { return std::isdigit(static_cast<unsigned char>(c)) != 0; };
    std::size_t start = p;
    int digits = 0;

    while (p < s.size() && isDigit(s[p])) { p++; digits++; }

    if (p < s.size() && s[p] == '.') {
        p++;
        while (p < s.size() && isDigit(s[p])) { p++; digits++; }
    }

    if (digits == 0) {
        p = start;
        return false;
    }

    if (p < s.size() && (s[p] == 'e' || s[p] == 'E')) {
        std::size_t q = p + 1;
        if (q < s.size() && (s[q] == '+' || s[q] == '-')) q++;
        if (q < s.size() && isDigit(s[q])) {
            while (q < s.size() && isDigit(s[q])) q++;
            p = q;
        }
    }

    value = std::atof(s.substr(start, p - start).c_str());
    return true;
}

// Reads one element: 2.5   5i   -i   3+2i
inline bool readElement(const std::string& s, double& re, double& im) {
    bool hasReal = false;
    bool hasImag = false;
    std::size_t p = 0;
    re = 0;
    im = 0;

    while (p < s.size()) {
        double sign = 1;

        if (s[p] == '+' || s[p] == '-') {
            sign = (s[p] == '-') ? -1 : 1;
            p++;
        } else if (p != 0) {
            return false;
        }

        double v = 1;
        bool hasNumber = readNumber(s, p, v);

        if (p < s.size() && s[p] == 'i') {      // imaginary part
            if (hasImag) return false;
            im = sign * v;
            hasImag = true;
            p++;
        } else {                                // real part (comes first)
            if (!hasNumber || hasReal || hasImag) return false;
            re = sign * v;
            hasReal = true;
        }
    }

    return hasReal || hasImag;
}

// Stores the value in a real matrix (imaginary part is not allowed)
template <typename U>
bool storeValue(double re, double im, U& out) {
    out = static_cast<U>(re);
    return im == 0 && std::isfinite(out);
}

// Stores the value in a std::complex matrix
template <typename U>
bool storeValue(double re, double im, std::complex<U>& out) {
    out = std::complex<U>(static_cast<U>(re), static_cast<U>(im));
    return std::isfinite(out.real()) && std::isfinite(out.imag());
}

// Text -> value (real and std::complex types)
template <typename U>
bool parseMatrixValue(const std::string& token, U& out) {
    double re, im;
    return readElement(token, re, im) && storeValue(re, im, out);
}

// Text -> value (our Complex class)
inline bool parseMatrixValue(const std::string& token, Complex& out) {
    double re, im;
    if (!readElement(token, re, im) || !std::isfinite(re) || !std::isfinite(im)) {
        return false;
    }

    try {
        out = Complex::parse(token);
    } catch (const std::exception&) {
        return false;
    }

    return true;
}

// Converts a real value to text
template <typename U>
std::string valueToString(const U& v) {
    std::ostringstream out;
    out << (v == U(0) ? U(0) : v);              // never print -0
    return out.str();
}

// Converts a std::complex value to text: 3+2i
template <typename U>
std::string valueToString(const std::complex<U>& v) {
    std::string re = valueToString(v.real());
    std::string im = valueToString(v.imag());

    if (im == "0") return re;

    std::string part = (im == "1") ? "i" : (im == "-1") ? "-i" : im + "i";

    if (re == "0") return part;

    return re + (part[0] == '-' ? "" : "+") + part;
}

// Converts our Complex class to text
inline std::string valueToString(const Complex& v) {
    return v.toString();
}

// ################################################################
//  THE MATRIX CLASS
// ################################################################

template <typename T>
class Matrix {

    // ############################################################
    //  PART B - SHARED: data, constructors, sizes
    // ############################################################
private:
    std::vector<std::vector<T>> data;
    std::size_t rows;
    std::size_t columns;

public:
    Matrix() : rows(0), columns(0) {}       // empty matrix, filled by parse()

    Matrix(std::size_t r, std::size_t c)
        : data(r, std::vector<T>(c)), rows(r), columns(c) {}

    std::size_t getRows() const {
        return rows;
    }

    std::size_t getColumns() const {
        return columns;
    }

    bool isSquare() const {
        return rows == columns;
    }

private:
    bool sameSize(const Matrix& B) const {
        return (rows == B.rows) && (columns == B.columns);
    }

    // ############################################################
    //  PART C - KHALED: read and print a matrix
    // ############################################################
public:
    // Reads text like [1 2;3 4]. Returns false if the format is wrong.
    bool parse(const std::string& input) {
        const std::size_t MAX_SIZE = 100;
        std::string text = trim(input);

        if (text.size() < 3 || text.front() != '[' || text.back() != ']') {
            return false;
        }

        std::string body = text.substr(1, text.size() - 2);
        std::vector<std::vector<T>> result;
        std::size_t start = 0;

        while (true) {
            std::size_t end = body.find(';', start);    // a row ends at ';'
            std::size_t length = (end == std::string::npos) ? end : end - start;

            std::istringstream in(body.substr(start, length));
            std::string token;
            std::vector<T> row;

            while (in >> token) {                       // spaces separate elements
                T value;

                if (!parseMatrixValue(token, value)) {
                    return false;
                }

                row.push_back(value);
            }

            if (row.empty() || row.size() > MAX_SIZE) {
                return false;
            }

            if (!result.empty() && row.size() != result[0].size()) {
                return false;
            }

            result.push_back(row);

            if (result.size() > MAX_SIZE) {
                return false;
            }

            if (end == std::string::npos) {
                break;
            }

            start = end + 1;
        }

        // Save only after the whole input is valid
        data = result;
        rows = data.size();
        columns = data[0].size();
        return true;
    }

    // Converts the matrix back to text like [1 2;3 4]
    std::string toString() const {
        std::string out = "[";

        for (std::size_t i = 0; i < rows; i++) {
            if (i > 0) out += ";";

            for (std::size_t j = 0; j < columns; j++) {
                if (j > 0) out += " ";
                out += valueToString(data[i][j]);
            }
        }

        return out + "]";
    }

    // ############################################################
    //  PART D - RIAD: addition, subtraction, transpose
    // ############################################################

    // ---------- Addition ----------
    Matrix add(const Matrix& B) const {
        if (!sameSize(B)) {
            throw std::logic_error("Sizes do not match.");
        }

        Matrix result(rows, columns);

        for (std::size_t i = 0; i < rows; i++) {
            for (std::size_t j = 0; j < columns; j++) {
                result.data[i][j] = data[i][j] + B.data[i][j];
            }
        }

        return result;
    }

    // ---------- Subtraction ----------
    Matrix sub(const Matrix& B) const {
        if (!sameSize(B)) {
            throw std::logic_error("Sizes do not match.");
        }

        Matrix result(rows, columns);

        for (std::size_t i = 0; i < rows; i++) {
            for (std::size_t j = 0; j < columns; j++) {
                result.data[i][j] = data[i][j] - B.data[i][j];
            }
        }

        return result;
    }

    // ---------- Transpose ----------
    Matrix transpose() const {
        Matrix result(columns, rows);

        for (std::size_t i = 0; i < rows; i++) {
            for (std::size_t j = 0; j < columns; j++) {
                result.data[j][i] = data[i][j];
            }
        }

        return result;
    }

    // ############################################################
    //  PART E - ZEINA: multiplication and power
    // ############################################################

    // ---------- Multiplication ----------
    Matrix multiply(const Matrix& B) const {
        // Columns of A must equal rows of B
        if (rows == 0 || columns == 0 || B.columns == 0 || columns != B.rows) {
            throw std::logic_error("Sizes do not match.");
        }

        Matrix result(rows, B.columns);

        for (std::size_t i = 0; i < rows; i++) {
            for (std::size_t j = 0; j < B.columns; j++) {
                T sum = T(0);

                for (std::size_t k = 0; k < columns; k++) {
                    sum = data[i][k] * B.data[k][j] + sum;
                }

                result.data[i][j] = sum;
            }
        }

        return result;
    }

    // ---------- Power ----------
    Matrix power(int x) const {
        // Only a non-empty square matrix, with a positive power
        if (rows == 0 || !isSquare() || x <= 0) {
            throw std::logic_error("Invalid power operation.");
        }

        Matrix result(rows, columns);
        for (std::size_t i = 0; i < rows; i++) {
            result.data[i][i] = T(1);           // identity matrix
        }

        Matrix base = *this;

        while (x > 0) {                         // fast exponentiation
            if (x % 2 == 1) {
                result = result.multiply(base);
            }

            x /= 2;

            if (x > 0) {
                base = base.multiply(base);
            }
        }

        return result;
    }

    // ############################################################
    //  PART F - HAZEM: determinant
    // ############################################################

    // ---------- Public function: checks the size ----------
    T determinant() const {
        if (!isSquare()) {
            throw std::logic_error("Determinant is only defined for square matrices.");
        }

        return calcule_determinant();
    }

private:
    // ---------- Gaussian elimination with partial pivoting ----------
    T calcule_determinant() const {
        T determinant = T(1);
        int sign = 1;                       // changes when two rows are swapped
        auto data_copy = this->data;        // work on a copy of the matrix

        for (std::size_t i = 0; i < columns; ++i) {
            // Find the row with the largest pivot
            std::size_t maxRow = i;
            T max_value = data_copy[i][i];

            for (std::size_t j = i + 1; j < rows; ++j) {
                if (data_copy[j][i].absolute() > max_value.absolute()) {
                    max_value = data_copy[j][i];
                    maxRow = j;
                }
            }

            if (max_value == T(0)) {
                return T(0);                // zero pivot: determinant is zero
            }

            if (i != maxRow) {
                data_copy[i].swap(data_copy[maxRow]);
                sign = -sign;
            }

            // Make the values below the pivot zero
            for (std::size_t j = i + 1; j < rows; ++j) {
                T factor = data_copy[j][i] / data_copy[i][i];

                for (std::size_t k = i; k < columns; ++k) {
                    data_copy[j][k] = data_copy[j][k] - factor * data_copy[i][k];
                }
            }
        }

        // Multiply the diagonal
        for (std::size_t i = 0; i < rows; ++i) {
            determinant = data_copy[i][i] * determinant;
        }

        return determinant * sign;
    }

    // ############################################################
    //  PART G - SARAH: inverse and division
    // ############################################################
public:
    // ---------- Inverse (Gauss-Jordan elimination) ----------
    Matrix inverse() const {
        static_assert(!std::is_integral<T>::value,
            "inverse() requires a floating-point or complex type.");

        if (!isSquare() || rows == 0) {
            throw std::logic_error("Inverse requires a non-empty square matrix.");
        }

        // Real is the type of an absolute value
        using Real = decltype(T{}.absolute());

        std::size_t n = rows;
        Matrix A = *this;
        Matrix inv(n, n);
        Real scale = 0;

        // Build the identity matrix and find the largest value in A
        for (std::size_t i = 0; i < n; i++) {
            inv(i, i) = T(1);  // other elements are already zero
            for (std::size_t j = 0; j < n; j++) {
                if (A(i, j).absolute() > scale) scale = A(i, j).absolute();
            }
        }

        // Anything this small counts as zero
        const Real tolerance =
            std::numeric_limits<Real>::epsilon() * Real(n) * scale;

        // Gauss-Jordan elimination
        for (std::size_t i = 0; i < n; i++) {

            // Partial pivoting: pick the largest value in the column
            std::size_t pivotRow = i;
            for (std::size_t k = i + 1; k < n; k++) {
                if (A(k, i).absolute() > A(pivotRow, i).absolute()) pivotRow = k;
            }

            if (A(pivotRow, i).absolute() <= tolerance) {
                throw std::logic_error("Matrix is singular or nearly singular.");
            }

            // Swap rows
            A.data[i].swap(A.data[pivotRow]);
            inv.data[i].swap(inv.data[pivotRow]);

            // Make the pivot equal to 1
            T pivot = A(i, i);
            for (std::size_t j = 0; j < n; j++) {
                A(i, j) = A(i, j) / pivot;
                inv(i, j) = inv(i, j) / pivot;
            }

            // Make the other numbers in the column zero
            for (std::size_t k = 0; k < n; k++) {
                if (k == i) continue;

                T factor = A(k, i);
                for (std::size_t j = 0; j < n; j++) {
                    A(k, j) = A(k, j) - factor * A(i, j);
                    inv(k, j) = inv(k, j) - factor * inv(i, j);
                }
            }
        }

        return inv;
    }

    // ---------- Division: A * inverse(B) ----------
    Matrix divide(const Matrix& B) const {

        // B must be square and dimensions must match
        if (!B.isSquare() || columns != B.rows) {
            throw std::logic_error(
                "Division requires a square divisor with matching dimensions."
            );
        }

        // Find the inverse of B
        Matrix invB = B.inverse();

        // Create a matrix for the answer
        Matrix result(rows, B.columns);

        // Multiply A by inverse of B
        for (std::size_t i = 0; i < rows; i++) {
            for (std::size_t j = 0; j < B.columns; j++) {

                result(i, j) = T(0);

                for (std::size_t k = 0; k < columns; k++) {
                    result(i, j) = data[i][k] * invB(k, j) + result(i, j);
                }
            }
        }

        return result;
    }

    // ############################################################
    //  PART H - SHARED: element access, e.g. A(0, 1)
    // ############################################################

    // ---------- Read and write ----------
    T& operator()(std::size_t row, std::size_t column) {
        if (row >= rows || column >= columns) {
            throw std::out_of_range("Matrix indices are out of range.");
        }
        return data[row][column];
    }

    // ---------- Read only ----------
    const T& operator()(std::size_t row, std::size_t column) const {
        if (row >= rows || column >= columns) {
            throw std::out_of_range("Matrix indices are out of range.");
        }
        return data[row][column];
    }
};

// ################################################################
//  PART I - KHALED: input validation and ERROR
// ################################################################

// Accepts exactly one of the allowed operators
inline bool parseOperator(const std::string& line, char& op) {
    std::string text = trim(line);
    std::string allowed = "+-*/^TDI";

    if (text.size() != 1 || allowed.find(text[0]) == std::string::npos) {
        return false;
    }

    op = text[0];
    return true;
}

// The power must be a positive integer
inline bool parsePower(const std::string& line, int& x) {
    std::string text = trim(line);
    long value = 0;

    for (char c : text) {
        if (c < '0' || c > '9') return false;

        value = value * 10 + (c - '0');

        if (value > 1000000) return false;
    }

    if (value == 0) return false;               // also rejects empty text

    x = static_cast<int>(value);
    return true;
}

inline bool needsSecondMatrix(char op) {
    return op == '+' || op == '-' || op == '*' || op == '/';
}

// B is ignored for ^ T D I
template <typename T>
bool sizesAreValid(const Matrix<T>& A, char op, const Matrix<T>& B) {
    if (A.getRows() == 0) return false;

    switch (op) {
        case '+':
        case '-':
            return A.getRows() == B.getRows() && A.getColumns() == B.getColumns();
        case '*':
            return A.getColumns() == B.getRows();
        case '/':
            return B.isSquare() && A.getColumns() == B.getRows();
        case '^':
        case 'D':
        case 'I':
            return A.isSquare();
        case 'T':
            return true;
        default:
            return false;
    }
}

inline int printError() {
    std::cout << "ERROR" << std::endl;
    return 1;
}

#endif