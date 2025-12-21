# Understanding Neural Networks

This project implements a **Multi-Layer Perceptron (MLP)** from scratch. To understand how `my_torch` works, it's essential to grasp the fundamental concepts of artificial neurons and how they learn.

## What is an Artificial Neuron?

An artificial neuron is a mathematical function that mimics the behavior of a biological neuron. It takes multiple inputs, processes them, and produces a single output.

```mermaid
graph LR
    I1(Input 1) -->|Weight w1| N(Neuron)
    I2(Input 2) -->|Weight w2| N
    I3(Input 3) -->|Weight w3| N
    
    subgraph N [Neuron Processing]
        direction TB
        Sum(Weighted Sum + Bias)
        Act(Activation Function)
        Sum --> Act
    end
    
    N --> O(Output)
```

### The Math Behind It
For a single neuron:
1.  **Weighted Sum**: Each input $x_i$ is multiplied by a weight $w_i$. We sum these up and add a **bias** $b$.
    $$ z = \sum (x_i \cdot w_i) + b $$
2.  **Activation**: The result $z$ is passed through an **activation function** (like Sigmoid or ReLU) to decide if the neuron should "fire" (be active).
    $$ output = \sigma(z) $$

## Network Architecture

Individual neurons are organized into **layers**.

```mermaid
graph LR
    subgraph Input Layer
        I1((Input 1))
        I2((Input 2))
        I3((Input 3))
    end

    subgraph Hidden Layer
        H1((Neuron 1))
        H2((Neuron 2))
        H3((Neuron 3))
        H4((Neuron 4))
    end

    subgraph Output Layer
        O1((Output 1))
        O2((Output 2))
    end

    I1 --> H1 & H2 & H3 & H4
    I2 --> H1 & H2 & H3 & H4
    I3 --> H1 & H2 & H3 & H4

    H1 --> O1 & O2
    H2 --> O1 & O2
    H3 --> O1 & O2
    H4 --> O1 & O2
```

1.  **Input Layer**: Receives the raw data. In our chess case, this represents the board state (FEN converted to numbers).
2.  **Hidden Layers**: Intermediate layers where the "magic" happens. The network extracts features and patterns here.
3.  **Output Layer**: The final result. For us, this tells if the board is in *Check*, *Checkmate*, or *Nothing*.

## How It Learns (Training)

Training is the process of adjusting the **weights** and **biases** to minimize errors.

1.  **Forward Pass**: Data flows from Input -> Output. The network makes a guess.
2.  **Loss Calculation**: We compare the guess with the actual answer (Ground Truth). The difference is the **Error** (or Loss).
3.  **Backward Pass (Backpropagation)**: We calculate the gradient of the error with respect to each weight. We move backwards from Output -> Input.
4.  **Update**: We adjust the weights slightly in the opposite direction of the gradient to reduce the error next time.

## Application to Chess

In `my_torch`, we translate a chess board into a format the network understands.

```mermaid
flowchart LR
    FEN["FEN String\n'rnbqk...'"] --> Parser[Parser]
    Parser --> Vector["Input Vector\n[0.1, 0, 0.5, ...]"]
    Vector --> Network[Neural Network]
    Network --> Prob["Probabilities\n[0.1, 0.8, 0.1]"]
    Prob --> Result["Result\n'Checkmate'"]
```
