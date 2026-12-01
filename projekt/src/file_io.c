#include "file_io.h"
#include <stdio.h>

Node* load_tree_from_file(const char* filename, bool* success) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        if (success) *success = false;
        return NULL;
    }

    Node* root = NULL;
    int val;
    while (fscanf(file, "%d", &val) == 1) {
        root = insert_node(root, val, NULL);
    }

    fclose(file);
    if (success) *success = true;
    return root;
}

static void save_preorder_recursive(Node* root, FILE* file) {
    if (root == NULL) return;
    fprintf(file, "%d\n", root->value);
    save_preorder_recursive(root->left, file);
    save_preorder_recursive(root->right, file);
}

bool save_tree_to_file(Node* root, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return false;
    }

    save_preorder_recursive(root, file);
    fclose(file);
    return true;
}

bool export_tree_visual_to_file(Node* root, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        return false;
    }

    fprintf(file, "=========================================\n");
    fprintf(file, "   VIZUALIZACE BINARNIHO STROMU\n");
    fprintf(file, "=========================================\n\n");
    print_tree_visual(root, file);
    fprintf(file, "\nLegenda: (L) = levy potomek, (P) = pravy potomek\n");

    fclose(file);
    return true;
}