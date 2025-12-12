#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <iostream>
#include <cmath>
#include <functional>

class Matrix {
public:
    // Constructors
    Matrix(size_t rows, size_t cols);
    Matrix(size_t rows, size_t cols, double initial_value);
    Matrix(size_t rows, size_t cols, const std::vector<double>& data);

    // Accessors
    double& at(size_t row, size_t col);
    const double& at(size_t row, size_t col) const;
    size_t getRows() const;
    size_t getCols() const;

    // Operations
    static Matrix dot(const Matrix& a, const Matrix& b);
    Matrix transpose() const;
    Matrix operator+(const Matrix& other) const;
    Matrix operator-(const Matrix& other) const;
    Matrix operator*(double scalar) const;
    Matrix operator*(const Matrix& other) const; // Element-wise multiplication (Hadamard product)

    // Activation Functions (applied element-wise)
    Matrix apply(std::function<double(double)> func) const;

    // Cost Function (MSE)
    static double meanSquaredError(const Matrix& output, const Matrix& target);
    static Matrix meanSquaredErrorDerivative(const Matrix& output, const Matrix& target);

    // Utilities
    void print() const;
    void randomize(double min, double max); // Uniform distribution
    void randomize(); // Default -1 to 1

private:
    size_t _rows;
    size_t _cols;
    std::vector<double> _data;
};

#endif // MATRIX_HPP
