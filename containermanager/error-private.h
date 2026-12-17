/* Copyright (C) 2026 Lubos Dolezel */

#ifndef DARLING_CONTAINER_ERROR_PRIVATE_H
#define DARLING_CONTAINER_ERROR_PRIVATE_H

struct container_error {
	const char *unlocalized_description;
};

__attribute__((visibility("hidden")))
extern const struct container_error container_error_invalid_parameters;

char *container_error_copy_unlocalized_description(const struct container_error *error);

#endif
