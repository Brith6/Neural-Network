#ifndef NETWORK_HPP
#define NETWORK_HPP

#include "Layer.hpp"
#include <vector>
#include <string>

class Network {
public:
    Network();

    // Building the network
    void addLayer(const Layer& layer);

    // Core operations
    Matrix forward(const Matrix& input);
    void backward(const Matrix& output_gradient, double learning_rate);

    // Training
    // inputs: Vector of input matrices (1xN)
    // targets: Vector of target matrices (1xM)
    // epochs: Number of times to iterate over the dataset
    // learning_rate: Step size for gradient descent
    void train(const std::vector<Matrix>& inputs, const std::vector<Matrix>& targets, int epochs, double learning_rate);

    // Prediction
    // Returns the index of the highest value in the output (classification)
    // or the raw output matrix if needed.
    int predict(const Matrix& input);
    Matrix predictRaw(const Matrix& input);

    // Serialization
    void save(const std::string& filename) const;
    void load(const std::string& filename);

    size_t getOutputSize() const;

private:
    std::vector<Layer> _layers;
};

#endif // NETWORK_HPP
