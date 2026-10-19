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

// node {{{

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

// }}}

struct c11Stack {
    size_t elmt_size;
    size_t size;
    struct c11StackNode *first;
};

c11Stack *c11Stack_init(size_t element_size) {
    c11Stack *stack = malloc(sizeof(c11Stack));
    if (stack == NULL)
        return NULL;

    stack->elmt_size = element_size;
    stack->size = 0;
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

bool c11Stack_isEmpty(c11Stack *stack) { return stack->size == 0; }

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

    stack->size++;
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
    stack->size--;
    stack->first = first->next;
    freeNode(first);
}

void *c11Stack_popReturn(c11Stack *stack) {
    c11StackNode *first = stack->first;
    stack->size--;
    stack->first = first->next;
    void *data = first->data;
    free(first);
    return data;
}

/**
 * @brief Convenience function that exetues a given function for each element of
 *        a stack, without memory allocations or other failure points.
 *
 * The parameters to the function are a pointer to the current element and its
 * position in the stack (a.k.a. its index). The given pointer doesn't own its
 * data, therefore do not free it.
 *
 * This function can be used to modify the values in the stack by modifying the
 * data behind the pointer.
 *
 * @param stack The stack over which to iterate.
 * @param function The code to be executed for each element.
 */
static void fallbackForEach(c11Stack *stack,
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
        fallbackForEach(stack, function);
        return;
    }

    for (c11StackNode *node = stack->first; node != NULL; node = node->next) {
        if (!c11Stack_push(aux, &node->data)) {
            c11Stack_free(aux);
            fallbackForEach(stack, function);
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

void c11Stack_sort(c11Stack *stack, bool (*compare)(void *, void *)) {
    if (stack->size <= 1)
        return;

    // A: cut off the right half

    size_t newSize = stack->size / 2;

    // 1: find the new end of the stack.
    c11StackNode *lastLeftNode = stack->first;
    for (size_t i = 0; i < newSize - 1; i++)
        lastLeftNode = lastLeftNode->next;

    // 2: create the new cut-off stack
    c11Stack _rightStack;
    c11Stack *rightStack = &_rightStack;
    rightStack->elmt_size = stack->elmt_size;
    rightStack->size = stack->size - newSize;
    rightStack->first = lastLeftNode->next;

    // 3: fix the original stack
    stack->size = newSize;
    lastLeftNode->next = NULL;

    // B: sort both parts separately
    c11Stack_sort(stack, compare);
    c11Stack_sort(rightStack, compare);

    // C: join the right half back

    // 1: initialize the pointers to valid positions.
    c11StackNode *leftPointer = stack->first;
    c11StackNode *rightPointer = rightStack->first;
    c11StackNode *lastSorted;

    if (compare(leftPointer->data, rightPointer->data)) {
        lastSorted = leftPointer;
        leftPointer = leftPointer->next;
        // stack->first already points to the correct node here.
    } else {
        lastSorted = rightPointer;
        rightPointer = rightPointer->next;
        stack->first = rightStack->first;
    }

    // 2: advance through both lists, appending the smallest non-sorted node to
    //    the sorted segment.
    while (leftPointer != NULL && rightPointer != NULL) {
        c11StackNode **nextPointer =
            compare(leftPointer->data, rightPointer->data) ? &leftPointer
                                                           : &rightPointer;
        lastSorted->next = *nextPointer;
        lastSorted = *nextPointer;
        *nextPointer = (*nextPointer)->next;
    }

    // 3: once one of the lists is done, append the rest of the other one.
    lastSorted->next = leftPointer != NULL ? leftPointer : rightPointer;

    // 4: fix the size of the stack
    stack->size += rightStack->size;
}
