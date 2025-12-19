#include "Network.hpp"
#include "Parser.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <cstring>
#include <fstream>
#include <algorithm>
#include <random>

void print_usage() {
    std::cout << "USAGE\n";
    std::cout << "\t./my_torch_analyzer [--predict | --train [--save SAVEFILE]] LOADFILE CHESSFILE\n\n";
    std::cout << "DESCRIPTION\n";
    std::cout << "\t--train\tLaunch the neural network in training mode.\n";
    std::cout << "\t--predict\tLaunch the neural network in prediction mode.\n";
    std::cout << "\t--save\tSave neural network into SAVEFILE. Only works in train mode.\n";
    std::cout << "\tLOADFILE\tFile containing an artificial neural network\n";
    std::cout << "\tCHESSFILE\tFile containing chessboards\n";
}

// Helper to parse a line from the dataset
// Returns true if successful, false if EOF or empty
bool parse_line(const std::string& line, Matrix& input, Matrix& target) {
    if (line.empty()) return false;

    // 1. Parse Input (FEN)
    // Parser::parseFEN stops at the first space, which is exactly what we want
    // since FEN's first field is the board state.
    input = Parser::parseFEN(line);

    // 2. Parse Target (Label)
    // We need to find "Checkmate", "Check", or "Nothing" in the line
    // Target format: [Nothing, Check, Checkmate]
    target = Matrix(1, 3, 0.0);
    
    if (line.find("Checkmate") != std::string::npos) {
        target.at(0, 2) = 1.0;
    } else if (line.find("Check") != std::string::npos) {
        target.at(0, 1) = 1.0;
    } else {
        // Assume Nothing
        target.at(0, 0) = 1.0;
    }
    return true;
}

std::string get_label(int index) {
    switch (index) {
        case 0: return "Nothing";
        case 1: return "Check";
        case 2: return "Checkmate";
        default: return "Unknown";
    }
}

int main(int argc, char **argv) {
    try {
        if (argc < 2) {
            print_usage();
            return 84;
        }

        if (strcmp(argv[1], "--help") == 0) {
            print_usage();
            return 0;
        }

        bool train_mode = false;
        bool predict_mode = false;
        std::string save_file = "";
        std::string load_file = "";
        std::string chess_file = "";

        for (int i = 1; i < argc; ++i) {
            std::string arg = argv[i];
            if (arg == "--train") {
                train_mode = true;
            } else if (arg == "--predict") {
                predict_mode = true;
            } else if (arg == "--save") {
                if (i + 1 < argc) {
                    save_file = argv[++i];
                } else {
                    throw std::runtime_error("Error: --save requires a filename");
                }
            } else {
                if (load_file.empty()) {
                    load_file = arg;
                } else if (chess_file.empty()) {
                    chess_file = arg;
                }
            }
        }

        if (train_mode && predict_mode) {
            throw std::runtime_error("Error: Cannot run in both train and predict mode");
        }
        if (!train_mode && !predict_mode) {
             // Default to predict if not specified, or error?
             // Let's assume predict mode if not specified but files are present
             predict_mode = true;
        }
        if (load_file.empty() || chess_file.empty()) {
             throw std::runtime_error("Error: Missing LOADFILE or CHESSFILE");
        }

        // 1. Load Network
        Network net;
        net.load(load_file);

        // 2. Open Chess File
        std::ifstream file(chess_file);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open chess file: " + chess_file);
        }

        std::vector<Matrix> inputs;
        std::vector<Matrix> targets;
        std::string line;

        // Read all data
        while (std::getline(file, line)) {
            Matrix input(1, 64);
            Matrix target(1, 3);
            if (parse_line(line, input, target)) {
                inputs.push_back(input);
                targets.push_back(target);
            }
        }
        file.close();

        if (inputs.empty()) {
            throw std::runtime_error("No valid data found in chess file");
        }

        // Dimension Check
        if (net.getOutputSize() != 3) {
             throw std::runtime_error("Network output size mismatch. Expected 3, got " + std::to_string(net.getOutputSize()));
        }

        // 3. Execute Mode
        if (train_mode) {
            // Shuffle Data
            std::vector<size_t> indices(inputs.size());
            for (size_t i = 0; i < inputs.size(); ++i) indices[i] = i;
            
            std::random_device rd;
            std::mt19937 g(rd());
            std::shuffle(indices.begin(), indices.end(), g);
            
            std::vector<Matrix> shuffled_inputs;
            std::vector<Matrix> shuffled_targets;
            shuffled_inputs.reserve(inputs.size());
            shuffled_targets.reserve(inputs.size());
            
            for (size_t i : indices) {
                shuffled_inputs.push_back(inputs[i]);
                shuffled_targets.push_back(targets[i]);
            }

            std::cout << "Training on " << inputs.size() << " samples..." << std::endl;
            // Hyperparameters
            int epochs = 200; // Can be increased
            double alpha = 0.005; // Learning rate

            net.train(shuffled_inputs, shuffled_targets, epochs, alpha);

            if (!save_file.empty()) {
                net.save(save_file);
            } else {
                net.save(load_file); // Overwrite if no save file specified? Or save to default?
                // The subject says: "Otherwise, it will be saved in the original LOADFILE."
            }
        } else {
            // Predict Mode
            for (size_t i = 0; i < inputs.size(); ++i) {
                int result = net.predict(inputs[i]);
                std::cout << get_label(result) << std::endl;
            }
        }

        return 0;
    } catch (const std::exception& e) {
        std::cerr << e.what() << "\n";
        return 84;
    } catch (...) {
        std::cerr << "Unknown error occurred\n";
        return 84;
    }
}
