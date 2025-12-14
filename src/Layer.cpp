#include "Layer.hpp"
#include <iostream>

Layer::Layer(size_t input_size, size_t output_size, ActivationType activation)
    : _weights(input_size, output_size), 
      _biases(1, output_size), // Row vector for biases
      _activationType(activation),
      _input_size(input_size),
      _output_size(output_size),
      _input(1, input_size), // Placeholder
      _z(1, output_size)     // Placeholder
{
    // Initialize weights using He Initialization (for ReLU) or Xavier (for Sigmoid)
    if (_activationType == ActivationType::RELU) {
        // He Initialization: Uniform(-sqrt(6/in), sqrt(6/in))
        double limit = std::sqrt(6.0 / static_cast<double>(input_size));
        _weights.randomize(-limit, limit);
    } else {
        // Xavier Initialization: Uniform(-sqrt(6/(in+out)), sqrt(6/(in+out)))
        double limit = std::sqrt(6.0 / static_cast<double>(input_size + output_size));
        _weights.randomize(-limit, limit);
    }
    
    // Biases are usually initialized to 0
    // _biases is already 0.0 from constructor
}

Matrix Layer::forward(const Matrix& input) {
    _input = input; // Cache input for backward pass
    
    // Z = X * W + B
    // X: 1 x In, W: In x Out -> 1 x Out
    Matrix dotResult = Matrix::dot(input, _weights);
    _z = dotResult + _biases;

    // A = Activation(Z)
    if (_activationType == ActivationType::SIGMOID) {
        return _z.apply(Layer::sigmoid);
    } else {
        return _z.apply(Layer::relu);
    }
}

Matrix Layer::backward(const Matrix& output_gradient, double learning_rate) {
    // output_gradient is dE/dA
    
    // 1. Calculate dE/dZ = dE/dA * dA/dZ
    // dA/dZ is the derivative of the activation function w.r.t Z
    Matrix activationDerivative(1, 1); // Placeholder
    if (_activationType == ActivationType::SIGMOID) {
        activationDerivative = _z.apply(Layer::sigmoidDerivative);
    } else {
        activationDerivative = _z.apply(Layer::reluDerivative);
    }

    // Element-wise multiplication: dE/dZ = output_gradient * activationDerivative
    Matrix dE_dZ = output_gradient * activationDerivative;

    // 2. Calculate gradients for Weights and Biases
    // dE/dW = Input^T * dE/dZ
    Matrix inputTranspose = _input.transpose();
    Matrix dE_dW = Matrix::dot(inputTranspose, dE_dZ);

    // dE/dB = dE/dZ (summed over batch, but here batch=1 so it's just dE/dZ)
    Matrix dE_dB = dE_dZ;

    // 3. Calculate gradient for Input (to pass to previous layer)
    // dE/dInput = dE/dZ * Weights^T
    Matrix weightsTranspose = _weights.transpose();
    Matrix input_gradient = Matrix::dot(dE_dZ, weightsTranspose);

    // 4. Update Weights and Biases
    // W = W - learning_rate * dE/dW
    _weights = _weights - (dE_dW * learning_rate);
    _biases = _biases - (dE_dB * learning_rate);

    return input_gradient;
}

const Matrix& Layer::getWeights() const { return _weights; }
const Matrix& Layer::getBiases() const { return _biases; }
void Layer::setWeights(const Matrix& weights) { _weights = weights; }
void Layer::setBiases(const Matrix& biases) { _biases = biases; }

size_t Layer::getInputSize() const { return _input_size; }
size_t Layer::getOutputSize() const { return _output_size; }
ActivationType Layer::getActivationType() const { return _activationType; }

// --- Static Activation Functions ---

double Layer::sigmoid(double x) {
    return 1.0 / (1.0 + std::exp(-x));
}

double Layer::sigmoidDerivative(double x) {
    double s = sigmoid(x);
    return s * (1.0 - s);
}

double Layer::relu(double x) {
    return x > 0 ? x : 0.0;
}

double Layer::reluDerivative(double x) {
    return x > 0 ? 1.0 : 0.0;
}
