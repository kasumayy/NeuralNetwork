# NeuralNetwork
A neural network implementation built in c++ without using any external libraries.
the neural network is a feedforward neural network using backpropagation, where the calculations are made using my own math functions for linear algebra where i implemented mostly what i needed.

## How to use
run main.cpp in release mode or otherwise it'll take forever to run, the MNIST dataset is already included in src/mnist/

# example
<img width="1154" height="478" alt="image" src="https://github.com/user-attachments/assets/88ffd71d-6fa3-49a3-88e5-9051e335bd5a" />

### performance
- approximately 5 minutes runtime on release mode (3 epochs)
- 94.27% accuracy achieved on mnist

## The network
- input layer: 784 neurons, one for each pixel of a 28 × 28 MNIST image (scaled to [0, 1])
- hidden layer: 64 neurons with sigmoid activation
- output layer: 10 neurons with sigmoid activation, one for each digit

the weights start as random values between -1 and 1 and the biases start at 0. each label is turned into a one-hot vector, and the predicted digit is the output neuron with the highest value.

## The maths
**forward pass:** each layer takes the output of the previous layer x and computes

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://latex.codecogs.com/svg.image?%5Ccolor%7Bwhite%7Dz%20%3D%20W%5E%5Ctop%20x%20%2B%20b%2C%20%5Cqquad%20a%20%3D%20%5Csigma%28z%29%2C%20%5Cqquad%20%5Csigma%28z%29%20%3D%20%5Cfrac%7B1%7D%7B1%20%2B%20e%5E%7B-z%7D%7D">
  <img alt="z = W transpose x + b, a = sigma(z), sigma(z) = 1 / (1 + e^-z)" src="https://latex.codecogs.com/svg.image?z%20%3D%20W%5E%5Ctop%20x%20%2B%20b%2C%20%5Cqquad%20a%20%3D%20%5Csigma%28z%29%2C%20%5Cqquad%20%5Csigma%28z%29%20%3D%20%5Cfrac%7B1%7D%7B1%20%2B%20e%5E%7B-z%7D%7D">
</picture>
</p>

**loss:** the squared error between the output and the target

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://latex.codecogs.com/svg.image?%5Ccolor%7Bwhite%7DL%20%3D%20%5Ctfrac%7B1%7D%7B2%7D%5C%2C%5ClVert%20a_%7B%5Ctext%7Bout%7D%7D%20-%20y%20%5CrVert%5E2">
  <img alt="L = 1/2 ||a_out - y||^2" src="https://latex.codecogs.com/svg.image?L%20%3D%20%5Ctfrac%7B1%7D%7B2%7D%5C%2C%5ClVert%20a_%7B%5Ctext%7Bout%7D%7D%20-%20y%20%5CrVert%5E2">
</picture>
</p>

**backpropagation:** the error of the output layer is

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://latex.codecogs.com/svg.image?%5Ccolor%7Bwhite%7D%5Cdelta_%7B%5Ctext%7Bout%7D%7D%20%3D%20%28a_%7B%5Ctext%7Bout%7D%7D%20-%20y%29%20%5Codot%20%5Csigma%27%28z_%7B%5Ctext%7Bout%7D%7D%29">
  <img alt="delta_out = (a_out - y) elementwise-times sigma'(z_out)" src="https://latex.codecogs.com/svg.image?%5Cdelta_%7B%5Ctext%7Bout%7D%7D%20%3D%20%28a_%7B%5Ctext%7Bout%7D%7D%20-%20y%29%20%5Codot%20%5Csigma%27%28z_%7B%5Ctext%7Bout%7D%7D%29">
</picture>
</p>

and it is passed back through the hidden layers with

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://latex.codecogs.com/svg.image?%5Ccolor%7Bwhite%7D%5Cdelta_%5Cell%20%3D%20%5Cleft%28W_%7B%5Cell%2B1%7D%5C%2C%20%5Cdelta_%7B%5Cell%2B1%7D%5Cright%29%20%5Codot%20%5Csigma%27%28z_%5Cell%29">
  <img alt="delta_l = (W_(l+1) delta_(l+1)) elementwise-times sigma'(z_l)" src="https://latex.codecogs.com/svg.image?%5Cdelta_%5Cell%20%3D%20%5Cleft%28W_%7B%5Cell%2B1%7D%5C%2C%20%5Cdelta_%7B%5Cell%2B1%7D%5Cright%29%20%5Codot%20%5Csigma%27%28z_%5Cell%29">
</picture>
</p>

where ⊙ is the element-wise product and σ′(z) = σ(z)(1 − σ(z)).

**update:** once every layer has its error, the weights and biases are updated with stochastic gradient descent, one image at a time, with a learning rate η = 0.1

<p align="center">
<picture>
  <source media="(prefers-color-scheme: dark)" srcset="https://latex.codecogs.com/svg.image?%5Ccolor%7Bwhite%7DW_%5Cell%20%5Cleftarrow%20W_%5Cell%20-%20%5Ceta%5C%2C%20a_%7B%5Cell-1%7D%5C%2C%20%5Cdelta_%5Cell%5E%5Ctop%2C%20%5Cqquad%20b_%5Cell%20%5Cleftarrow%20b_%5Cell%20-%20%5Ceta%5C%2C%20%5Cdelta_%5Cell">
  <img alt="W_l <- W_l - eta a_(l-1) delta_l transpose, b_l <- b_l - eta delta_l" src="https://latex.codecogs.com/svg.image?W_%5Cell%20%5Cleftarrow%20W_%5Cell%20-%20%5Ceta%5C%2C%20a_%7B%5Cell-1%7D%5C%2C%20%5Cdelta_%5Cell%5E%5Ctop%2C%20%5Cqquad%20b_%5Cell%20%5Cleftarrow%20b_%5Cell%20-%20%5Ceta%5C%2C%20%5Cdelta_%5Cell">
</picture>
</p>

## Code structure
```
NeuralNetwork/src/
├── main.cpp            loads MNIST, builds the network, trains and tests it
├── maths.h             my Vector and Matrix types and the linear algebra functions
├── layer.h             a fully connected layer: forward pass and weight update
├── neuralNetwork.h     forward pass, backpropagation, training and testing
├── backpropagation.h   sigmoid, its derivative, the loss and its gradient
├── readFiles.h         reads the MNIST binary files
└── mnist/              the MNIST training and test sets
```

# Features planning to add
- [ ] Faster maths: compute $W^\top x$ directly instead of building the transposed matrix, store matrices in one contiguous array, and use vectorisation and multithreading
- [ ] Mini-batch training
- [ ] A softmax output with cross-entropy loss
- [ ] GPU acceleration
- [ ] saving and loading the trained models
- [ ] improve the math functions using vectorisation (parallelism)
