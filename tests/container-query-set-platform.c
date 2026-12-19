// Copyright (C) 2026 Lubos Dolezel
//
// container_query_operation_set_platform is exported by libsystem_containermanager and can be called on a query with any
// platform value. Its return value is not checked: on macOS 26.7.3 the register that would hold it is left over from an
// earlier call, so the function reads as void. Marker: CONTAINER_SET_PLATFORM_OK
#include <dlfcn.h>
#include <stdint.h>
#include <stdio.h>

int main(void)
{
    void *library = dlopen("/usr/lib/system/libsystem_containermanager.dylib", RTLD_NOW);
    if (!library) {
        fprintf(stderr, "FAIL: %s\n", dlerror());
        return 1;
    }
    void *(*create)(void) = dlsym(library, "container_query_create");
    void (*release)(void *) = dlsym(library, "container_query_free");
    uint64_t (*set_platform)(void *, uint64_t) = dlsym(library, "container_query_operation_set_platform");
    if (!create || !release || !set_platform) {
        fprintf(stderr, "FAIL: container_query_operation_set_platform is not exported\n");
        return 1;
    }

    void *query = create();
    if (!query) {
        fprintf(stderr, "FAIL: container_query_create returned NULL\n");
        return 1;
    }
    static const uint64_t values[] = { 0, 1, 6, 10, 100, 0xffffffffULL, 0x100000000ULL };
    for (unsigned i = 0; i < sizeof values / sizeof *values; i++)
        (void)set_platform(query, values[i]);
    release(query);
    printf("CONTAINER_SET_PLATFORM_OK\n");
    return 0;
}
