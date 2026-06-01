// helpers.cpp
#include <iostream>
#include "helpers.h"
#include <vector>
#include <mdspan> 
#include <stdexcept>

//matrix class
class Matrix {
public:
    size_t rows;
    size_t cols;
    std::vector<float> data;

    //constructor for an empty matrix of some predetermined dimensions 
    Matrix(size_t r, size_t c)
        : rows(r), cols(c), data(r * c) {}

    //constructor for a full matrix of some predetermined dimensions
    Matrix(size_t r, size_t c, const std::vector<float>& d)
        : rows(r), cols(c), data(d) {}

    float& operator()(size_t r, size_t c) {
        return data[r * cols + c];
    }

    const float& operator()(size_t r, size_t c) const {
        return data[r * cols + c];
    }
};

// impl
int add(int a, int b) { return a + b; }
int multiply(int a, int b) { return a * b; }
int subtract(int a, int b) { return a - b; }
int divide(int a, int b) { return a / b; }

Matrix tensor_add(const Matrix& a, const Matrix& b) {
    
    if (a.rows != b.rows || a.cols != b.cols) {
        std::cout << "tensors must have the same dimensions" << std::endl;
        throw std::invalid_argument("dimension mismatch");
    }
    
    size_t size = a.rows * a.cols;

    std::vector<float> result_data(size);
    for (size_t i = 0; i < size; ++i) {
        result_data[i] = add(a.data[i], b.data[i]);
    }

    Matrix result(a.rows, a.cols, result_data);
    return result;
}

Matrix tensor_sub(const Matrix& a, const Matrix& b) {
    
    if (a.rows != b.rows || a.cols != b.cols) {
        std::cout << "tensors must have the same dimensions" << std::endl;
        throw std::invalid_argument("dimension mismatch");
    }
    
    size_t size = a.rows * a.cols;

    std::vector<float> result_data(size);
    for (size_t i = 0; i < size; ++i) {
        result_data[i] = subtract(a.data[i], b.data[i]);
    }

    Matrix result(a.rows, a.cols, result_data);
    return result;
}

Matrix tensor_mult(const Matrix& a, const Matrix& b)
{
    if (a.cols != b.rows)
    {
        std::cout << "tensors must match with cols and rows of matrix 1 and matrix 2" << std::endl;
        throw std::invalid_argument("dimension mismatch");
    }

    Matrix result(a.rows, b.cols);

    for (size_t i = 0; i < a.rows; ++i)
    {
        for (size_t j = 0; j < b.cols; ++j)
        {
            float sum = 0.00;

            for (size_t k = 0; k < a.cols; ++k)
            {
                sum += a(i, k) * b(k, j);
            }

            result(i, j) = sum;
        }
    }

    return result;
}

int dot_product(int* a, int* b, int size);
int relu(int x);
int softmax(int* input, int* output, int size);
