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
#include <stddef.h>

struct Edge {
    size_t target;
    void *weight;
};

struct Vertex {
    void *data;
    size_t id;
    c11LinkedList *edges;
};

struct c11Graph {
    size_t n;
    size_t m;
    c11Vector *vertices;
};
