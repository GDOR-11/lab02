// Arquivo: ces11_cqueue.c
//
// [CES-11] T30.4: Lab02
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_cqueue.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

struct c11Queue {
    void *data;
    size_t elmt_size;
    size_t start; // index of the first element
    size_t end;   // index of the last element + 1
    size_t cap;   // capacity in number of elements
};

c11Queue *c11Queue_init(size_t element_size) {
    c11Queue *queue = malloc(sizeof(c11Queue));
    if (queue == NULL)
        return NULL;

    queue->data = malloc(element_size * 2);
    if (queue->data == NULL) {
        free(queue);
        return NULL;
    }

    queue->elmt_size = element_size;
    queue->start = 0;
    queue->end = 0;
    queue->cap = 2;

    return queue;
}

void c11Queue_free(c11Queue *queue) {
    free(queue->data);
    free(queue);
}

bool c11Queue_isEmpty(c11Queue *queue) { return queue->start == queue->end; }

/**
 * @brief Convenience function for getting the index of the front of the queue.
 * @param queue The queue whose front index will be returned.
 * @return The index of the front of the queue.
 */
static inline size_t lastIndex(c11Queue *queue) {
    return queue->end == 0 ? queue->cap - 1 : queue->end - 1;
}

/**
 * @brief Convenience function for making sure start and end never touch.
 *
 * More specifically, after this function is called, it is guaranteed that there
 * is room for inserting at least one more element at the back of the queue. On
 * allocation failure, this function does not modify or deallocate the queue,
 * and returns false.
 *
 * @param queue The queue whose data may be reallocated to make room for a new
 *              element.
 * @return A boolean which is false if memory allocation failed.
 */
static bool c11Queue_realloc(c11Queue *queue) {
    if (queue->start != (queue->end + 1) % queue->cap)
        return true;

    void *new_data = malloc(queue->elmt_size * queue->cap * 2);
    if (new_data == NULL)
        return false;

    size_t last = lastIndex(queue);
    if (queue->start <= last) {
        size_t size = (last + 1 - queue->start) * queue->elmt_size;
        memcpy(new_data, (char *)queue->data + queue->start * queue->elmt_size,
               size);
    } else {
        size_t start_size = (queue->cap + 1 - queue->start) * queue->elmt_size;
        size_t end_size = queue->end * queue->elmt_size;
        memcpy(new_data, (char *)queue->data + queue->start * queue->elmt_size,
               start_size);
        memcpy((char *)new_data + start_size, queue->data, end_size);
    }

    free(queue->data);
    queue->data = new_data;
    queue->end = (queue->end + queue->cap - queue->start) % queue->cap;
    queue->start = 0;
    queue->cap *= 2;

    return true;
}

void *c11Queue_front(c11Queue *queue) {
    return (char *)queue->data + queue->start * queue->elmt_size;
}

void *c11Queue_back(c11Queue *queue) {
    return (char *)queue->data + lastIndex(queue) * queue->elmt_size;
}

void *c11Queue_frontCopy(c11Queue *queue) {
    void *copy = malloc(queue->elmt_size);
    if (copy == NULL)
        return NULL;

    memcpy(copy, (char *)queue->data + queue->start * queue->elmt_size,
           queue->elmt_size);
    return copy;
}

void *c11Queue_backCopy(c11Queue *queue) {
    void *copy = malloc(queue->elmt_size);
    if (copy == NULL)
        return NULL;

    memcpy(copy, (char *)queue->data + lastIndex(queue) * queue->elmt_size,
           queue->elmt_size);
    return copy;
}

void *c11Queue_push(c11Queue *queue, void *element) {
    if (!c11Queue_realloc(queue))
        return NULL;

    void *new_elmt = (char *)queue->data + queue->end * queue->elmt_size;
    memcpy(new_elmt, element, queue->elmt_size);
    queue->end++;
    if (queue->end == queue->cap)
        queue->end = 0;

    return new_elmt;
}

void c11Queue_pop(c11Queue *queue) {
    queue->start++;
    if (queue->start == queue->cap)
        queue->start = 0;
}

void *c11Queue_popReturn(c11Queue *queue) {
    void *front = c11Queue_frontCopy(queue);
    if (front == NULL)
        return NULL;

    c11Queue_pop(queue);
    return front;
}

void c11Queue_forEach(c11Queue *queue, void (*function)(void *, size_t)) {
    for (size_t i = queue->start, index = 0; i != queue->end; i++, index++) {
        if (i == queue->cap)
            i = 0;
        function((char *)queue->data + i * queue->elmt_size, index);
    }
}
