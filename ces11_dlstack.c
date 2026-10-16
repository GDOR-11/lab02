// Arquivo: ces11_dlstack.c
//
// [CES-11] T30.4: Lab02
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_dlstack.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

/**
 * @brief A node in a c11Stack, which holds a pointer to its data and may hold a
 *        pointer to the next node.
 *
 * `data` has ownership of their data, `next` doesn't.
 */
typedef struct c11StackNode {
    void *data;
    struct c11StackNode *next;
} c11StackNode;

/**
 * @brief Convenience function for creating a node.
 *
 * The ownership of the data is transfered from the given pointer to the node,
 * so attempting to deallocate data after calling this function will result in a
 * double free.
 *
 * The ownership of next is not transfered, so not freeing it will result in a
 * memory leak.
 *
 * @param data The data of the node.
 * @param next The next node, or NULL if a terminal node is desired.
 * @return A pointer to the newly created node.
 */
static c11StackNode *createNode(void *data, c11StackNode *next) {
    c11StackNode *node = malloc(sizeof(c11StackNode));
    if (node == NULL)
        return NULL;

    node->data = data;
    node->next = next;
    return node;
}

/**
 * @brief Convenience function for deallocating a node.
 * @param node The node to be deallocated.
 */
static void freeNode(c11StackNode *node) {
    free(node->data);
    free(node);
}

struct c11Stack {
    size_t elmt_size;
    struct c11StackNode *first;
};

c11Stack *c11Stack_init(size_t element_size) {
    c11Stack *stack = malloc(sizeof(c11Stack));
    if (stack == NULL)
        return NULL;

    stack->elmt_size = element_size;
    stack->first = NULL;
    return stack;
}

void c11Stack_free(c11Stack *stack) {
    c11StackNode *curr = stack->first;
    while (curr != NULL) {
        c11StackNode *tmp = curr;
        curr = curr->next;
        freeNode(tmp);
    }
    free(stack);
}

bool c11Stack_isEmpty(c11Stack *stack) { return stack->first == NULL; }

void *c11Stack_top(c11Stack *stack) { return stack->first->data; }

void *c11Stack_topCopy(c11Stack *stack) {
    void *copy = malloc(stack->elmt_size);
    if (copy == NULL)
        return NULL;

    memcpy(copy, stack->first->data, stack->elmt_size);
    return copy;
}

bool c11Stack_movePush(c11Stack *stack, void *element) {
    c11StackNode *new = createNode(element, stack->first);
    if (new == NULL)
        return false;

    stack->first = new;
    return true;
}

bool c11Stack_push(c11Stack *stack, void *element) {
    void *copy = malloc(stack->elmt_size);
    if (copy == NULL)
        return false;

    memcpy(copy, element, stack->elmt_size);
    if (!c11Stack_movePush(stack, copy)) {
        free(copy);
        return false;
    } else {
        return true;
    }
}

void c11Stack_pop(c11Stack *stack) {
    c11StackNode *first = stack->first;
    stack->first = first->next;
    freeNode(first);
}

void *c11Stack_popReturn(c11Stack *stack) {
    c11StackNode *first = stack->first;
    stack->first = first->next;
    void *data = first->data;
    free(first);
    return data;
}

static void c11Stack_slowForEach(c11Stack *stack,
                                 void (*function)(void *, size_t)) {
    if (c11Stack_isEmpty(stack))
        return;

    // fallback to quadratic algorithm
    c11StackNode *curr = stack->first;
    while (curr->next != NULL)
        curr = curr->next;

    size_t i;
    for (i = 0; curr != stack->first; i++) {
        function(curr->data, i);

        c11StackNode *next = stack->first;
        // like it or not, this is what peak legibility looks like
        while (next->next != curr)
            next = next->next;
        curr = next;
    }
    function(curr->data, i);
}

void c11Stack_forEach(c11Stack *stack, void (*function)(void *, size_t)) {
    c11Stack *aux = c11Stack_init(sizeof(void *));
    if (aux == NULL) {
        c11Stack_slowForEach(stack, function);
        return;
    }

    for (c11StackNode *node = stack->first; node != NULL; node = node->next) {
        if (!c11Stack_push(aux, &node->data)) {
            c11Stack_free(aux);
            c11Stack_slowForEach(stack, function);
            return;
        }
    }

    for (size_t i = 0; !c11Stack_isEmpty(aux); i++) {
        void **data = (void **)c11Stack_popReturn(aux);
        function(*data, i);
        free(data);
    }

    c11Stack_free(aux);
}
