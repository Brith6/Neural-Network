#ifndef LAYER_HPP
#define LAYER_HPP

#include "Matrix.hpp"
#include <cmath>
#include <algorithm>

enum class ActivationType {
    SIGMOID,
    RELU
};

class Layer {
public:
    // Constructor
    // input_size: Number of neurons in the previous layer
    // output_size: Number of neurons in this layer
    // activation: Activation function to use
    Layer(size_t input_size, size_t output_size, ActivationType activation = ActivationType::SIGMOID);

    // Forward Pass
    // Computes Z = Input * Weights + Biases
    // Returns A = Activation(Z)
    Matrix forward(const Matrix& input);

    // Backward Pass
    // output_gradient: dE/dA (Gradient of error w.r.t output of this layer)
    // learning_rate: Alpha for Gradient Descent
    // Returns input_gradient: dE/dInput (Gradient to pass to previous layer)
    Matrix backward(const Matrix& output_gradient, double learning_rate);

    // Getters/Setters for Serialization
    const Matrix& getWeights() const;
    const Matrix& getBiases() const;
    void setWeights(const Matrix& weights);
    void setBiases(const Matrix& biases);
    
    size_t getInputSize() const;
    size_t getOutputSize() const;
    ActivationType getActivationType() const;

private:
    Matrix _weights;
    Matrix _biases;
    ActivationType _activationType;
    size_t _input_size;
    size_t _output_size;

    // Cache for backprop
    Matrix _input; // Stores the input passed to forward()
    Matrix _z;     // Stores the linear result (Input * Weights + Biases)

    // Activation Helpers
    static double sigmoid(double x);
    static double sigmoidDerivative(double x);
    static double relu(double x);
    static double reluDerivative(double x);
};

#endif // LAYER_HPP
