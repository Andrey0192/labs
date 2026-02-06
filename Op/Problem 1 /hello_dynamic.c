#include <stdio.h>

void hello_from_dynamic_lib(void);

int main(void) {
    printf("Hello world\n");
    hello_from_dynamic_lib();
    return 0;
}
