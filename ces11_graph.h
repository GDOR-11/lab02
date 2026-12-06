// Arquivo: ces11_graph.h
//
// [CES-11] T30.4: Lab05
// Gabriel Delai Onzi Ramalho
// 9408
//
// neovim ≈ vim ⋙ emacs (⋙ resto)

#ifndef CES11GRAPH_H
#define CES11GRAPH_H

/**
 * @brief A data structure which associates data with pairs of elements.
 *
 * A graph is composed of vertices and some ordered pairs of vertices ("edges").
 *
 * Graphs can be described by two criteria according to the ownership of their
 * data:
 * - a "vertex owning graph" owns the data it stores in its vertices.
 * - an "edge owning graph" owns the data it stores in its edges.
 * Which options a graph fits in depends on your usage of it. It is up to you to
 * define this. The exact ownership contract expected form you is described on a
 * per-function basis.
 */
typedef struct c11Graph c11Graph;

/**
 * @brief Creates an empty graph (one without vertices or edges).
 * @return An owning pointer to a graph, or NULL on allocation failure.
 */
c11Graph *c11g_init();

#endif
