# My_Torch - Chessboard Analyzer

This project implements a generic neural network library in C++ (from scratch) to analyze chess game states.

The main goal of this project is to analyze chessboards given in Forsyth–Edwards Notation (FEN) and predict the game state:
 - **Check**
 - **Checkmate**
 - **Nothing**

## Project Structure
The project is divided into three main components:

1.  **The Core Engine (Lib):** A generic library handling Matrix calculus, Backpropagation, and Layer management (including He/Xavier weight initialization).
2.  **The Analyzer (App):** The main executable (`my_torch_analyzer`) to train the network or predict outcomes based on input datasets.
3.  **The Generator:** A tool (`my_torch_generator`) to create neural networks from configuration files without recompiling.

## Build
To compile the project, simply run:

# ```bash
make
