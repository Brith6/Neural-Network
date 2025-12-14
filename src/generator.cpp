#include "Network.hpp"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>

void print_usage() {
    std::cout << "USAGE\n";
    std::cout << "\t./my_torch_generator config_file_1 nb_1 [config_file_2 nb_2 ...]\n\n";
    std::cout << "DESCRIPTION\n";
    std::cout << "\tconfig_file_i\tConfiguration file containing description of a neural network we want to generate.\n";
    std::cout << "\tnb_i\t\tNumber of neural networks to generate based on the configuration file.\n";
}

// Helper to read config file
// Format expected: Space separated integers representing layer sizes
// Example: 64 32 16 1
std::vector<int> read_config(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open config file: " + filename);
    }
    
    std::vector<int> topology;
    int size;
    while (file >> size) {
        topology.push_back(size);
    }
    return topology;
}

int main(int argc, char **argv) {
    if (argc < 3 || (argc - 1) % 2 != 0) {
        print_usage();
        return 84;
    }

    try {
        for (int i = 1; i < argc; i += 2) {
            std::string config_file = argv[i];
            int count = std::stoi(argv[i+1]);
            
            std::vector<int> topology = read_config(config_file);
            if (topology.size() < 2) {
                throw std::runtime_error("Invalid topology in " + config_file + ": Must have at least input and output layers");
            }

            for (int n = 0; n < count; ++n) {
                Network net;
                
                // Build network from topology
                for (size_t j = 0; j < topology.size() - 1; ++j) {
                    // Last layer usually uses Sigmoid (for probability) or Softmax
                    // Hidden layers use ReLU usually
                    // For this project:
                    // Output layer (last one): Sigmoid (if binary/multi-label) or Softmax.
                    // Hidden layers: Sigmoid or ReLU.
                    // Let's default to ReLU for hidden, Sigmoid for output.
                    
                    ActivationType act = (j == topology.size() - 2) ? ActivationType::SIGMOID : ActivationType::RELU;
                    net.addLayer(Layer(topology[j], topology[j+1], act));
                }

                // Generate filename: config_file_name_N.nn
                // Remove extension from config file if present
                std::string base_name = config_file;
                size_t lastindex = base_name.find_last_of("."); 
                if (lastindex != std::string::npos) { 
                    base_name = base_name.substr(0, lastindex); 
                }
                
                std::string out_filename = base_name + "_" + std::to_string(n+1) + ".nn";
                net.save(out_filename);
            }
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 84;
    }

    return 0;
}
