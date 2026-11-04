// Arquivo: ces11_bst.c
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_bst.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

// node {{{

typedef struct c11MapNode c11MapNode;

/**
 * @brief A node of a c11Map's BST.
 *
 * All the pointers have ownership of their data.
 * The following must always be true:
 * - if left != NULL, then left->key < key
 * - if right != NULL, then key < right->key
 */
struct c11MapNode {
    void *key;
    void *value;
    c11MapNode *left;
    c11MapNode *right;
};

/**
 * @brief Convenience function for creating a node.
 *
 * The ownership of the data in all parameter pointers is transfered to the
 * node, so attempting to deallocate any data afet calling this function will
 * result in a double free.
 *
 * @param key The key to index the node with.
 * @param value The value stored in the node.
 * @param left The left child node.
 * @param right The right child node.
 * @return A pointer to the newly created node.
 */
c11MapNode *createNode(void *key, void *value, c11MapNode *left,
                       c11MapNode *right) {
    c11MapNode *node = malloc(sizeof(c11MapNode));
    if (node == NULL)
        return NULL;

    node->key = key;
    node->value = value;
    node->left = left;
    node->right = right;

    return node;
}

/**
 * @brief Convenience function for deallocating a node.
 * @param node The node to be deallocated.
 */
void freeNode(c11MapNode *node) {
    free(node->key);
    free(node->value);
    if (node->left != NULL)
        freeNode(node->left);
    if (node->right != NULL)
        freeNode(node->right);
    free(node);
}

// }}}

struct c11Map {
    size_t key_size;
    size_t elmt_size;
    bool (*comp)(void *keyA, void *keyB);
    c11MapNode *root;
};

/**
 * @brief Convenience function to compare two keys in a map, with a default if a
 *        comparison function was not provided.
 * @param map The map in which the keys reside.
 * @param keyA The first key.
 * @param keyB The second key.
 * @return A boolean indicaing whether keyA<keyB
 */
bool compare(c11Map *map, void *keyA, void *keyB) {
    if (map->comp != NULL)
        return map->comp(keyA, keyB);
    // TODO: UNIMPLEMENTED
    return false;
}

c11Map *c11Map_init(size_t key_size, size_t element_size,
                    bool (*compare)(void *keyA, void *keyB)) {
    c11Map *map = malloc(sizeof(c11Map));
    if (map == NULL)
        return NULL;

    map->key_size = key_size;
    map->elmt_size = element_size;
    map->comp = compare;
    map->root = NULL;

    return map;
}

void c11Map_free(c11Map *map) {
    if (map->root != NULL)
        freeNode(map->root);
    free(map);
}

bool c11Map_isEmpty(c11Map *map) {
    return map->root == NULL;
}
