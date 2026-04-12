#pragma once
#include <algorithm>
#include <iostream>
#include "maths.h"

class layer {
	maths::Matrix weights;
	maths::Vector biases;
	maths::Vector neuron_values;
	maths::Vector neuron_values_activate;
	maths::Vector(*activation_function)(const maths::Vector&);
	maths::Vector(*activation_function_derivative)(const maths::Vector&);

	maths::Vector delta;

public:
	layer(int neuron_size, int neurons, maths::Vector(*activation_function)(const maths::Vector&), maths::Vector(*activation_function_derivative)(const maths::Vector&))
		: activation_function(activation_function), activation_function_derivative(activation_function_derivative) {
		weights = maths::random_matrix(neuron_size, neurons);
		biases = maths::zero_vector(neurons);
	}

	void forward(const maths::Vector& v) {
		maths::Vector y = maths::add(maths::multiply(maths::transpose(weights), v), biases);
		neuron_values = y;
		neuron_values_activate = activation_function(y);
	}

	void set_delta(const maths::Vector& delta) { this->delta = delta; }

	void update_weights(const maths::Vector& input, double learning_rate) {

		maths::Matrix gradient = maths::outer_product(input, delta);
		maths::Matrix scaled = maths::scale(gradient, learning_rate);
		weights = maths::subtract(weights, scaled);
		biases = maths::subtract(biases, maths::scale(delta, learning_rate));
	}

	maths::Vector get_neurons_values_activate() { return neuron_values_activate; }
	maths::Vector get_delta() { return delta; }
	maths::Matrix get_weights() { return weights; }
	maths::Vector derivative_of_activation_funciton() { return activation_function_derivative(neuron_values); }

};