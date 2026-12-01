#include "tree.h"
#include <stdlib.h>
#include <string.h>

Node* create_node(int value) {
    Node* new_node = (Node*)malloc(sizeof(Node));
    if (new_node == NULL) {
        fprintf(stderr, "Chyba alokace pameti.\n");
        exit(EXIT_FAILURE);
    }
    new_node->value = value;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

Node* insert_node(Node* root, int value, bool* inserted) {
    if (root == NULL) {
        if (inserted) *inserted = true;
        return create_node(value);
    }

    if (value < root->value) {
        root->left = insert_node(root->left, value, inserted);
    } else if (value > root->value) {
        root->right = insert_node(root->right, value, inserted);
    } else {
        if (inserted) *inserted = false;
    }
    return root;
}

static Node* find_min(Node* node) {
    Node* current = node;
    while (current && current->left != NULL) {
        current = current->left;
    }
    return current;
}

Node* delete_node(Node* root, int value, bool* deleted) {
    if (root == NULL) {
        if (deleted) *deleted = false;
        return NULL;
    }

    if (value < root->value) {
        root->left = delete_node(root->left, value, deleted);
    } else if (value > root->value) {
        root->right = delete_node(root->right, value, deleted);
    } else {
        if (deleted) *deleted = true;

        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        }

        Node* temp = find_min(root->right);
        root->value = temp->value;
        root->right = delete_node(root->right, temp->value, NULL);
    }
    return root;
}

Node* search_node(Node* root, int value) {
    if (root == NULL || root->value == value) {
        return root;
    }
    if (value < root->value) {
        return search_node(root->left, value);
    }
    return search_node(root->right, value);
}

void free_tree(Node* root) {
    if (root == NULL) return;
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}

void print_inorder(Node* root) {
    if (root == NULL) return;
    print_inorder(root->left);
    printf("%d ", root->value);
    print_inorder(root->right);
}

static int get_height(Node* root) {
    if (root == NULL) return 0;
    int l = get_height(root->left);
    int r = get_height(root->right);
    return (l > r ? l : r) + 1;
}

static void fill_canvas(Node* root, char** canvas, int row, int col, int offset) {
    if (root == NULL) return;

    char buf[16];
    snprintf(buf, sizeof(buf), "%d", root->value);
    int len = (int)strlen(buf);
    int start_col = col - len / 2;

    for (int i = 0; i < len; i++) {
        if (start_col + i >= 0) {
            canvas[row][start_col + i] = buf[i];
        }
    }

    int next_offset = offset / 2;
    if (next_offset < 2) next_offset = 2;

    if (root->left != NULL) {
        int left_col = col - offset;
        canvas[row + 1][col] = '\'';
        for (int c = left_col + 1; c < col; c++) {
            canvas[row + 1][c] = '-';
        }
        canvas[row + 1][left_col] = '.';
        fill_canvas(root->left, canvas, row + 2, left_col, next_offset);
    }

    if (root->right != NULL) {
        int right_col = col + offset;
        canvas[row + 1][col] = '\'';
        for (int c = col + 1; c < right_col; c++) {
            canvas[row + 1][c] = '-';
        }
        canvas[row + 1][right_col] = '.';
        fill_canvas(root->right, canvas, row + 2, right_col, next_offset);
    }
}

void print_tree_visual(Node* root, FILE* out) {
    if (root == NULL) {
        fprintf(out, "Strom je prazdny.\n");
        return;
    }

    int h = get_height(root);
    int rows = h * 2 - 1;
    int cols = (1 << h) * 2 + 10;

    char** canvas = (char**)malloc(rows * sizeof(char*));
    for (int i = 0; i < rows; i++) {
        canvas[i] = (char*)malloc((cols + 1) * sizeof(char));
        memset(canvas[i], ' ', cols);
        canvas[i][cols] = '\0';
    }

    int initial_offset = (1 << (h - 1));
    if (initial_offset < 2) initial_offset = 2;

    fill_canvas(root, canvas, 0, cols / 2, initial_offset);

    int min_col = cols;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (canvas[i][j] != ' ' && j < min_col) {
                min_col = j;
            }
        }
    }
    if (min_col > 1) min_col -= 1;

    for (int i = 0; i < rows; i++) {
        int end = cols - 1;
        while (end >= min_col && canvas[i][end] == ' ') {
            end--;
        }
        canvas[i][end + 1] = '\0';
        fprintf(out, "%s\n", canvas[i] + min_col);
        free(canvas[i]);
    }
    free(canvas);
}

static int count_nodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

static void store_inorder_nodes(Node* root, Node** nodes, int* index) {
    if (root == NULL) return;
    store_inorder_nodes(root->left, nodes, index);
    nodes[(*index)++] = root;
    store_inorder_nodes(root->right, nodes, index);
}

static Node* build_balanced_tree(Node** nodes, int start, int end) {
    if (start > end) return NULL;

    int mid = (start + end) / 2;
    Node* root = nodes[mid];

    root->left = build_balanced_tree(nodes, start, mid - 1);
    root->right = build_balanced_tree(nodes, mid + 1, end);

    return root;
}

Node* balance_tree(Node* root) {
    int n = count_nodes(root);
    if (n <= 2) return root;

    Node** nodes = (Node**)malloc(n * sizeof(Node*));
    if (nodes == NULL) {
        return root;
    }

    int index = 0;
    store_inorder_nodes(root, nodes, &index);

    Node* balanced_root = build_balanced_tree(nodes, 0, n - 1);
    free(nodes);

    return balanced_root;
}