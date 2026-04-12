#pragma once

#include <vector>
#include <iostream>
#include <algorithm>
#include <cmath>

namespace maths {

	// Types
	struct Vector {
		std::vector<double> data;
	};

	struct Matrix {
		std::vector<std::vector<double>> data;
	};

	// Core operations
	Matrix transpose(const Matrix& m) {
		size_t rows = m.data.size();
		size_t cols = m.data[0].size();

		Matrix result;
		result.data.resize(cols);

		for (size_t i = 0; i < cols; i++) {
			for (size_t j = 0; j < rows; j++) {
				result.data[i].push_back(m.data[j][i]);
			}
		}
		return result;
	}

	Vector multiply(const Matrix& m, const Vector& v) { // matrix vector product
		Vector result;
		size_t rows = m.data.size();
		size_t cols = m.data[0].size();
		result.data.resize(rows);

		for (size_t i = 0; i < rows; i++) {
			double sum = 0.0;
			for (size_t j = 0; j < cols; j++) {
				sum += v.data[j] * m.data[i][j];
			}
			result.data[i] = sum;
		}
		return result;
	}

	Matrix outer_product(const Vector& Rows, const Vector& Columns) {

		size_t rows = Rows.data.size();
		size_t cols = Columns.data.size();

		Matrix result;
		result.data.resize(rows);

		for (size_t i = 0; i < rows; i++) {
			for (size_t j = 0; j < cols; j++) {
				result.data[i].push_back(Rows.data[i] * Columns.data[j]);
			}
		}
		return result;
	}

	Vector cwiseProduct(const Vector& a, const Vector& b) { 
		// Component-wise product (or element-wise multiplication)
		// for the neural network i'm making i dont think i need a matrix version olnly the vector one should suffice

		if (a.data.size() != b.data.size()) throw std::invalid_argument("vectors are not of the same size");
		
		size_t s = a.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(a.data[i] * b.data[i]);
		}
		return result;
	}

	// Element-wise vector
	Vector add(const Vector& a, const Vector& b) {
		
		if (a.data.size() != b.data.size()) throw std::invalid_argument("vectors are not of the same size");

		size_t s = a.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(a.data[i] + b.data[i]);
		}
		return result;
	}

	Vector subtract(const Vector& a, const Vector& b) {

		if (a.data.size() != b.data.size()) throw std::invalid_argument("vectors are not of the same size");

		size_t s = a.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(a.data[i] - b.data[i]);
		}
		return result;
	}

	Vector scale(const Vector& v, double scale) {
		
		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(v.data[i] * scale);
		}
		return result;
	}

	Vector negate(const Vector& v) {

		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(-(v.data[i]));
		}
		return result;
	}

	Vector exp(const Vector& v) {
		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(std::exp(v.data[i]));
		}
		return result;
	}

	// Element-wise matrix
	Matrix subtract(const Matrix& a, const Matrix& b) {
		if (a.data.size() != b.data.size() || a.data[0].size() != b.data[0].size()) throw std::invalid_argument("matrices are not of the same dimensions");

		size_t rows = a.data.size();
		size_t cols = a.data[0].size();
		Matrix result;
		result.data.resize(rows);

		for (size_t i = 0; i < rows; i++) {
			for (size_t j = 0; j < cols; j++) {
				result.data[i].push_back(a.data[i][j] - b.data[i][j]);
			}
		}
		return result;
	}

	Matrix scale(const Matrix& m, double scale) {
		
		size_t rows = m.data.size();
		size_t cols = m.data[0].size();
		Matrix result;
		result.data.resize(rows);

		for (size_t i = 0; i < rows; i++) {
			for (size_t j = 0; j < cols; j++) {
				result.data[i].push_back(m.data[i][j] * scale);
			}
		}
		return result;
	}

	// Scalar-vector
	Vector scalar_add(double scale, const Vector& v) {
		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(scale + v.data[i]);
		}
		return result;
	}

	Vector scalar_div(double scale, const Vector& v) {
		
		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(scale / v.data[i]);
		}
		return result;
	}

	Vector scalar_sub(double scale, const Vector& v) {
		size_t s = v.data.size();
		Vector result;

		for (size_t i = 0; i < s; i++) {
			result.data.push_back(scale - v.data[i]);
		}
		return result;
	}

	// Initialization
	Matrix random_matrix(int rows, int cols) {
		Matrix result;
		result.data.resize(rows);

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				double val = (double)rand() / RAND_MAX * 2.0 - 1.0; // the range will be between [-1 , 1]
				result.data[i].push_back(val);
			}
		}
		return result;
	}

	Vector zero_vector(int size) {
		
		Vector result;
		result.data = std::vector<double>(size, 0.0);
		return result;
	}

	// Utilities
	double squared_norm(const Vector& v) {
		size_t s = v.data.size();
		double sum = 0;

		for (size_t i = 0; i < s; i++) {
			sum += std::pow(v.data[i],2);
		}
		return sum;
	}

	int argmax(const Vector& v) {
		auto max = std::max_element(v.data.begin(), v.data.end());
		return (int)std::distance(v.data.begin(), max);
	}

}