// Arquivo: ces11_graph.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_graph.h"
#include "ces11_linkedlist.h"
#include "ces11_vector.h"
#include "deallocator.h"
#include <stddef.h>
#include <stdlib.h>

// edge {{{

// invariants:
// - an edge belongs to one and only one vertex, its base (therefore, it also
//   belongs to one and only one graph).
// - `data` is an edge element.
// - `target` is a valid vertex id in an edge's graph.
typedef struct c11GEdge {
    void *data;
    size_t target;
} c11GEdge;

/**
 * @brief Creates a new edge.
 *
 * The returned pointer must be deallocated using `c11g_freeEdge`.
 *
 * @param data An edge element.
 * @param target The target vertex's id.
 * @param egde_deallocator The graph's edge deallocator.
 * @return An edge, or NULL on allocation failure.
 */
static c11GEdge *c11g_initEdge(void *data, size_t target,
                               Deallocator *edge_deallocator) {
    c11GEdge *edge = malloc(sizeof(c11GEdge));
    if (edge == NULL) {
        callDeallocator(*edge_deallocator, data);
        return NULL;
    }

    edge->data = data;
    edge->target = target;

    return edge;
}

/**
 * @brief Deallocates an edge.
 * @param edge An edge.
 * @param edge_deallocator The graph's edge deallocator.
 */
static void c11g_freeEdge(c11GEdge *edge, Deallocator *edge_deallocator) {
    callDeallocator(*edge_deallocator, edge->data);
    free(edge);
}

/**
 * @brief Destructures an edge into its properties.
 * @param edge An edge.
 * @return The properties of `edge`.
 */
static c11GEdge c11g_destructureEdge(c11GEdge *edge) {
    c11GEdge copy = *edge;
    free(edge);
    return copy;
}

// }}}

// vertex {{{

// invariants:
// - a vertex belongs to one and only one graph.
// - `data` is a vertex element.
// - `id` is a valid vertex id in a vertex's graph.
// - `edges` is a linked list which holds `c11GEdge`s.
typedef struct c11GVertex {
    void *data;
    size_t id;
    c11LinkedList *edges;
} c11GVertex;

/**
 * @brief Creates a new vertex.
 *
 * The returned pointer must be deallocated using `c11g_freeVertex`.
 *
 * @param data A vertex element.
 * @param id The vertex's id.
 * @param vertex_deallocator The graph's vertex deallocator.
 * @param egde_deallocator the graph's edge deallocator.
 * @return A vertex, or NULL on allocation failure.
 */
static c11GVertex *c11g_initVertex(void *data, size_t id,
                                   Deallocator *vertex_deallocator,
                                   Deallocator *edge_deallocator) {
    c11GVertex *vertex = malloc(sizeof(c11GVertex));
    c11LinkedList *edges = c11ll_init(createDeallocator(
        (void (*)(void *, void *))c11g_freeEdge, edge_deallocator));

    if (vertex == NULL || edges == NULL) {
        free(vertex);
        if (edges != NULL)
            c11ll_free(edges);
        callDeallocator(*vertex_deallocator, data);
        return NULL;
    }
    vertex->data = data;
    vertex->id = id;
    vertex->edges = edges;
    return vertex;
}

/**
 * @brief Deallocates a vertex.
 * @param vertex A vertex.
 * @param vertex_deallocator The graph's vertex deallocator.
 */
static void c11g_freeVertex(c11GVertex *vertex,
                            Deallocator *vertex_deallocator) {
    callDeallocator(*vertex_deallocator, vertex->data);
    c11ll_free(vertex->edges);
    free(vertex);
}

/**
 * @brief Destructures a vertex into its properties.
 * @param vertex A vertex.
 * @return The properties of `vertex`.
 */
static c11GVertex c11g_destructureVertex(c11GVertex *vertex) {
    c11GVertex copy = *vertex;
    free(vertex);
    return copy;
}

// }}}

// invariants:
// - `vertices` is a vector which hols `c11GVertex`s.
// - A vertex's id is its (single) index in `vertices`.
struct c11Graph {
    c11Vector *vertices;
    Deallocator vertex_deallocator;
    Deallocator edge_deallocator;
};

c11Graph *c11g_init(Deallocator vertex_deallocator,
                    Deallocator edge_deallocator) {
    c11Graph *graph = malloc(sizeof(c11Graph));
    if (graph == NULL)
        return NULL;

    graph->vertex_deallocator = vertex_deallocator;
    graph->edge_deallocator = edge_deallocator;

    graph->vertices = c11v_init(createDeallocator(
        (void (*)(void *, void *))c11g_freeVertex, &graph->vertex_deallocator));
    if (graph->vertices == NULL) {
        free(graph);
        return NULL;
    }

    return graph;
}

void c11g_free(c11Graph *graph) {
    // This one line is doing so much I almost felt like I was programming in a
    // higher-level version of C.
    c11v_free(graph->vertices);
    free(graph);
}

ssize_t c11g_newVertex(c11Graph *graph, void *data) {
    size_t id = c11v_size(graph->vertices);

    c11GVertex *vertex = c11g_initVertex(data, id, &graph->vertex_deallocator,
                                         &graph->edge_deallocator);
    if (vertex == NULL) {
        callDeallocator(graph->vertex_deallocator, data);
        return -1;
    }

    if (c11v_push(graph->vertices, vertex) == NULL) {
        callDeallocator(graph->vertex_deallocator, data);
        c11g_freeVertex(vertex, &graph->vertex_deallocator);
        return -1;
    }

    return id;
}

bool c11g_newEdge(c11Graph *graph, size_t a, size_t b, void *data) {
    c11GEdge *edge = c11g_initEdge(data, b, &graph->edge_deallocator);
    if (edge == NULL)
        return false;

    c11GVertex *head = c11v_at(graph->vertices, a);
    if (c11ll_push(head->edges, edge) == NULL)
        return false;

    return true;
}

void *c11g_getVertex(c11Graph *graph, size_t id) {
    c11GVertex *vertex = c11v_at(graph->vertices, id);
    return vertex->data;
}

void *c11g_getEdge(c11Graph *graph, size_t a, size_t b) {
    c11GVertex *head = c11v_at(graph->vertices, a);
    for (c11LLNode **entry = c11ll_head(head->edges); *entry != NULL;
         entry = c11ll_nextEntry(entry)) {
        c11GEdge *edge = c11ll_getData(entry);
        if (edge->target == b)
            return edge->data;
    }
    return NULL;
}

void *c11g_removeVertex(c11Graph *graph, size_t id) {
    size_t oldLast = c11v_size(graph->vertices) - 1;

    c11GVertex *removed = c11v_swapRemove(graph->vertices, id);
    c11GVertex destructured = c11g_destructureVertex(removed);
    c11ll_free(destructured.edges);
    void *removedData = destructured.data;

    for (size_t i = 0; i < oldLast; i++) {
        c11GVertex *vertex = c11v_at(graph->vertices, i);
        c11LLNode **entry = c11ll_head(vertex->edges);
        while (*entry != NULL) {
            c11GEdge *edge = c11ll_getData(entry);
            if (edge->target == id) {
                c11ll_remove(vertex->edges, entry);
                continue;
            }
            if (edge->target == oldLast)
                edge->target = id;
            entry = c11ll_nextEntry(entry);
        }
    }

    return removedData;
}

void *c11g_removeEdge(c11Graph *graph, size_t a, size_t b) {
    c11GVertex *head = c11v_at(graph->vertices, a);
    for (c11LLNode **entry = c11ll_head(head->edges); *entry != NULL;
         entry = c11ll_nextEntry(entry)) {
        c11GEdge *edge = c11ll_getData(entry);
        if (edge->target == b) {
            c11ll_remove(head->edges, entry);
            return c11g_destructureEdge(edge).data;
        }
    }
    return NULL;
}
