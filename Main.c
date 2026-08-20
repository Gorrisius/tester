#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#include <stdlib.h>

#include "test.h"
#include "strings.h"
int main() {
    set_allocation_functions(malloc, free);
    run_tests();
}
