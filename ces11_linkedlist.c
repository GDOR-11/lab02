// Arquivo: ces11_linkedlist.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_linkedlist.h"
#include "deallocator.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

// node {{{

// invariants:
// - A node can be accessed through one and only one linked list.
// - `elmt` is a valid element on the node's linked list.
// - `next`, if non-NULL, is a non-owning pointer (i.e. a reference).
struct c11LLNode {
    void *elmt;
    c11LLNode *next;
};

/**
 * @brief Creates a new node, returning NULL on allocation failure.
 * @param element An element.
 * @param next A (possibly NULL) reference to the next node.
 * @param deallocator `elmt`'s deallocator.
 * @return A node with the given car and cdr.
 */
static c11LLNode *c11ll_initNode(void *element, c11LLNode *next,
                                 Deallocator deallocator) {
    c11LLNode *node = malloc(sizeof(c11LLNode));
    if (node == NULL) {
        callDeallocator(deallocator, element);
        return NULL;
    }

    node->elmt = element;
    node->next = next;
    return node;
}

/**
 * @brief Deallocates a node.
 * @param node An owning pointer to a node.
 * @param deallocator The deallocator used by `node`'s element.
 * @return `node`'s old next node.
 */
static c11LLNode *c11ll_freeNode(c11LLNode *node, Deallocator deallocator) {
    c11LLNode *next = node->next;
    callDeallocator(deallocator, node->elmt);
    free(node);
    return next;
}

/**
 * @brief Destructures a node into its properties.
 * @param node An owning pointer to a node.
 * @return Each of the node's properties.
 */
static c11LLNode c11ll_destructureNode(c11LLNode *node) {
    c11LLNode copy = *node;
    free(node);
    return copy;
}

void *c11ll_getData(c11LLNode **entry) { return (*entry)->elmt; }

void *c11ll_setData(c11LLNode **entry, void *data) {
    void *oldData = (*entry)->elmt;
    (*entry)->elmt = data;
    return oldData;
}

c11LLNode **c11ll_nextEntry(c11LLNode **entry) {
    // I know, I know, "changing the contract to return a pointer to NULL on
    // cdr's absence would be more performant!!1!!111!!11!!"

    // Honestly, if you're using a linked list you'll worry more about a
    // consistent API that always returns NULL on failure rather than the few
    // instructions that could be saved on a conditional that will most likely
    // be a branch hit

    c11LLNode **nextEntry = &(*entry)->next;
    return *nextEntry == NULL ? NULL : nextEntry;
}

// }}}

// invariants:
// - `head`, if non-NULL, is an owning pointer (NOT NECESSARILY AN OWNING NODE).
struct c11LinkedList {
    // I hear you say, "what about the length? it reduces the time complexity of
    // many operations for an O(1) extra memory cost!!1!!111!!11!!".
    // To that I say: fuck you. This is prettier.
    c11LLNode *head;

    // I wish I could leave this out so c11LinkedList could be a typedef for
    // `c11LLNode *`, but it unfortunately makes the API I wanted impossible.
    // To avoid losing your sleep over this, you may think of this as not
    // actually part of a linked list's data, but instead a "runtime generic".
    Deallocator deallocator;
};

c11LinkedList *c11ll_init(Deallocator deallocator) {
    c11LinkedList *list = malloc(sizeof(c11LinkedList));
    if (list == NULL)
        return NULL;

    list->head = NULL;
    list->deallocator = deallocator;

    return list;
}

void c11ll_free(c11LinkedList *list) {
    if (list == NULL)
        return;

    for (c11LLNode *node = list->head; node != NULL;)
        node = c11ll_freeNode(node, list->deallocator);
    free(list);
}

Deallocator c11ll_deallocator(c11LinkedList *list) {
    return list->deallocator;
}

c11LLNode **c11ll_head(c11LinkedList *list) {
    assert(list->head != NULL);
    return &list->head;
}

c11LLNode **c11ll_entryOf(c11LinkedList *list, void *value, size_t elmt_size) {
    for (c11LLNode **entry = &list->head; *entry != NULL;
         entry = &(*entry)->next) {
        if (memcmp((*entry)->elmt, value, elmt_size) == 0)
            return entry;
    }
    return NULL;
}

c11LLNode **c11ll_find(c11LinkedList *list, bool (*predicate)(void *element)) {
    for (c11LLNode **entry = &list->head; *entry != NULL;
         entry = &(*entry)->next) {
        if (predicate((*entry)->elmt))
            return entry;
    }
    return NULL;
}

c11LLNode **c11ll_find_ctx(c11LinkedList *list,
                           bool (*predicate)(void *element, void *context),
                           void *context) {
    for (c11LLNode **entry = &list->head; *entry != NULL;
         entry = &(*entry)->next) {
        if (predicate((*entry)->elmt, context))
            return entry;
    }
    return NULL;
}

c11LLNode **c11ll_insertBefore(c11LinkedList *list, c11LLNode **entry,
                               void *element) {
    c11LLNode *node = c11ll_initNode(element, *entry, list->deallocator);
    if (node == NULL)
        return NULL;
    *entry = node;
    return entry;
}

c11LLNode **c11ll_insertAfter(c11LinkedList *list, c11LLNode **entry,
                              void *element) {
    c11LLNode *node =
        c11ll_initNode(element, (*entry)->next, list->deallocator);
    if (node == NULL)
        return NULL;
    (*entry)->next = node;
    return &(*entry)->next;
}

void *c11ll_remove([[maybe_unused]] c11LinkedList *list, c11LLNode **entry) {
    c11LLNode node = c11ll_destructureNode(*entry);
    *entry = node.next;
    return node.elmt;
}

void c11ll_delete([[maybe_unused]] c11LinkedList *list, c11LLNode **entry) {
    callDeallocator(list->deallocator, c11ll_remove(list, entry));
}

c11LLNode **c11ll_push(c11LinkedList *list, void *element) {
    c11LLNode *node = c11ll_initNode(element, list->head, list->deallocator);
    if (node == NULL)
        return NULL;
    list->head = node;
    return &list->head;
}

void *c11ll_raissaMaria(c11LinkedList *list) {
    c11LLNode node = c11ll_destructureNode(list->head);
    list->head = node.next;
    return node.elmt;
}

void c11ll_killRaissaMaria(c11LinkedList *list) {
    callDeallocator(list->deallocator, c11ll_raissaMaria(list));
}

void *c11ll_reduce(c11LinkedList *list, void *(*reducer)(void *elmt, void *acc),
                   void *initialValue) {
    void *value = initialValue;
    for (c11LLNode *node = list->head; node != NULL; node = node->next) {
        value = reducer(node->elmt, value);
        if (value == NULL)
            return NULL;
    }
    return value;
}

void *c11ll_reduce_ctx(c11LinkedList *list,
                       void *(*reducer)(void *elmt, void *acc, void *ctx),
                       void *initialValue, void *context) {
    void *value = initialValue;
    for (c11LLNode *node = list->head; node != NULL; node = node->next) {
        value = reducer(node->elmt, value, context);
        if (value == NULL)
            return NULL;
    }
    return value;
}
