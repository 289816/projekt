#ifndef FILE_IO_H
#define FILE_IO_H

#include "tree.h"
#include <stdbool.h>

Node* load_tree_from_file(const char* filename, bool* success);
bool save_tree_to_file(Node* root, const char* filename);
bool export_tree_visual_to_file(Node* root, const char* filename);

#endif