#ifndef HELPER_H
#define HELPER_H

#include"common.h"

void split_list(Node **src, Node **Sll_low, Node **Sll_high);

Node* multiply_single_node(Node *num1, Node *num2);

void shift_left(Node *head, Node **dest, int m);

void clone_list(Node *head,Node **dest);

void equalize_sll_lengths(Node **num1, Node **num2);

int compare(Node *num1, Node *num2);

int estimate( Node *D, Node *r);

void duplicate_list(Node *head, Node **dest);

#endif