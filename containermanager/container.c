#include <stdlib.h>

// Stub: no container manager runs under Darling. The signatures of these functions are not established.
//   container_create_or_lookup  returns NULL (no container is created or found).
//   container_copy_path         returns NULL (no container has a path).
//   container_replace           returns NULL (nothing is replaced).
//   container_free_object       does nothing.
// Test: tests/container-manager-functions.c

__attribute__((visibility("default")))
void *container_create_or_lookup(void)
{
	return NULL;
}

__attribute__((visibility("default")))
char *container_copy_path(void)
{
	return NULL;
}

__attribute__((visibility("default")))
void *container_replace(void)
{
	return NULL;
}

__attribute__((visibility("default")))
void container_free_object(void *object)
{
	(void) object;
}
