// Arquivo: ces11_graph.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11GRAPH_H
#define CES11GRAPH_H

#include "ces11_vector.h"
#include "closure.h"
#include "deallocator.h"
#include <stddef.h>
#include <sys/types.h>

/**
 * @brief A data structure which associates data with pairs of elements.
 *
 * A graph is composed of vertices and some ordered pairs of vertices ("edges").
 *
 * A "vertex element" is a pointer that can be deallocated via the function
 * `vertex_deallocator` provided at `c11g_init`.
 * An "edge element" is a pointer that can be deallocated via the function
 * `edge_deallocator` provided at `c11g_init`.
 *
 * Each vertex is identified by an id of type `size_t`. The ids always fill an
 * interval starting from 0.
 */
typedef struct c11Graph c11Graph;

/**
 * @brief Creates an empty graph (one without vertices or edges).
 * @param vertex_deallocator The deallocator to use with the graph's vertex
 *        elements.
 * @param edge_deallocator The deallocator to use with the graph's edge
 *        elements.
 * @return An owning pointer to a graph, or NULL on allocation failure.
 */
c11Graph *c11g_init(Deallocator vertex_deallocator,
                    Deallocator edge_deallocator);

/**
 * @brief Deallocates a graph.
 * @param graph A graph, or NULL (in which case nothing is done).
 */
void c11g_free(c11Graph *graph);

/**
 * @brief Inserts a new vertex in a graph, keeping previous ids valid.
 *
 * On allocation failure, the graph is not modified and -1 is returned.
 *
 * No ids are invalidated by calling this function.
 *
 * The returned id, if not -1, will be equal to the amount of vertices in the
 * graph before adding this vertex.
 *
 * @param graph A graph.
 * @param data A vertex element.
 * @return The id of the new vertex, or -1 on allocation failure.
 */
ssize_t c11g_newVertex(c11Graph *graph, void *data);

/**
 * @brief Inserts a new edge in a graph.
 *
 * On allocation failure, the graph is not modified and false is returned.
 *
 * @param graph A graph.
 * @param a A vertex id, the head of the new edge.
 * @param b A vertex id, the tail of the new edge.
 * @param data An edge element.
 * @return Whether memory allocation was successful.
 */
bool c11g_newEdge(c11Graph *graph, size_t a, size_t b, void *data);

/**
 * @brief Retrieves the data of a vertex in a graph.
 * @param graph A graph.
 * @param id A vertex id.
 * @return A reference to the vertex data behind `id`.
 */
void *c11g_getVertex(c11Graph *graph, size_t id);

/**
 * @brief Retrieves the data of an edge in a graph.
 * @param graph A graph.
 * @param a A vertex id, the head of the edge.
 * @param b A vertex id, the tail of the edge.
 * @return A reference to the edge data behind `id`.
 */
void *c11g_getEdge(c11Graph *graph, size_t a, size_t b);

/**
 * @brief Removes a vertex from a graph.
 *
 * This operation may invalidate the id of other vertices (more specifically, it
 * may invalidate the highest id in order to keep them in an interval).
 *
 * @param graph A graph.
 * @param id A vertex id.
 * @return The vertex element previously stored in `id`.
 */
void *c11g_removeVertex(c11Graph *graph, size_t id);

/**
 * @brief Removes an edge from a graph.
 * @param graph A graph.
 * @param a A vertex id, the head of the edge.
 * @param b A vertex id, the tail of the edge.
 * @return The edge element previously stored in `(a,b)`.
 */
void *c11g_removeEdge(c11Graph *graph, size_t a, size_t b);

/** @brief A structure containing computed data from dijkstra's algorithm. */
typedef struct DijkstraInfo {
    /** @brief A vector of `ssize_t`'s with the ids of the predecessors of each
     *         vertex, or -1 at the root, or NULL if unexplored. */
    c11Vector *predecessors;
    /** @brief A vector with the distance values of each vertex, or NULL if
     *         unexplored. */
    c11Vector *distances;
} DijkstraInfo;

/**
 * @brief Generic dijkstra search.
 *
 * If `b` is -1, all vertexes in the connected component of `a` will have their
 * minimum distances from `a` calculated. Otherwise, The search immediately
 * stops the moment that the minimum distance from `a` to `b` is known (and,
 * therefore, the minimum distance of all vertices closer to `a`).
 *
 * A "distance value" is a non-NULL owning pointer to some data that is to be
 * considered as some sort of distance.
 *
 * - `f` should take a reference to an edge's data and return a distance value.
 * - `add` should take two references to distance values and return another one.
 * - `comp` should take two references to distance values and return `true` if
 *   the first is smaller, and `false` otherwise.
 * - `valueDeallocator` must accept NULL (in which case it should do nothing).
 * - `comp(a, add(a, b))` and `comp(b, add(a, b))` should always be true,
 *   otherwise the returned paths will not minimize the `comp` metric. You may
 *   enforce this either via the type you decide to be a distance value or via
 *   what data you allow yourself to insert into the graph before this search.
 * - `f` and `add` may return NULL to signalize allocation failure.
 *
 * `zero` may also be NULL to signalize allocation failure.
 * If any allocation error happens, this function immediately returns
 * `{NULL, NULL}`.
 *
 * @param graph A graph.
 * @param a The starting vertex's id.
 * @param b The target vertex's id, or -1.
 * @param f A function that maps edges into distance values.
 * @param add A function that adds distance values.
 * @param comp A function that compares distance values.
 * @param valueDeallocator A deallocator for distance values. Must accept NULL.
 * @param zero The distance value to be considered as zero.
 * @return The result of the search, or {NULL, NULL} on allocation failure.
 */
DijkstraInfo c11g_dijkstra(c11Graph *graph, size_t a, ssize_t b, Closure f,
                           Closure add, Closure comp,
                           Deallocator valueDeallocator, void *zero);

/** @brief A structure containing relevant data about the minimum path between
 *         two vertices. */
typedef struct MinPathInfo {
    /** @brief All vertices in the min path, containing the start and end. */
    c11Vector *minPath;
    /** @brief The distances of the vertices in `minPath` to the start. */
    c11Vector *distances;
} MinPathInfo;

/**
 * @brief Retrieves the shortest path between two vertices in a graph.
 *
 * Refer to `c11g_dijkstra`'s documentation for specifics on what each parameter
 * should be, exactly.
 *
 * If any allocation error happens, this function immediately returns
 * `{NULL, NULL}`.
 *
 * If there is no path from `a` to `b`, en empty path is returned.
 *
 * The `i`-th element of the returned value is a `size_t` with the id of the
 * `i`-th element in the path from `a` to `b` (starting to count from zero,
 * obviously, we're not animals).
 *
 * @param graph A graph.
 * @param a The starting vertex's id.
 * @param b The target vertex's id.
 * @param f A function that maps edges into distance values.
 * @param add A function that adds distance values.
 * @param comp A function that compares distance values.
 * @param valueDeallocator A deallocator for distance values. Must accept NULL.
 * @param zero The distance value to be considered as zero.
 * @return Information about the min path, or {NULL, NULL} on allocation error.
 */
MinPathInfo c11g_minPath(c11Graph *graph, size_t a, size_t b, Closure f,
                         Closure add, Closure comp,
                         Deallocator valueDeallocator, void *zero);

#endif
