#ifndef MATHFUNCS_H
#define MATHFUNCS_H

#include"common.h"

void add(Node *num1, Node *num2, Node **result);

void sub(Node *num1, Node *num2, Node **result, int sign_flag);

void scalar_multiplication(Node **num1, int scalar, int rev_flag);

#endif