// mathutils.h
#ifndef MATHUTILS_H
#define MATHUTILS_H

int add(int a, int b);
int multiply(int a, int b);
int subtract(int a, int b);
int divide(int a, int b);

int tensor_add(int* a, int* b, int* result, int size);
int tensor_mult(int* a, int* b, int* result, int size);
int tensor_sub(int* a, int* b, int* result, int size);

int dot_product(int* a, int* b, int size);
int relu(int x);
int softmax(int* input, int* output, int size);

#endif // MATHUTILS_H