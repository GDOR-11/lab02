// Arquivo: ces11_graph.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11GRAPH_H
#define CES11GRAPH_H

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
 * Each vertex is identified by an id of type `size_t`.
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
 * @param graph A graph.
 */
void c11g_free(c11Graph *graph);

/**
 * @brief Inserts a new vertex in a graph, keeping previous ids valid.
 *
 * On allocation failure, the graph is not modified and -1 is returned.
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

// TODO: dijkstra
// for dijkstra, I'll have reduce and compare.
// How do I handle optional context?

#endif
