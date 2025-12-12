#include "Matrix.hpp"
#include <stdexcept>
#include <iomanip>
#include <random>

Matrix::Matrix(size_t rows, size_t cols) : _rows(rows), _cols(cols), _data(rows * cols, 0.0) {}

Matrix::Matrix(size_t rows, size_t cols, double initial_value) : _rows(rows), _cols(cols), _data(rows * cols, initial_value) {}

Matrix::Matrix(size_t rows, size_t cols, const std::vector<double>& data) : _rows(rows), _cols(cols), _data(data) {
    if (data.size() != rows * cols) {
        throw std::invalid_argument("Data size does not match matrix dimensions");
    }
}

double& Matrix::at(size_t row, size_t col) {
    if (row >= _rows || col >= _cols) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    return _data[row * _cols + col];
}

const double& Matrix::at(size_t row, size_t col) const {
    if (row >= _rows || col >= _cols) {
        throw std::out_of_range("Matrix index out of bounds");
    }
    return _data[row * _cols + col];
}

size_t Matrix::getRows() const { return _rows; }
size_t Matrix::getCols() const { return _cols; }

Matrix Matrix::dot(const Matrix& a, const Matrix& b) {
    if (a._cols != b._rows) {
        throw std::invalid_argument("Matrix dimensions incompatible for dot product");
    }
    Matrix result(a._rows, b._cols);
    for (size_t i = 0; i < a._rows; ++i) {
        for (size_t j = 0; j < b._cols; ++j) {
            double sum = 0.0;
            for (size_t k = 0; k < a._cols; ++k) {
                sum += a.at(i, k) * b.at(k, j);
            }
            result.at(i, j) = sum;
        }
    }
    return result;
}

Matrix Matrix::transpose() const {
    Matrix result(_cols, _rows);
    for (size_t i = 0; i < _rows; ++i) {
        for (size_t j = 0; j < _cols; ++j) {
            result.at(j, i) = at(i, j);
        }
    }
    return result;
}

Matrix Matrix::operator+(const Matrix& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::invalid_argument("Matrix dimensions must match for addition");
    }
    Matrix result(_rows, _cols);
    for (size_t i = 0; i < _data.size(); ++i) {
        result._data[i] = _data[i] + other._data[i];
    }
    return result;
}

Matrix Matrix::operator-(const Matrix& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::invalid_argument("Matrix dimensions must match for subtraction");
    }
    Matrix result(_rows, _cols);
    for (size_t i = 0; i < _data.size(); ++i) {
        result._data[i] = _data[i] - other._data[i];
    }
    return result;
}

Matrix Matrix::operator*(double scalar) const {
    Matrix result(_rows, _cols);
    for (size_t i = 0; i < _data.size(); ++i) {
        result._data[i] = _data[i] * scalar;
    }
    return result;
}

Matrix Matrix::operator*(const Matrix& other) const {
    if (_rows != other._rows || _cols != other._cols) {
        throw std::invalid_argument("Matrix dimensions must match for element-wise multiplication");
    }
    Matrix result(_rows, _cols);
    for (size_t i = 0; i < _data.size(); ++i) {
        result._data[i] = _data[i] * other._data[i];
    }
    return result;
}

Matrix Matrix::apply(std::function<double(double)> func) const {
    Matrix result(_rows, _cols);
    for (size_t i = 0; i < _data.size(); ++i) {
        result._data[i] = func(_data[i]);
    }
    return result;
}

double Matrix::meanSquaredError(const Matrix& output, const Matrix& target) {
    if (output.getRows() != target.getRows() || output.getCols() != target.getCols()) {
        throw std::invalid_argument("Matrix dimensions must match for MSE");
    }
    // MSE = 1/2 * Σ (Target - Output)^2
    double sum = 0.0;
    for (size_t i = 0; i < output._data.size(); ++i) {
        double diff = target._data[i] - output._data[i];
        sum += diff * diff;
    }
    return 0.5 * sum;
}

Matrix Matrix::meanSquaredErrorDerivative(const Matrix& output, const Matrix& target) {
    if (output.getRows() != target.getRows() || output.getCols() != target.getCols()) {
        throw std::invalid_argument("Matrix dimensions must match for MSE derivative");
    }
    // Derivative of 0.5 * (target - output)^2 with respect to output is -(target - output) = output - target
    // Wait, standard MSE is (output - target)^2. Derivative is 2*(output - target).
    // User specified formula: E = 1/2 * (Target - Output)^2.
    // Let x = Output, y = Target. E = 0.5 * (y - x)^2.
    // dE/dx = 0.5 * 2 * (y - x) * (-1) = -(y - x) = x - y = Output - Target.
    
    Matrix result(output.getRows(), output.getCols());
    for (size_t i = 0; i < output._data.size(); ++i) {
        result._data[i] = output._data[i] - target._data[i];
    }
    return result;
}

void Matrix::print() const {
    std::cout << "Matrix (" << _rows << "x" << _cols << "):\n";
    for (size_t i = 0; i < _rows; ++i) {
        for (size_t j = 0; j < _cols; ++j) {
            std::cout << std::setw(8) << std::fixed << std::setprecision(4) << at(i, j) << " ";
        }
        std::cout << "\n";
    }
}

void Matrix::randomize() {
    randomize(-1.0, 1.0);
}

void Matrix::randomize(double min, double max) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(min, max);

    for (double& val : _data) {
        val = dis(gen);
    }
}
