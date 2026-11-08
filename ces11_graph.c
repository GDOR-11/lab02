// Arquivo: ces11_graph.c
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#include "ces11_graph.h"
#include "ces11_heap.h"
#include "ces11_linkedlist.h"
#include "ces11_vector.h"
#include "deallocator.h"
#include "utils.h"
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
    c11LinkedList *edges =
        c11ll_init(createClosure(c11g_freeEdge, edge_deallocator));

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

    graph->vertices =
        c11v_init(createClosure(c11g_freeVertex, &graph->vertex_deallocator));

    if (graph->vertices == NULL) {
        free(graph);
        return NULL;
    }

    return graph;
}

void c11g_free(c11Graph *graph) {
    if (graph == NULL)
        return;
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

    if (!c11v_push(graph->vertices, vertex)) {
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

// - `graph` is a graph.
// - `f`, `add` and `comp` are user-provided functions to operate on distance
//   values.
// - `pred[i]` is the `i`-th vertex's predecessor, or NULL if it has never been
//   seen.
// - `dist[i]` is the closest distance found to the `i`-th vertex, or NULL if it
//   has never been seen.
// - `seen` is a min-heap with all vertices to be processed.
// - `seenId[i]` is the id of the `i`-th vertex in `seen`, or undefined if it is
//   not in `seen`.
// - If a vertex has a non-NULL `dist` and isn't in `seen`, it has already been
//   processed and `dist` is its correct smallest distance to the root.
//
// I know I don't use most of the fields here, but I kept them for consistency.
typedef struct DijCtx {
    c11Graph *graph;
    c11Vector *pred;
    c11Vector *dist;
    c11Heap *seen;
    c11Vector *seenId;
    Closure f;
    Closure add;
    Closure comp;
} DijCtx;

// small trick I learned to turn a multi-line macro into a statement.
#define RETURN_IF(context, condition, ...)                                     \
    do {                                                                       \
        if (condition) {                                                       \
            __VA_ARGS__;                                                       \
            c11v_free((context).dist);                                         \
            c11h_free((context).seen);                                         \
            c11v_free((context).seenId);                                       \
            return (DijkstraInfo){NULL, NULL};                                 \
        }                                                                      \
    } while (false)

#define CALL_F(f, egde)                                                        \
    callClosure(f, void *(*)(void *), void *(*)(void *, void *), edge)
#define CALL_ADD(add, a, b)                                                    \
    callClosure(add, void *(*)(void *, void *),                                \
                void *(*)(void *, void *, void *), a, b)
#define CALL_COMP(comp, a, b)                                                  \
    callClosure(comp, bool *(*)(void *, void *),                               \
                bool *(*)(void *, void *, void *), a, b)

// compares the distance values of two nodes.
bool distCmp(void *a, void *b, void *ctx) {
    DijCtx *context = (DijCtx *)ctx;
    void *distA = c11v_at(context->dist, *(size_t *)a);
    void *distB = c11v_at(context->dist, *(size_t *)b);

    if (distA == NULL)
        return false;
    if (distB == NULL)
        return true;

    return CALL_COMP(context->comp, distA, distB);
}

#include <stdio.h>
DijkstraInfo c11g_dijkstra(c11Graph *graph, size_t a, ssize_t b, Closure f,
                           Closure add, Closure comp,
                           Deallocator valueDeallocator, void *zero) {
    if (zero == NULL)
        return (DijkstraInfo){NULL, NULL};

    // a temporary variable I'll use to check if `createBox` returned NULL
    // before using it.
    void *box;

    // allocate the context
    DijCtx ctx = {.graph = graph,
                  .pred = c11v_init(createClosure(free, NULL)),
                  .dist = c11v_init(valueDeallocator),
                  .seenId = c11v_init(createClosure(free, NULL)),
                  .f = f,
                  .add = add,
                  .comp = comp};
    ctx.seen =
        c11h_init(createClosure(free, NULL), createClosure(distCmp, &ctx));

    RETURN_IF(ctx, ctx.dist == NULL || ctx.seenId == NULL || ctx.seen == NULL);

    // initialize pred, dist and seenId.
    for (size_t i = 0; i < c11v_size(graph->vertices); i++) {
        RETURN_IF(ctx, !c11v_push(ctx.pred, NULL) ||
                           !c11v_push(ctx.dist, NULL) ||
                           !c11v_push(ctx.seenId, NULL));
    }

    // initialize root's data.
    c11v_replace(ctx.dist, a, zero);
    box = createBox(a, size_t);
    RETURN_IF(ctx, box == NULL);
    ssize_t id = c11h_push(ctx.seen, box);
    RETURN_IF(ctx, id == -1);
    box = createBox((size_t)id, size_t);
    RETURN_IF(ctx, box == NULL);
    c11v_replace(ctx.seenId, a, box);
    box = createBox(-1, ssize_t);
    RETURN_IF(ctx, box == NULL);
    c11v_replace(ctx.pred, a, box);

    while (c11h_size(ctx.seen) > 0) {
        // get the closest unexplored vertex
        for (size_t i = 0; i < c11v_size(graph->vertices); i++) {
            if (c11v_at(ctx.dist, i) == NULL)
                printf("x ");
            else
                printf("%g ", *(double *)c11v_at(ctx.dist, i));
        }
        putchar('\n');
        size_t curr = *(size_t *)c11h_get(ctx.seen, c11h_espectro(ctx.seen));
        RETURN_IF(ctx, !c11h_killRaissaMaria(ctx.seen));
        c11GVertex *vertex = c11v_at(graph->vertices, curr);
        void *vertexValue = c11v_at(ctx.dist, curr);

        if ((ssize_t)curr == b)
            break;

        // explore all its neighbors / update their distance
        for (c11LLNode **entry = c11ll_head(vertex->edges); entry != NULL;
             entry = c11ll_nextEntry(entry)) {
            c11GEdge *edge = c11ll_getData(entry);


            printf("funptr: %p\n", (void *)f.function);
            double *ddd = ((void *(*)(void *))f.function)(edge->data);
            printf("%lf\n", *ddd);
            free(ddd);


            void *edgeValue = CALL_F(f, edge->data);
            RETURN_IF(ctx, edgeValue == NULL);
            void *candidateValue = CALL_ADD(add, vertexValue, edgeValue);
            RETURN_IF(ctx, candidateValue == NULL);
            void *currentValue = c11v_at(ctx.dist, edge->target);
            if (currentValue == NULL)
                printf("%zu -> %zu :   x <- %lf\n", curr, edge->target, *(double *)edgeValue);
            else
                printf("%zu -> %zu :   %lf <- %lf\n", curr, edge->target, *(double *)currentValue, *(double *)edgeValue);
            free(edgeValue);

            // if the current value is NULL, update it and add to `seen`.
            // else, if the current value isn't smaller, update it.
            // else, do nothing, everything's fine.
            if (currentValue == NULL) {
                c11v_set(ctx.dist, edge->target, candidateValue);
                box = createBox(edge->target, size_t);
                RETURN_IF(ctx, box == NULL);
                ssize_t id = c11h_push(ctx.seen, box);
                RETURN_IF(ctx, id == -1);
                box = createBox((size_t)id, size_t);
                RETURN_IF(ctx, box == NULL);
                c11v_replace(ctx.seenId, edge->target, box);
                box = createBox((ssize_t)curr, ssize_t);
                c11v_replace(ctx.pred, edge->target, box);
            } else if (CALL_COMP(comp, candidateValue, currentValue)) {
                c11v_set(ctx.dist, edge->target, candidateValue);
                c11h_fixElement(ctx.seen,
                                *(size_t *)c11v_at(ctx.seenId, edge->target));
                box = createBox((ssize_t)curr, ssize_t);
                c11v_set(ctx.pred, edge->target, box);
            } else {
                callDeallocator(valueDeallocator, candidateValue);
            }
        }
    }

    c11h_free(ctx.seen);
    c11v_free(ctx.seenId);

    return (DijkstraInfo){ctx.pred, ctx.dist};
}

c11Vector *c11g_minPath(c11Graph *graph, size_t a, size_t b, Closure f,
                        Closure add, Closure comp, Deallocator valueDeallocator,
                        void *zero) {
    DijkstraInfo info =
        c11g_dijkstra(graph, a, b, f, add, comp, valueDeallocator, zero);
    if (info.predecessors == NULL)
        return NULL;
    c11v_free(info.distances);

    c11Vector *reversePath = c11v_init(createClosure(free, NULL));
    if (reversePath == NULL) {
        c11v_free(info.predecessors);
        return NULL;
    }

    if (c11v_at(info.predecessors, b) == NULL) {
        c11v_free(info.predecessors);
        // return an empty vector, as the docs specify.
        return reversePath;
    }

    for (size_t i = 0; i < c11v_size(info.predecessors); i++) {
        printf("%p ", c11v_at(info.predecessors, i));
    }
    putchar('\n');

    for (ssize_t curr = b; curr != -1;
         curr = *(ssize_t *)c11v_at(info.predecessors, curr)) {
        size_t *box = createBox((size_t)curr, size_t);
        if (box == NULL || !c11v_push(reversePath, box)) {
            c11v_free(info.predecessors);
            c11v_free(reversePath);
            return NULL;
        }
    }
    c11v_free(info.predecessors);

    c11v_reverse(reversePath);
    return reversePath;
}
