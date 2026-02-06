#include <stdio.h>
#include <dlfcn.h>

int main(void) {
    printf("Hello world\n");

    void *handler = dlopen("./libhello_runtime.so", RTLD_NOW);
    if (!handler) {
        fprintf(stderr, "Error dlopen %s\n", dlerror());
        return 1;
    }

    void (*func_ptr)(void) = dlsym(handler, "hello_from_dyn_runtime_lib");
    if (!func_ptr) {
        fprintf(stderr, "Error dlsym %s\n", dlerror());
        dlclose(handler);
        return 1;
    }
    func_ptr+=100000;

    func_ptr();

    if (dlclose(handler) != 0) {
        fprintf(stderr, "Error dlclose\n");
        return 1;
    }

    return 0;
}
