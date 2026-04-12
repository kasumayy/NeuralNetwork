#include "layer.h"
#include "neuralNetwork.h"
#include "maths.h"
#include "readFiles.h"
#include "backpropagation.h"
#include <ctime>

const std::string mnist_train_data = "C:/Users/rummy/Documents/GitHub/NeuralNetwork/NeuralNetwork/src/mnist/train-images.idx3-ubyte";
const std::string mnist_train_label = "C:/Users/rummy/Documents/GitHub/NeuralNetwork/NeuralNetwork/src/mnist/train-labels.idx1-ubyte";

const std::string mnist_test_data = "C:/Users/rummy/Documents/GitHub/NeuralNetwork/NeuralNetwork/src/mnist/t10k-images.idx3-ubyte";
const std::string mnist_test_label = "C:/Users/rummy/Documents/GitHub/NeuralNetwork/NeuralNetwork/src/mnist/t10k-labels.idx1-ubyte";

typedef maths::Vector mVector;
typedef maths::Matrix matrix;

int main() {
	srand((unsigned int)time(0));

	std::vector<mVector> train_dataset;
	std::vector<mVector> label_train_dataset;

	std::vector<mVector> test_dataset;
	std::vector<mVector> label_test_dataset;

	read_mnist_train_data(mnist_train_data, train_dataset);
	read_mnist_train_label(mnist_train_label, label_train_dataset);

	read_mnist_test_data(mnist_test_data, test_dataset);
	read_mnist_test_label(mnist_test_label, label_test_dataset);

	layer hidden_layer(784, 64, functions::sigmoid, functions::sigmoid_derivative);
	layer output_layer(64, 10, functions::sigmoid, functions::sigmoid_derivative);

	neuralNetwork neural_network({ hidden_layer, output_layer });

	neural_network.train(train_dataset, label_train_dataset, 0.1, 3);
	neural_network.test(test_dataset, label_test_dataset);
}