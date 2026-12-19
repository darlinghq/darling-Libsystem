/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Lubos Dolezel */

#include "error-private.h"
#include "query-private.h"

#include <stdlib.h>
#include <string.h>

struct container_query {
	uint64_t container_class;
	uint64_t flags;
	xpc_object_t identifiers;
	char *persona;
	const struct container_error *last_error;
};

struct container_query *container_query_create(void)
{
	return calloc(1, sizeof(struct container_query));
}

void container_query_free(struct container_query *query)
{
	if (!query)
		return;

	if (query->identifiers)
		xpc_release(query->identifiers);
	free(query->persona);
	free(query);
}

void container_query_operation_set_flags(struct container_query *query, uint64_t flags)
{
	query->flags = flags;
}

void container_query_set_class(struct container_query *query, uint64_t container_class)
{
	if (!container_class) {
		query->last_error = &container_error_invalid_parameters;
		return;
	}
	query->container_class = container_class;
}

void container_query_set_identifiers(struct container_query *query, xpc_object_t identifiers)
{
	xpc_type_t type = identifiers ? xpc_get_type(identifiers) : NULL;
	if (type != XPC_TYPE_STRING && type != XPC_TYPE_ARRAY) {
		query->last_error = &container_error_invalid_parameters;
		return;
	}

	xpc_retain(identifiers);
	if (query->identifiers)
		xpc_release(query->identifiers);
	query->identifiers = identifiers;
}

/* The call is accepted for every platform value and changes nothing. macOS 26.7.3 leaves the result register unset after it, so
 * its result is not something callers can use; this returns 0. */
uint64_t container_query_operation_set_platform(struct container_query *query, uint64_t platform)
{
	(void) query;
	(void) platform;
	return 0;
}

void container_query_set_persona_unique_string(struct container_query *query, const char *persona)
{
	if (!persona) {
		query->last_error = &container_error_invalid_parameters;
		return;
	}

	char *copy = strdup(persona);
	if (!copy)
		return;

	free(query->persona);
	query->persona = copy;
}

const struct container_error *container_query_get_last_error(const struct container_query *query)
{
	return query->last_error;
}

// Stub: no container manager runs under Darling, so no query has a result. Returns NULL; a query that was
// given invalid parameters keeps its error. The parameters beyond the query are not established.
// Test: tests/container-query-single-result.c
void *container_query_get_single_result(struct container_query *query, ...)
{
	(void) query;
	return NULL;
}
