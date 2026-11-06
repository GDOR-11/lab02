// i know this is weird, but I want to test the static functions and inner
// structure of c11Map
#include "../ces11_bst.c"
#include "../utils.h"
#include <assert.h>
#include <stdio.h>

void testCompare(unsigned int a, unsigned int b) {
    c11Map *map = c11Map_init(sizeof(unsigned int), sizeof(unsigned int), NULL);

    if (a == b) {
        assert(compare(map, &a, &b) == 0);
    } else if (a > b) {
        assert(compare(map, &a, &b) > 0);
        assert(compare(map, &b, &a) < 0);
    } else {
        assert(compare(map, &a, &b) < 0);
        assert(compare(map, &b, &a) > 0);
    }

    c11Map_free(map);
}

size_t _assertStructureInner(c11MapNode *node, char *structure, size_t start) {
    char ch;
    int readChars;
    sscanf(structure + start, " %c%n", &ch, &readChars);
    if (ch == 'x') {
        assert(node == NULL);
        return start + readChars;
    }
    assert(node != NULL);

    int key;
    int value;
    sscanf(structure + start, "%d%c%d%n", &key, &ch, &value, &readChars);
    start += readChars;

    assert(*(int *)node->key == key);
    assert(*(int *)node->value == value);
    start = _assertStructureInner(node->left, structure, start);
    start = _assertStructureInner(node->right, structure, start);

    return start;
}
// structure should be of the form "3,1  1,2 x 2,3xx  x" for the tree:
//        1
//    2       x
//  x   3
//     x x
// where x represents NULL.
// spaces are only mandatory to separate numbers (for obvious reasons), they are
// optional everywhere else.
void assertStructure(c11Map *map, char *structure) {
    _assertStructureInner(map->root, structure, 0);
}

void testRemove(c11Map *map, int key, int value, char *structure) {
    int *oldValue = (int *)c11Map_remove(map, createReference(key, int));
    assert(*oldValue == value);
    free(oldValue);
    assertStructure(map, structure);
}

void *increment(void *x) {
    (*(int *)x)++;
    return x;
}

void *append([[maybe_unused]] void *key, void *value, void *acc) {
    return srprintf(acc, " %d", *(int *)value);
}

// the default doesn't work for signed integers
int compareInt(void *a, void *b) { return *(int *)a - *(int *)b; }

int main() {
    testCompare(0, 0);
    testCompare(0, 1);
    testCompare(0, 256);
    testCompare(1, 256);

    c11Map *map = c11Map_init(sizeof(int), sizeof(int), compareInt);
    assertStructure(map, "x");

    // get element (empty map).
    assert(c11Map_get(map, createReference(0, int)) == NULL);

    // remove element (empty map).
    assert(c11Map_remove(map, createReference(0, int)) == NULL);
    assertStructure(map, "x");

    // getOrSet element (empty map).
    assert(*(int *)c11Map_getOrSet(map, createBox(0, int), createBox(1, int)) ==
           1);
    assertStructure(map, "0,1xx");

    // getOrSet element (exists at root).
    assert(*(int *)c11Map_getOrSet(map, createBox(0, int), createBox(2, int)) ==
           1);
    assertStructure(map, "0,1xx");

    // sucked (sugou) to write full tests for getOrSet, it uses the same
    // functions as the other ones for traversal and node creation.

    // remove element (exists at root, no children).
    testRemove(map, 0, 1, "x");

    // set element (empty map).
    c11Map_set(map, createBox(0, int), createBox(1, int));
    assertStructure(map, "0,1xx");

    // get element (exists at root).
    assert(*(int *)c11Map_get(map, createReference(0, int)) == 1);

    // edit element through get.
    *(int *)c11Map_get(map, createReference(0, int)) = 3;
    assert(*(int *)c11Map_get(map, createReference(0, int)) == 3);
    assertStructure(map, "0,3xx");

    // get element (doesn't exist, map only with root).
    assert(c11Map_get(map, createReference(1, int)) == NULL);

    // set element (exists at root).
    c11Map_set(map, createBox(0, int), createBox(2, int));
    assertStructure(map, "0,2xx");

    // map element (empty map).
    testRemove(map, 0, 2, "x");
    c11Map_mapOrSet(map, createBox(0, int), increment, createBox(1, int));
    assertStructure(map, "0,1xx");

    // map element (exists at root).
    c11Map_mapOrSet(map, createBox(0, int), increment, createBox(0, int));
    assertStructure(map, "0,2xx");

    // map element (doesn't exist, must traverse).
    c11Map_mapOrSet(map, createBox(3, int), increment, createBox(0, int));
    assertStructure(map, "0,2 x 3,0xx");

    // map element (exists after root).
    c11Map_mapOrSet(map, createBox(3, int), increment, createBox(-1, int));
    assertStructure(map, "0,2 x 3,1xx");

    // set element (doesn't exist, must traverse).
    c11Map_set(map, createBox(1, int), createBox(3, int));
    assertStructure(map, "0,2  x  3,1 1,3xx x");

    // get element (exists after root).
    assert(*(int *)c11Map_get(map, createReference(3, int)) == 1);

    // get element (doesn't exist, must traverse).
    assert(c11Map_get(map, createReference(2, int)) == NULL);

    // set element (exists after root).
    c11Map_set(map, createBox(3, int), createBox(4, int));
    assertStructure(map, "0,2  x  3,4 1,3xx x");

    // remove element (exists at root, one child).
    testRemove(map, 0, 2, "3,4 1,3xx x");

    // remove element (exists after root, no children).
    testRemove(map, 1, 3, "3,4 xx");

    // remove element (exists after root, one child).
    c11Map_set(map, createBox(-1, int), createBox(1, int));
    c11Map_set(map, createBox(0, int), createBox(2, int));
    assertStructure(map, "3,4  -1,1 x 0,2xx  x");
    testRemove(map, -1, 1, "3,4 0,2xx x");

    // map traversal
    c11Map_set(map, createBox(4, int), createBox(3, int));
    c11Map_set(map, createBox(2, int), createBox(1, int));
    c11Map_set(map, createBox(1, int), createBox(0, int));
    assertStructure(map, "3,4   0,2  x  2,1 1,0xx x   4,3  x  x");
    char *str = c11Map_reduce(map, append, createCopy("map:", 5));
    assert(strcmp(str, "map: 4 2 1 0 3") == 0);
    free(str);

    // remove element (exists at root, both children).
    testRemove(map, 3, 4, "2,1  0,2 x 1,0xx  4,3 x x");

    // remove element (exists after root, both children).
    c11Map_set(map, createBox(-1, int), createBox(4, int));
    c11Map_set(map, createBox(-2, int), createBox(5, int));
    assertStructure(map, "2,1   0,2  -1,4 -2,5xx x  1,0 x x   4,3  x  x");
    testRemove(map, 0, 2, "2,1  -1,4 -2,5xx 1,0xx  4,3 x x");

    c11Map_free(map);
}
