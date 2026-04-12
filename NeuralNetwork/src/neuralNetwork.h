#pragma once

#include "maths.h"
#include "layer.h"
#include "backpropagation.h"

class neuralNetwork{
	std::vector<layer> layers;
	
public:
	neuralNetwork(std::vector<layer> layers) : layers(layers) {}

	void forward(maths::Vector& v) {
		layers[0].forward(v);
		
		for (size_t i = 1; i < layers.size(); i++) {
			layers[i].forward(layers[i - 1].get_neurons_values_activate());
		}
	}

	maths::Vector get_output() {
		return layers.back().get_neurons_values_activate();
	}

	void backward(maths::Vector& input, maths::Vector& target_output, double learning_rate) {

		maths::Vector output_err = functions::error_function_derivative(get_output(), target_output);
		maths::Vector output_derivative = layers.back().derivative_of_activation_funciton();
		maths::Vector output_delta = maths::cwiseProduct(output_err, output_derivative);
		layers.back().set_delta(output_delta);

		for (int i = layers.size() - 2; i >= 0; i--) {
			maths::Matrix next_weights = layers[i + 1].get_weights();
			maths::Vector next_delta = layers[i + 1].get_delta();

			maths::Vector hidden_error = maths::multiply(next_weights, next_delta);
			maths::Vector hidden_derivative = layers[i].derivative_of_activation_funciton();
			maths::Vector hidden_delta = maths::cwiseProduct(hidden_error, hidden_derivative);
			layers[i].set_delta(hidden_delta);
		}

		for (size_t i = 0; i < layers.size(); i++) {
			
			maths::Vector input_;

			if (i == 0) input_ = input;
			else input_ = layers[i - 1].get_neurons_values_activate();
			
			layers[i].update_weights(input_, learning_rate);
		}
	}

	void train(const std::vector<maths::Vector>& inputs, const std::vector<maths::Vector>& target_outputs, double learning_rate, int epochs) {


		for (int epoch = 0; epoch < epochs; epoch++) {
			double epoch_loss = 0.0;

			for (size_t i = 0; i < inputs.size(); i++) {
				maths::Vector input = inputs[i];
				maths::Vector target_output = target_outputs[i];

				forward(input);

				maths::Vector output = get_output();
				double loss = functions::error_function(output, target_output);
				epoch_loss += loss;

				backward(input, target_output, learning_rate);

			}
			epoch_loss /= inputs.size();
			std::cout << "loss: " << epoch_loss << std::endl;
		}
	}

	void test(const std::vector<maths::Vector>& inputs, const std::vector<maths::Vector>& target_outputs) {
		
		int correct_predicitons = 0;

		for (size_t i = 0; i < inputs.size(); i++) {
			maths::Vector input = inputs[i];
			maths::Vector target_output = target_outputs[i];

			forward(input);

			maths::Vector output = get_output();


			int predicted_index = maths::argmax(output);
			int target_index = maths::argmax(target_output);

			if (predicted_index == target_index) {
				correct_predicitons++;
			}
		}

		double accuracy = static_cast<double>(correct_predicitons) / inputs.size();
		std::cout << "Test accuracy: " << accuracy << std::endl;
	}
};
