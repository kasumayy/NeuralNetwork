#pragma once

#include <cmath>
#include "maths.h"

namespace functions {

	maths::Vector sigmoid(const maths::Vector& v) {
		
		maths::Vector neg = maths::negate(v);
		maths::Vector ex = maths::exp(neg);
		maths::Vector add = maths::scalar_add(1.0, ex); // 
		return maths::scalar_div(1.0, add); // 1 / (1 + exp(-v))
	}

	maths::Vector sigmoid_derivative(const maths::Vector& v) {
		maths::Vector sig = sigmoid(v);
		return maths::cwiseProduct(sig, maths::scalar_sub(1.0, sig));
	}

	double error_function(const maths::Vector& output, const maths::Vector& target) {

		maths::Vector subt = maths::subtract(output, target);
		return 0.5 * maths::squared_norm(subt);
	}

	maths::Vector error_function_derivative(const maths::Vector& output, const maths::Vector& target) {
		return maths::subtract(output, target);
	}
}