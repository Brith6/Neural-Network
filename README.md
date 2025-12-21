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

```bash
make
```

This will generate two executables:
- `my_torch_analyzer` - The main training/prediction tool
- `my_torch_generator` - The network topology generator

## Dataset Generation

The project includes Python scripts to generate large-scale training and testing datasets:

### Generating Training Data
```bash
python3 generate_dataset.py
```

This script generates three types of chess positions in FEN format:
- **Checkmate positions** → `dataset/checkmate/`
- **Check positions** → `dataset/check/`
- **Normal positions** → `dataset/nothing/`

Each category contains datasets of varying complexity:
- `10_pieces.txt` - Endgame positions (10-15 pieces)
- `20_pieces.txt` - Middlegame positions (16-25 pieces)
- `many_pieces.txt` - Complex positions (26-32 pieces)

The datasets are designed to prevent overfitting by providing diverse board states and balanced class distribution.

**Data Splitting Strategy:** All datasets are split using an 80/20 ratio (80% training, 20% validation) to monitor the model's ability to generalize on unseen data and prevent overfitting.

### Generating Test Sets
```bash
python3 generate_test_set.py
```

Creates validation datasets to evaluate the network's generalization performance.

## Usage

### Training Mode
To train a neural network on the generated datasets:

```bash
./my_torch_analyzer --train [--save SAVEFILE] LOADFILE CHESSFILE
```

Example:
```bash
./my_torch_analyzer --train my_torch_network.nn dataset/all_positions.txt
./my_torch_analyzer --train --save trained_network.nn my_torch_network.nn dataset/all_positions.txt
```

**Note:** The training process uses data shuffling to improve convergence and prevent overfitting. The CHESSFILE must contain FEN positions with their expected labels.

### Prediction Mode
To predict the state of chess positions from a file:

```bash
./my_torch_analyzer --predict LOADFILE CHESSFILE
```

Example:
```bash
./my_torch_analyzer --predict my_torch_network.nn test_positions.txt
```

The network will output one of three predictions:
- `Check`
- `Checkmate`
- `Nothing`

## Dataset Structure

Each dataset file follows this format:
```
<FEN_notation> <label>
```

Where:
- `<FEN_notation>` is the Forsyth–Edwards Notation string
- `<label>` is one of: `check`, `checkmate`, or `nothing`

Example:
```
rnbqkbnr/pppp1ppp/8/4p3/4P3/8/PPPP1PPP/RNBQKBNR nothing
r1bqkb1r/pppp1ppp/2n2n2/4p2Q/2B1P3/8/PPPP1PPP/RNB1K1NR checkmate
```

The parser converts each FEN string into a 64-dimensional input vector representing the chessboard state.

## Results & Benchmarks

The neural network was trained on **15,000+ chess positions** with the following architecture:
- Input Layer: 64 neurons (8×8 chessboard)
- Hidden Layers: 128 → 64 neurons
- Output Layer: 3 neurons (Check, Checkmate, Nothing)

### Performance Metrics
- **Convergence:** Error rate decreases consistently over epochs
- **Accuracy:** High classification rate on validation sets
- **Generalization:** Successfully predicts unseen positions

The training curves and detailed benchmarks demonstrate effective learning through gradient descent and backpropagation.

## Authors & Contributions

This project was developed as a collaborative effort:
- **Core Engine:** Neural network library (Matrix, Layer, Network)
- **Application Logic:** Chess parser and training workflow
- **Tools & Build System:** Generator and Makefile
- **Data Engineering:** Dataset generation, testing, and validation

---

**Technologies:** C++17, Python 3, GNU Make
