// Arquivo: ces11_bst.c
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_bst.h"
#include <stdbit.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

// node {{{

typedef struct c11MapNode c11MapNode;

/**
 * @brief A node of a c11Map's BST.
 *
 * All the pointers have ownership of their data.
 * The node's value must be greater than any value in the left subtree, and
 * smaller than any value in the right subtree.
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
 * node, so attempting to deallocate any data after calling this function will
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

/**
 * @brief Convenience function for deallocating a node, except for its value.
 * @param node The node to be deallocated.
 * @return The value of the now deallocated node.
 */
void *takeValue(c11MapNode *node) {
    free(node->key);
    void *value = node->value;
    if (node->left != NULL)
        freeNode(node->left);
    if (node->right != NULL)
        freeNode(node->right);
    free(node);
    return value;
}

// }}}

struct c11Map {
    size_t key_size;
    size_t elmt_size;
    int (*comp)(void *keyA, void *keyB);
    c11MapNode *root;
};

/**
 * @brief Convenience function to compare two keys in a map, with a default if a
 *        comparison function was not provided.
 * @param map The map in which the keys reside.
 * @param keyA The first key.
 * @param keyB The second key.
 * @return An int whose sign indicates the order (negative iff keyA<keyB)
 */
int compare(c11Map *map, void *keyA, void *keyB) {
    if (map->comp != NULL)
        return map->comp(keyA, keyB);

#if __STDC_ENDIAN_NATIVE__ == __STD_ENDIAN_BIG__
    size_t i = 0;
    while (i < map->key_size - 1 && ((char *)keyA)[i] == ((char *)keyB)[i])
        i++;
#else
    size_t i = map->key_size - 1;
    while (i >= 1 && ((char *)keyA)[i] == ((char *)keyB)[i])
        i--;
#endif

    return ((char *)keyA)[i] - ((char *)keyB)[i];
}

/**
 * @brief Convenience function for retrieving a node with a key, or a pointer to
 *        where it should be stored if it doesn't exist.
 * @param map The map in which to search for the node.
 * @param key A non-owning pointer to the key used to retrieve the node.
 * @return The address where a pointer to the node is (or should be) stored.
 */
c11MapNode **getNode(c11Map *map, void *key) {
    c11MapNode **curr = &map->root;
    int comp;
    while (*curr != NULL && (comp = compare(map, (*curr)->key, key)) != 0)
        curr = comp < 0 ? &(*curr)->left : &(*curr)->right;
    return curr;
}

c11Map *c11Map_init(size_t key_size, size_t element_size,
                    int (*compare)(void *keyA, void *keyB)) {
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

bool c11Map_isEmpty(c11Map *map) { return map->root == NULL; }

void *c11Map_get(c11Map *map, void *key) {
    c11MapNode *node = *getNode(map, key);
    return node == NULL ? NULL : node->value;
}

void *c11Map_set(c11Map *map, void *key, void *value) {
    if (key == NULL || value == NULL)
        return NULL;

    c11MapNode **node = getNode(map, key);

    if (*node == NULL) {
        *node = createNode(key, value, NULL, NULL);
        return NULL;
    } else {
        free(key);
        void *lastValue = (*node)->value;
        (*node)->value = value;
        return lastValue;
    }
}

void *c11Map_mapOrSet(c11Map *map, void *key, void *(*func)(void *),
                      void *value) {
    c11MapNode **node = getNode(map, key);

    if (*node == NULL) {
        *node = createNode(key, value, NULL, NULL);
        return NULL;
    } else {
        free(key);
        free(value);
        void *lastValue = (*node)->value;
        (*node)->value = func((*node)->value);
        return lastValue;
    }
}

void *c11Map_remove(c11Map *map, void *key) {
    c11MapNode **node = getNode(map, key);
    if (*node == NULL)
        return NULL;

    // these values will be used later, after possibly deallocating node.
    c11MapNode *left = (*node)->left;
    c11MapNode *right = (*node)->right;

    // first, we check for the easy possibilities (it also helps reducing edge
    // cases below).
    if ((*node)->left == NULL) {
        void *value = takeValue(*node);
        *node = right;
        return value;
    }
    if ((*node)->right == NULL) {
        void *value = takeValue(*node);
        *node = left;
        return value;
    }

    // now that we know the node has both its children, we must use a less
    // trivial method. One possibility, implemented below, is to replace the
    // removed node by one of its adjacent nodes, if the BST were sorted by key.
    // These adjacent nodes to the left and to the right are the largest node in
    // the left subtree and the smallest node in the right subtree,
    // respectively.
    // Although we could choose one statically, that would, in general, lead to
    // an unbalanced tree. In order to avoid that, the depth of the adjacent
    // nodes relative to the removed node are tracked, and the adjacent node
    // with greatest depth is chosen (it's not perfect, but it prevents extreme
    // scenarios).

    c11MapNode **largestLeft = &(*node)->left;
    c11MapNode **smallestRight = &(*node)->right;
    size_t leftDepth;
    size_t rightDepth;

    for (leftDepth = 0; (*largestLeft)->right != NULL; leftDepth++)
        largestLeft = &(*largestLeft)->right;

    for (rightDepth = 0; (*smallestRight)->left != NULL; rightDepth++)
        smallestRight = &(*smallestRight)->left;

    // newNode will replace node, and replacement will replace newNode.
    // sorry for the confusing names.
    c11MapNode **newNode, *replacement;
    if (leftDepth < rightDepth) {
        newNode = smallestRight;
        replacement = (*smallestRight)->right;
    } else {
        newNode = largestLeft;
        replacement = (*largestLeft)->left;
    }

    void *value = takeValue(*node);
    *node = *newNode;
    *newNode = replacement;
    (*node)->left = left;
    (*node)->right = right;
    return value;
}
