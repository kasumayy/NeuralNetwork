# NeuralNetwork
A neural network implementation built in c++ without using any external libraries.
the neural network is a feedforward neural network using backpropagation, where the calculations are made using my own math functions for linear algebra where i implemented mostly what i needed.

## How to use
run main.cpp in release mode or otherwise it'll take forever to run, the MNIST dataset is already included in src/mnist/

# example
<img width="1154" height="478" alt="image" src="https://github.com/user-attachments/assets/88ffd71d-6fa3-49a3-88e5-9051e335bd5a" />

### perfomance
- approximately 5 minutes runtime on release mode (3 epochs)
- 94.27% accuracy achieved on mnist

# Features planning to add
- [ ] GPU acceleration
- [ ] saving and loading the trained models
- [ ] improve the math functions using vectorisation (parallelism)
