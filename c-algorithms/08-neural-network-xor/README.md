# 08 · Neural Network with Backpropagation (XOR)

**Category:** Artificial Intelligence · Neural Networks / Deep Learning

## Question

A single perceptron cannot learn XOR because XOR is **not linearly separable**. Build a small multilayer perceptron (2 inputs → 4 hidden sigmoid neurons → 1 sigmoid output), train it from scratch with **gradient descent and backpropagation**, and show it learns XOR.

## Example

```
x1 x2 | target | output
 0  0 |   0    | 0.0065
 0  1 |   1    | 0.9903
 1  0 |   1    | 0.9909
 1  1 |   0    | 0.0114
Accuracy: 4/4
```

## Approach

- **Forward:** `h = σ(x·W1 + b1)`, `y = σ(h·W2 + b2)`
- **Loss:** `L = ½(y − t)²`
- **Backward (chain rule, σ'(z) = σ(1−σ)):**
  `δ_out = (y − t)·y·(1 − y)`, `δ_hid[j] = δ_out·W2[j]·h[j]·(1 − h[j])`
- **Update:** `W ← W − lr · δ · input`

A fixed-seed random generator makes training reproducible on every machine.

## Complexity

- **Time:** O(epochs · samples · IN · HID)
- **Space:** O(IN · HID)

## Run

```bash
gcc -Wall -O2 solution.c -o solution -lm
./solution
```
