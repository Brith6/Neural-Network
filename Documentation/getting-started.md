# Getting Started

## Prerequisites

- GCC/G++ Compiler
- Make
- Standard C++ Libraries

## Installation

Clone the repository:

```bash
git clone https://github.com/EpitechPGE3-2025/G-CNA-500-COT-5-1-neuralnetwork-32.git
cd G-CNA-500-COT-5-1-neuralnetwork-32
```

## Compilation

Use the provided Makefile to compile the project:

```bash
make
```

This will generate the following executables:
- `my_torch_generator`: For creating neural network configurations.
- `my_torch_analyzer`: For training and predicting.

## Basic Usage

### 1. Generate a Network

```bash
./my_torch_generator config.txt
```

### 2. Train the Network

```bash
./my_torch_analyzer --train network.nn training_data.txt
```

### 3. Predict

```bash
./my_torch_analyzer --predict network.nn
```
