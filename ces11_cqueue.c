// Arquivo: ces11_cqueue.c
//
// [CES-11] T30.4: Lab04
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_cqueue.h"
#include "ces11_dlstack.h"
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

// common convenience functions {{{

/**
 * @brief Convenience function for getting the element at position i in the
 *        circular buffer of a queue.
 * @param queue The queue with the element.
 * @param i The index of the desired element.
 * @return The element at the i-th position in the queue's data.
 */
static inline void *elmtAt(c11Queue *queue, size_t i) {
    return (char *)queue->data + i * queue->elmt_size;
}

/**
 * @brief Convenience function for getting the sucessor of an index in the
 *        circular buffer of a queue.
 * @param queue The queue.
 * @param i The index.
 * @return The successor of the index.
 */
static inline size_t nextIdx(c11Queue *queue, size_t i) {
    return i == queue->cap - 1 ? 0 : i + 1;
}

/**
 * @brief Convenience function for getting the predecessor of an index in the
 *        circular buffer of a queue.
 * @param queue The queue.
 * @param i The index.
 * @return The successor of the index.
 */
static inline size_t prevIdx(c11Queue *queue, size_t i) {
    return i == 0 ? queue->cap - 1 : i - 1;
}

/**
 * @brief Convenience function for getting the index of the front of the queue.
 * @param queue The queue whose front index will be returned.
 * @return The index of the front of the queue.
 */
static inline size_t lastIndex(c11Queue *queue) {
    return prevIdx(queue, queue->end);
}

/**
 * @brief Convenience function for getting the "data structure index" of an
 *        element given its memory index (in other words, how many times
 *        `nextIdx` must be called on `queue->start` to get `i`).
 * @param queue The queue.
 * @param i The memory index.
 * @return The data structure index.
 */
static inline size_t distFromStart(c11Queue *queue, size_t i) {
    return i >= queue->start ? i - queue->start : queue->cap - queue->start + i;
}

/**
 * @brief Convenience function for getting the memory index of an
 *        element given its "data structure index" (a.k.a., how many times
 *        `nextIdx` must be called on `queue->start` to get `i`).
 * @param queue The queue.
 * @param distFromStart The data structure index.
 * @return The memory index.
 */
static inline size_t getIndex(c11Queue *queue, size_t distFromStart) {
    // overflow may happen in the second branch after the sum, but the
    // subtraction takes us back to correctness thanks to modular arithmetic.
    return distFromStart < queue->cap - queue->start
               ? queue->start + distFromStart
               : queue->start + distFromStart - queue->cap;
}

/**
 * @brief Convenience function for swapping the values of the elements at the
 *        indices i and j of the queue's data.
 * @param queue The queue whose elements whould be swapped.
 * @param i The first element.
 * @param j The second element.
 */
static inline void swap(c11Queue *queue, size_t i, size_t j) {
    char tmp;
    char *a = elmtAt(queue, i);
    char *b = elmtAt(queue, j);

    for (size_t byte = 0; byte < queue->elmt_size; byte++, a++, b++) {
        tmp = *a;
        *a = *b;
        *b = tmp;
    }
}

// }}}

// library functions {{{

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
    if (queue->start != nextIdx(queue, queue->end))
        return true;

    void *new_data = malloc(queue->elmt_size * queue->cap * 2);
    if (new_data == NULL)
        return false;

    size_t last = lastIndex(queue);
    if (queue->start <= last) {
        size_t size = (last + 1 - queue->start) * queue->elmt_size;
        memcpy(new_data, elmtAt(queue, queue->start), size);
    } else {
        size_t start_size = (queue->cap + 1 - queue->start) * queue->elmt_size;
        size_t end_size = queue->end * queue->elmt_size;
        memcpy(new_data, elmtAt(queue, queue->start), start_size);
        memcpy((char *)new_data + start_size, queue->data, end_size);
    }

    free(queue->data);
    queue->data = new_data;
    queue->end = (queue->cap + queue->end - queue->start) % queue->cap;
    queue->start = 0;
    queue->cap *= 2;

    return true;
}

void *c11Queue_front(c11Queue *queue) { return elmtAt(queue, queue->start); }

void *c11Queue_back(c11Queue *queue) { return elmtAt(queue, lastIndex(queue)); }

void *c11Queue_frontCopy(c11Queue *queue) {
    void *copy = malloc(queue->elmt_size);
    if (copy == NULL)
        return NULL;

    memcpy(copy, elmtAt(queue, queue->start), queue->elmt_size);
    return copy;
}

void *c11Queue_backCopy(c11Queue *queue) {
    void *copy = malloc(queue->elmt_size);
    if (copy == NULL)
        return NULL;

    memcpy(copy, elmtAt(queue, lastIndex(queue)), queue->elmt_size);
    return copy;
}

void *c11Queue_push(c11Queue *queue, void *element) {
    if (!c11Queue_realloc(queue))
        return NULL;

    void *new_elmt = elmtAt(queue, queue->end);
    memcpy(new_elmt, element, queue->elmt_size);
    queue->end = nextIdx(queue, queue->end);

    return new_elmt;
}

void c11Queue_pop(c11Queue *queue) {
    queue->start = nextIdx(queue, queue->start);
}

void *c11Queue_popReturn(c11Queue *queue) {
    void *front = c11Queue_frontCopy(queue);
    if (front == NULL)
        return NULL;

    c11Queue_pop(queue);
    return front;
}

void *c11Queue_reduce(c11Queue *queue, void *(*function)(void *, void *),
                      void *initialValue) {
    void *value = initialValue;
    for (size_t i = queue->start; i != queue->end; i = nextIdx(queue, i)) {
        value = function(elmtAt(queue, i), value);
    }
    return value;
}

C11QFailsafeReduceResult
c11Queue_failsafeReduce(c11Queue *queue, void *(*function)(void *, void *),
                        void *initialValue) {
    void *value = initialValue;
    for (size_t i = queue->start; i != queue->end; i = nextIdx(queue, i)) {
        void *tmp = function(elmtAt(queue, i), value);
        if (tmp == NULL)
            return (C11QFailsafeReduceResult){false, value};
        value = tmp;
    }
    return (C11QFailsafeReduceResult){true, value};
}

// }}}

// fallback heapsort {{{

// to avoid things breaking in the future, avoid using these macros outside of
// the intended range (in other words, when the desired node doesn't exist).
#define LCHILD(i) (getIndex(queue, distFromStart(queue, (i)) * 2 + 1))
#define RCHILD(i) (getIndex(queue, distFromStart(queue, (i)) * 2 + 2))
#define PARENT(i) (getIndex(queue, (distFromStart(queue, (i)) - 1) / 2))

/**
 * @brief Convenience function that fixes a heap in `queue->start..=end` which
 *        is possibly broken only at `end`.
 * @param queue The circular queue in which the heap resides.
 * @param compare The comparison function between elements of the queue.
 * @param end The index of the end of the heap in the circular queue.
 */
static inline void siftUp(c11Queue *queue, bool (*compare)(void *, void *),
                          size_t end) {
    size_t pos = end;
    if (pos == queue->start)
        return;
    size_t parent = PARENT(pos);

    // swap pos with its parent until it satiesfies the heap property.
    while (compare(elmtAt(queue, parent), elmtAt(queue, pos))) {
        swap(queue, pos, parent);

        pos = parent;
        if (pos == queue->start)
            break;
        parent = PARENT(pos);
    }
}

/**
 * @brief Convenience function that fixes a heap in
 *        `queue->start..queue->start + len` which is possibly broken only at
 *        `queue->start`.
 * @param queue The circular queue in which the heap resides.
 * @param compare The comparison function between elements of the queue.
 * @param len The length of the heap in the circular queue.
 */
static inline void siftDown(c11Queue *queue, bool (*compare)(void *, void *),
                            size_t len) {
    size_t pos = queue->start;
    // the loop ends when pos is greater than (or equal to) all its children.
    while (true) {
        // vacuous truth, my beloved.
        if (distFromStart(queue, pos) >= len / 2)
            break;

        size_t largestChild;
        if (2 * distFromStart(queue, pos) + 2 == len) {
            largestChild = LCHILD(pos);
        } else {
            size_t lchild = LCHILD(pos);
            size_t rchild = RCHILD(pos);
            largestChild = compare(elmtAt(queue, lchild), elmtAt(queue, rchild))
                               ? rchild
                               : lchild;
        }

        // if pos isn't smaller than the largest child, we're done.
        if (!compare(elmtAt(queue, pos), elmtAt(queue, largestChild)))
            break;

        swap(queue, pos, largestChild);
        pos = largestChild;
    }
}

/**
 * @brief Convenience function that sorts the items in a queue without memory
 *        allocations or other failure points.
 * @param queue The queue to be sorted.
 * @param compare The comparison function, which should return true if a<b.
 */
static inline void fallbackSort(c11Queue *queue,
                                bool (*compare)(void *, void *)) {
    // HEAPIFY
    size_t i = nextIdx(queue, queue->start);
    while (i != queue->end) {
        // start..i is a valid heap here.
        // we extend it to start..=i and fix it via a sift up.
        siftUp(queue, compare, i);
        i = nextIdx(queue, i);
    }

    // UNHEAPIFY (yes, I just made this name up, and you can't stop me)
    size_t end = prevIdx(queue, queue->end);
    while (end != queue->start) {
        // start..=end is a valid heap here.
        // swap the head with end and sift down the new head, leaving us with a
        // valid heap in start..end and the largest value of start..=end at end.
        swap(queue, queue->start, end);
        siftDown(queue, compare, distFromStart(queue, end));

        end = prevIdx(queue, end);
    }
}

// }}}

// quicksort {{{

/**
 * @brief Data structure that describes the interval `start..end` in a queue.
 */
typedef struct {
    size_t start;
    size_t end;
} QSInterval;

/**
 * @brief Convenience function that reorders the interval such that all elements
 *        before the pivot are smaller than it and vice-versa.
 * @param queue The queue.
 * @param interval The interval to partition.
 * @param compare The comparison function (true iff a<b).
 * @return The index of the pivot.
 */
static inline size_t partition(c11Queue *queue, QSInterval interval,
                               bool (*compare)(void *, void *)) {
    size_t lastElmt = prevIdx(queue, interval.end);
    void *pivot = elmtAt(queue, lastElmt);
    size_t index = interval.start;

    for (size_t i = interval.start; i != lastElmt; i = nextIdx(queue, i)) {
        if (compare(elmtAt(queue, i), pivot)) {
            swap(queue, i, index);
            index = nextIdx(queue, index);
        }
    }
    swap(queue, index, lastElmt);
    return index;
}

void c11Queue_sort(c11Queue *queue, bool (*compare)(void *, void *)) {
    /** @brief stack of (potential) intervals left to sort */
    c11Stack *stack = c11Stack_init(sizeof(QSInterval));
    if (stack == NULL) {
        fallbackSort(queue, compare);
        return;
    }

    if (!c11Stack_push(stack, &((QSInterval){queue->start, queue->end}))) {
        c11Stack_free(stack);
        fallbackSort(queue, compare);
        return;
    }

    while (!c11Stack_isEmpty(stack)) {
        QSInterval *interval = c11Stack_popReturn(stack);
        if (distFromStart(queue, interval->end) -
                distFromStart(queue, interval->start) <=
            1) {
            free(interval);
            continue;
        }

        size_t pivot = partition(queue, *interval, compare);
        if (!c11Stack_push(stack, &((QSInterval){interval->start, pivot})) ||
            !c11Stack_push(
                stack, &((QSInterval){nextIdx(queue, pivot), interval->end}))) {
            c11Stack_free(stack);
            free(interval);
            fallbackSort(queue, compare);
            return;
        }
        free(interval);
    }

    c11Stack_free(stack);
}

// }}}
