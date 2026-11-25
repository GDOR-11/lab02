// Arquivo: ces11_bst.c
//
// [CES-11] T30.4: Lab05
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
 * The node's key must be greater than any key in the left subtree, and smaller
 * than any key in the right subtree.
 */
struct c11MapNode {
    void *key;
    void *value;
    c11MapNode *left;
    c11MapNode *right;
};

/**
 * @brief Convenience function for deallocating a node.
 * @param node The node to be deallocated.
 */
static void freeNode(c11MapNode *node) {
    free(node->key);
    free(node->value);
    if (node->left != NULL)
        freeNode(node->left);
    if (node->right != NULL)
        freeNode(node->right);
    free(node);
}

/**
 * @brief Convenience function for retrieving all owned fields of the node. The
 *        original node is deallocated.
 * @param node The node to be destructured.
 * @return The fields of the old node.
 */
static c11MapNode destructureNode(c11MapNode *node) {
    c11MapNode copy = *node;
    free(node);
    return copy;
}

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
 * @return A pointer to the newly created node, or NULL on allocation failure.
 */
static c11MapNode *createNode(void *key, void *value, c11MapNode *left,
                              c11MapNode *right) {
    c11MapNode *node = malloc(sizeof(c11MapNode));
    if (node == NULL) {
        free(key);
        free(value);
        if (left != NULL)
            freeNode(left);
        if (right != NULL)
            freeNode(right);
        return NULL;
    }

    node->key = key;
    node->value = value;
    node->left = left;
    node->right = right;

    return node;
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
static int compare(c11Map *map, void *keyA, void *keyB) {
    if (map->comp != NULL)
        return map->comp(keyA, keyB);

    // tested on aarch64 (little endian) and s390x (big endian).
    // to test on the s390x, the code was cross-compiled and emulated via QEMU.
#if __STDC_ENDIAN_NATIVE__ == __STDC_ENDIAN_BIG__
    size_t i = 0;
    while (i < map->key_size - 1 && ((char *)keyA)[i] == ((char *)keyB)[i])
        i++;
#else
    size_t i = map->key_size - 1;
    while (i >= 1 && ((char *)keyA)[i] == ((char *)keyB)[i])
        i--;
#endif

    return (int)((char *)keyA)[i] - (int)((char *)keyB)[i];
}

/**
 * @brief Convenience function for retrieving a node with a key, or a pointer to
 *        where it should be stored if it doesn't exist.
 * @param map The map in which to search for the node.
 * @param key A non-owning pointer to the key used to retrieve the node.
 * @return The address where a pointer to the node is (or should be) stored.
 */
static c11MapNode **getNode(c11Map *map, void *key) {
    c11MapNode **curr = &map->root;
    int comp;
    while (*curr != NULL && (comp = compare(map, key, (*curr)->key)) != 0)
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

void *c11Map_getOrSet(c11Map *map, void *key, void *value) {
    c11MapNode **node = getNode(map, key);
    if (*node == NULL) {
        *node = createNode(key, value, NULL, NULL);
    } else {
        free(key);
        free(value);
    }
    return (*node)->value;
}

bool c11Map_set(c11Map *map, void *key, void *value) {
    if (key == NULL || value == NULL) {
        free(key);
        free(value);
        return false;
    }

    c11MapNode **node = getNode(map, key);

    if (*node == NULL) {
        *node = createNode(key, value, NULL, NULL);
        return *node != NULL;
    } else {
        free(key);
        free((*node)->value);
        (*node)->value = value;
        return true;
    }
}

bool c11Map_mapOrSet(c11Map *map, void *key, void *(*func)(void *),
                     void *value) {
    if (key == NULL || value == NULL) {
        free(key);
        free(value);
        return false;
    }

    c11MapNode **node = getNode(map, key);

    if (*node == NULL) {
        *node = createNode(key, value, NULL, NULL);
        return *node != NULL;
    } else {
        free(key);
        free(value);
        void *newValue = func((*node)->value);
        if (newValue == NULL)
            return false;
        (*node)->value = newValue;
        return true;
    }
}

void *c11Map_remove(c11Map *map, void *key) {
    c11MapNode **nodeAddr = getNode(map, key);
    if (*nodeAddr == NULL)
        return NULL;

    c11MapNode node = destructureNode(*nodeAddr);
    free(node.key);

    // first, we check for the easy possibilities (it also helps reducing edge
    // cases below).
    if (node.left == NULL) {
        *nodeAddr = node.right;
        return node.value;
    }
    if (node.right == NULL) {
        *nodeAddr = node.left;
        return node.value;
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

    c11MapNode **largestLeft = &node.left;
    c11MapNode **smallestRight = &node.right;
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

    *nodeAddr = *newNode;
    *newNode = replacement;
    (*nodeAddr)->left = node.left;
    (*nodeAddr)->right = node.right;
    return node.value;
}

void *c11Map_reduce(c11Map *map,
                    void *(*reducer)(void *key, void *elmt, void *acc),
                    void *initialValue) {
    if (initialValue == NULL)
        return NULL;

    if (map->root == NULL)
        return initialValue;

    c11MapNode *root = map->root;
    char *value = reducer(root->key, root->value, initialValue);

    map->root = root->left;
    value = c11Map_reduce(map, reducer, value);

    map->root = root->right;
    value = c11Map_reduce(map, reducer, value);

    map->root = root;
    return value;
}
