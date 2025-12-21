# Architecture

## Overview
This section describes the internal architecture of the MyTorch library.

## Core Components

### Matrix
The `Matrix` class handles all linear algebra operations required for the neural network, including multiplication, addition, and transposition.

### Layer
The `Layer` class represents a single layer in the neural network. It contains:
- Weights matrix
- Biases
- Activation functions

### Network
The `Network` class manages the collection of layers and orchestrates the forward and backward propagation passes.
