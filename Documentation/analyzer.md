# Analyzer Tool

The `my_torch_analyzer` is the main engine for training and prediction.

## Modes

### Training Mode (`--train`)
Loads a network and a dataset to perform backpropagation learning.

```bash
./my_torch_analyzer --train [network_file] [dataset_file]
```

### Prediction Mode (`--predict`)
Uses a trained network to classify chess board states.

```bash
./my_torch_analyzer --predict [network_file]
```

## Input Format (FEN)
The analyzer expects chess positions in Forsyth-Edwards Notation (FEN).
