#include "../utils.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#define SOME_MACRO 37

int main(void) {
    assert(strcmp("a37b", "a" STRINGIFY(SOME_MACRO) "b") == 0);

    char *str = saprintf("string: %d %g %s", 36, 21.75, "a" STRINGIFY(42) "b");
    assert(strcmp(str, "string: 36 21.75 a42b") == 0);

    str = srprintf(str, " append: %d %g %s", 35, 20.25, STRINGIFY("abc"));
    assert(strcmp(str, "string: 36 21.75 a42b "
                       "append: 35 20.25 \"abc\"") == 0);

    free(str);
}
