#include <iostream>
#include <string>
#include <vector>
#include <cstring>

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

        // Basic argument parsing skeleton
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
            // Default behavior if not specified? Or error? 
            // The usage implies one is required, but let's assume predict if not specified or handle error.
            // For now, let's just print what we found.
        }

        std::cout << "Mode: " << (train_mode ? "Train" : "Predict") << "\n";
        std::cout << "Load File: " << load_file << "\n";
        std::cout << "Chess File: " << chess_file << "\n";
        if (!save_file.empty()) {
            std::cout << "Save File: " << save_file << "\n";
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
