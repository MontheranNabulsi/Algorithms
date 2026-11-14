/*
 * Problem 08 - Neural Network with Backpropagation: learning XOR
 *
 * A single perceptron cannot learn XOR because XOR is not linearly
 * separable. Build a small multilayer perceptron (2 inputs -> H hidden
 * sigmoid neurons -> 1 sigmoid output), train it with gradient descent
 * and backpropagation, and show that it learns XOR.
 *
 * Forward pass:
 *   h_j = sigmoid( sum_i x_i * W1[i][j] + b1[j] )
 *   y   = sigmoid( sum_j h_j * W2[j]    + b2    )
 *
 * Loss: mean squared error  L = 1/2 * (y - t)^2
 *
 * Backward pass (chain rule, sigmoid'(z) = s * (1 - s)):
 *   delta_out    = (y - t) * y * (1 - y)
 *   delta_hid[j] = delta_out * W2[j] * h_j * (1 - h_j)
 *   W2[j]   -= lr * delta_out    * h_j
 *   W1[i][j]-= lr * delta_hid[j] * x_i
 *
 * Build: gcc -Wall -O2 solution.c -o solution -lm
 */
#include <stdio.h>
#include <math.h>

#define IN      2
#define HID     4
#define EPOCHS  20000
#define LR      0.5

/* small deterministic PRNG so results are identical on every platform */
static unsigned int seed = 42;
static double rand_weight(void)
{
    seed = seed * 1103515245u + 12345u;
    return ((seed >> 16) & 0x7FFF) / 32767.0 * 2.0 - 1.0;   /* [-1, 1] */
}

static double sigmoid(double z) { return 1.0 / (1.0 + exp(-z)); }

int main(void)
{
    const double X[4][IN] = {{0,0},{0,1},{1,0},{1,1}};
    const double T[4]     = { 0,    1,    1,    0  };

    double W1[IN][HID], b1[HID], W2[HID], b2;

    for (int i = 0; i < IN; i++)
        for (int j = 0; j < HID; j++) W1[i][j] = rand_weight();
    for (int j = 0; j < HID; j++) { b1[j] = rand_weight(); W2[j] = rand_weight(); }
    b2 = rand_weight();

    double h[HID];

    for (int epoch = 1; epoch <= EPOCHS; epoch++) {
        double loss = 0.0;

        for (int s = 0; s < 4; s++) {
            /* ---- forward ---- */
            for (int j = 0; j < HID; j++) {
                double z = b1[j];
                for (int i = 0; i < IN; i++) z += X[s][i] * W1[i][j];
                h[j] = sigmoid(z);
            }
            double z = b2;
            for (int j = 0; j < HID; j++) z += h[j] * W2[j];
            double y = sigmoid(z);

            double err = y - T[s];
            loss += 0.5 * err * err;

            /* ---- backward ---- */
            double d_out = err * y * (1.0 - y);
            double d_hid[HID];
            for (int j = 0; j < HID; j++)
                d_hid[j] = d_out * W2[j] * h[j] * (1.0 - h[j]);

            /* ---- update (stochastic gradient descent) ---- */
            for (int j = 0; j < HID; j++) W2[j] -= LR * d_out * h[j];
            b2 -= LR * d_out;
            for (int j = 0; j < HID; j++) {
                for (int i = 0; i < IN; i++) W1[i][j] -= LR * d_hid[j] * X[s][i];
                b1[j] -= LR * d_hid[j];
            }
        }

        if (epoch == 1 || epoch % 4000 == 0)
            printf("Epoch %5d  loss = %.6f\n", epoch, loss / 4.0);
    }

    printf("\nResults after training:\n");
    printf("  x1 x2 | target | output | predicted\n");
    int correct = 0;
    for (int s = 0; s < 4; s++) {
        for (int j = 0; j < HID; j++) {
            double z = b1[j];
            for (int i = 0; i < IN; i++) z += X[s][i] * W1[i][j];
            h[j] = sigmoid(z);
        }
        double z = b2;
        for (int j = 0; j < HID; j++) z += h[j] * W2[j];
        double y = sigmoid(z);
        int pred = y >= 0.5;
        if (pred == (int)T[s]) correct++;
        printf("   %d  %d |   %d    | %.4f |     %d\n",
               (int)X[s][0], (int)X[s][1], (int)T[s], y, pred);
    }
    printf("\nAccuracy: %d/4\n", correct);
    return 0;
}
