#include "Network.hpp"
#include <iostream>
#include <fstream>
#include <stdexcept>

Network::Network() {}

void Network::addLayer(const Layer& layer) {
    _layers.push_back(layer);
}

Matrix Network::forward(const Matrix& input) {
    Matrix output = input;
    for (auto& layer : _layers) {
        output = layer.forward(output);
    }
    return output;
}

void Network::backward(const Matrix& output_gradient, double learning_rate) {
    Matrix gradient = output_gradient;
    // Iterate backwards through layers
    for (auto it = _layers.rbegin(); it != _layers.rend(); ++it) {
        gradient = it->backward(gradient, learning_rate);
    }
}

void Network::train(const std::vector<Matrix>& inputs, const std::vector<Matrix>& targets, int epochs, double learning_rate) {
    if (inputs.size() != targets.size()) {
        throw std::invalid_argument("Inputs and targets must have the same size");
    }

    for (int epoch = 0; epoch < epochs; ++epoch) {
        double total_error = 0.0;
        
        for (size_t i = 0; i < inputs.size(); ++i) {
            // 1. Forward
            Matrix output = forward(inputs[i]);
            
            // 2. Compute Error (for display)
            total_error += Matrix::meanSquaredError(output, targets[i]);
            
            // 3. Compute Gradient
            Matrix gradient = Matrix::meanSquaredErrorDerivative(output, targets[i]);
            
            // 4. Backward
            backward(gradient, learning_rate);
        }
        
        // Optional: Print progress
        if ((epoch + 1) % 10 == 0 || epoch == 0) {
            std::cout << "Epoch " << epoch + 1 << "/" << epochs << " - Error: " << total_error / inputs.size() << std::endl;
        }
    }
}

Matrix Network::predictRaw(const Matrix& input) {
    return forward(input);
}

int Network::predict(const Matrix& input) {
    Matrix output = forward(input);
    
    // Find index of max value
    int max_index = 0;
    double max_val = output.at(0, 0);
    
    for (size_t i = 1; i < output.getCols(); ++i) {
        if (output.at(0, i) > max_val) {
            max_val = output.at(0, i);
            max_index = i;
        }
    }
    return max_index;
}

void Network::save(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file for saving: " + filename);
    }

    file << _layers.size() << "\n";

    for (const auto& layer : _layers) {
        file << layer.getInputSize() << " " << layer.getOutputSize() << " " << static_cast<int>(layer.getActivationType()) << "\n";
        
        // Save Weights
        const Matrix& weights = layer.getWeights();
        for (size_t i = 0; i < weights.getRows(); ++i) {
            for (size_t j = 0; j < weights.getCols(); ++j) {
                file << weights.at(i, j) << " ";
            }
        }
        file << "\n";

        // Save Biases
        const Matrix& biases = layer.getBiases();
        for (size_t i = 0; i < biases.getRows(); ++i) {
            for (size_t j = 0; j < biases.getCols(); ++j) {
                file << biases.at(i, j) << " ";
            }
        }
        file << "\n";
    }
    
    file.close();
    // std::cout << "Network saved to " << filename << std::endl;
}

void Network::load(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file for loading: " + filename);
    }

    _layers.clear();
    
    size_t num_layers;
    file >> num_layers;

    for (size_t l = 0; l < num_layers; ++l) {
        size_t in_size, out_size;
        int act_type_int;
        file >> in_size >> out_size >> act_type_int;
        
        ActivationType act_type = static_cast<ActivationType>(act_type_int);
        Layer layer(in_size, out_size, act_type);

        // Load Weights
        Matrix weights(in_size, out_size);
        for (size_t i = 0; i < in_size; ++i) {
            for (size_t j = 0; j < out_size; ++j) {
                double val;
                file >> val;
                weights.at(i, j) = val;
            }
        }
        layer.setWeights(weights);

        // Load Biases
        Matrix biases(1, out_size);
        for (size_t i = 0; i < 1; ++i) {
            for (size_t j = 0; j < out_size; ++j) {
                double val;
                file >> val;
                biases.at(i, j) = val;
            }
        }
        layer.setBiases(biases);

        _layers.push_back(layer);
    }

    file.close();
    // std::cout << "Network loaded from " << filename << std::endl;
}

size_t Network::getOutputSize() const {
    if (_layers.empty()) return 0;
    return _layers.back().getOutputSize();
}
