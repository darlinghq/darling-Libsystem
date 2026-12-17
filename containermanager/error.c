/* Copyright (C) 2026 Lubos Dolezel */

#include "error-private.h"

#include <string.h>

const struct container_error container_error_invalid_parameters = {
	.unlocalized_description = "3→(38) INVALID_PARAMETERS; ",
};

char *container_error_copy_unlocalized_description(const struct container_error *error)
{
	return error ? strdup(error->unlocalized_description) : NULL;
}
