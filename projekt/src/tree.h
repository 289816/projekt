#ifndef TREE_H
#define TREE_H

#include <stdbool.h>
#include <stdio.h>

typedef struct Node {
    int value;
    struct Node* left;
    struct Node* right;
} Node;

Node* create_node(int value);
Node* insert_node(Node* root, int value, bool* inserted);
Node* delete_node(Node* root, int value, bool* deleted);
Node* search_node(Node* root, int value);
void free_tree(Node* root);

void print_inorder(Node* root);
void print_tree_visual(Node* root, FILE* out);

Node* balance_tree(Node* root);

#endif