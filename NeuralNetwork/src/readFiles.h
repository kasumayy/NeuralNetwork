#pragma once

#include <iostream>
#include <fstream>
#include "maths.h"

inline uint32_t ntohl(uint32_t x) {
    return ((x >> 24) & 0xff) |
        ((x >> 8) & 0xff00) |
        ((x << 8) & 0xff0000) |
        ((x << 24) & 0xff000000);
}   // since the one in winsock wasn't working

    void read_mnist_train_data(const std::string& path,
        std::vector<maths::Vector>& data) {
        std::ifstream file(path, std::ios::binary);

        if (file.is_open()) {
            int magic_number = 0;
            int number_of_images = 0;
            int rows = 0;
            int cols = 0;

            file.read((char*)&magic_number, sizeof(magic_number));
            magic_number = ntohl(magic_number);
            file.read((char*)&number_of_images, sizeof(number_of_images));
            number_of_images = ntohl(number_of_images);
            file.read((char*)&rows, sizeof(rows));
            rows = ntohl(rows);
            file.read((char*)&cols, sizeof(cols));
            cols = ntohl(cols);

            for (int i = 0; i < number_of_images; i++) {
                maths::Vector vec = maths::zero_vector(rows * cols);
                for (int r = 0; r < rows; r++) {
                    for (int c = 0; c < cols; c++) {
                        unsigned char temp = 0;
                        file.read((char*)&temp, sizeof(temp));
                        vec.data[r * cols + c] = (double)temp / 255.0;
                    }
                }
                data.push_back(vec);
            }
        }
    }

    void read_mnist_train_label(const std::string& path,
        std::vector<maths::Vector>& data) {
        std::ifstream file(path, std::ios::binary);
        if (file.is_open()) {
            int magic_number = 0;
            int number_of_items = 0;

            file.read((char*)&magic_number, sizeof(magic_number));
            magic_number = ntohl(magic_number);
            file.read((char*)&number_of_items, sizeof(number_of_items));
            number_of_items = ntohl(number_of_items);

            for (int i = 0; i < number_of_items; i++) {
                unsigned char temp = 0;
                file.read((char*)&temp, sizeof(temp));
                maths::Vector vec = maths::zero_vector(10);
                vec.data[(int)temp] = 1.0;
                data.push_back(vec);
            }
        }
    }

    void read_mnist_test_data(const std::string& path,
        std::vector<maths::Vector>& data) {
        std::ifstream file(path, std::ios::binary);
        if (file.is_open()) {
            int magic_number = 0;
            int number_of_images = 0;
            int rows = 0;
            int cols = 0;

            file.read((char*)&magic_number, sizeof(magic_number));
            magic_number = ntohl(magic_number);
            file.read((char*)&number_of_images, sizeof(number_of_images));
            number_of_images = ntohl(number_of_images);
            file.read((char*)&rows, sizeof(rows));
            rows = ntohl(rows);
            file.read((char*)&cols, sizeof(cols));
            cols = ntohl(cols);

            for (int i = 0; i < number_of_images; i++) {
                maths::Vector vec = maths::zero_vector(rows * cols);
                for (int r = 0; r < rows; r++) {
                    for (int c = 0; c < cols; c++) {
                        unsigned char temp = 0;
                        file.read((char*)&temp, sizeof(temp));
                        vec.data[r * cols + c] = (double)temp / 255.0;
                    }
                }
                data.push_back(vec);
            }
        }
    }

    void read_mnist_test_label(const std::string& path,
        std::vector<maths::Vector>& data) {
        std::ifstream file(path, std::ios::binary);
        if (file.is_open()) {
            int magic_number = 0;
            int number_of_items = 0;

            file.read((char*)&magic_number, sizeof(magic_number));
            magic_number = ntohl(magic_number);
            file.read((char*)&number_of_items, sizeof(number_of_items));
            number_of_items = ntohl(number_of_items);

            for (int i = 0; i < number_of_items; i++) {
                unsigned char temp = 0;
                file.read((char*)&temp, sizeof(temp));
                maths::Vector vec = maths::zero_vector(10);
                vec.data[(int)temp] = 1.0;
                data.push_back(vec);
            }
        }
    }