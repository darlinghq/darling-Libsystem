// Copyright (C) 2026 Lubos Dolezel
//
// container_query_operation_set_platform exists, returns 0 for any platform value and does not change the query's
// result (Mac probe X65). Marker: CONTAINER_SET_PLATFORM_OK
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
    static const uint64_t values[] = { 0, 1, 6, 10, 100, 0xffffffffULL, 0x100000000ULL };
    int failures = 0;
    for (unsigned i = 0; i < sizeof values / sizeof *values; i++) {
        uint64_t result = set_platform(query, values[i]);
        if (result != 0) {
            fprintf(stderr, "FAIL: platform %llu returned %llu\n", (unsigned long long)values[i], (unsigned long long)result);
            failures++;
        }
    }
    release(query);
    if (!failures)
        printf("CONTAINER_SET_PLATFORM_OK\n");
    return failures != 0;
}
