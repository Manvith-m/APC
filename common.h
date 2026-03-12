#ifndef COMMON_H
#define COMMON_H

#include<stdio.h>
#include<stdlib.h>
#include<string.h>

#define BASE 10000
#define CARRY_BASE (BASE)
#define COMP_BASE(X) ((9999 - X))

typedef struct node{
    int data;
    struct node * link;
}Node;

typedef struct {
    Node *num1;
    Node *num2;
    Node *result;
    int sign_flag;
}DB;

void print_lst(Node *head);

int sll_len(Node *head);

Node *create_empty_list();

void print_list_as_num(Node *lst);

void insert_at_last(Node **head, int data);

void insert_at_first(Node **head, int data);

void Reverse_list(Node **node);

void free_list(Node **head);

#endif