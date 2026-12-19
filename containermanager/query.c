/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Lubos Dolezel */

#include "error-private.h"
#include "query-private.h"

#include <errno.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

enum { container_class_max = 14 };

static const struct container_error undefined_container_class = {
	.unlocalized_description = "3→(20) UNDEFINED_CONTAINER_CLASS; ",
};

enum { ordinary_app_container_class = 2, enrollment_identifier_limit = 256 };

static const char admitted_data_path[] = "/private/var/db/darling/container-data/Data";
extern const char *const CONTAINER_PERSONA_PRIMARY;
extern int __darling_container_lookup_startup_data(const char *identifier, uint32_t length, uint32_t *guest_uid) __attribute__((weak_import));

static const struct container_error xpc_invalid_reply = {
	.unlocalized_description = "2→(51) XPC_INVALID_REPLY; ",
};

static const struct container_error not_entitled_for_operation = {
	.unlocalized_description = "3→(55) NOT_ENTITLED_FOR_OPERATION; ",
};

struct container_object {
	char *identifier;
	uint32_t guest_uid;
	bool path_materialized;
};

struct container_query {
	uint64_t container_class;
	uint64_t flags;
	xpc_object_t identifiers;
	char *persona;
	const struct container_error *last_error;
	struct container_object *result;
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
	container_free_object(query->result);
	free(query);
}

void container_query_operation_set_flags(struct container_query *query, uint64_t flags)
{
	query->flags = flags;
}

void container_query_set_class(struct container_query *query, uint64_t container_class)
{
	if (!container_class || container_class > container_class_max) {
		query->last_error = &undefined_container_class;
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

/* Evidence: Mac probe X65: returns 0 for every platform value and leaves the query's behaviour unchanged. */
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


static const char *single_identifier(xpc_object_t identifiers)
{
	if (!identifiers)
		return NULL;

	if (xpc_get_type(identifiers) == XPC_TYPE_ARRAY) {
		if (xpc_array_get_count(identifiers) != 1)
			return NULL;
		identifiers = xpc_array_get_value(identifiers, 0);
	}
	if (xpc_get_type(identifiers) != XPC_TYPE_STRING)
		return NULL;
	return xpc_string_get_string_ptr(identifiers);
}

static struct container_object *create_object(const char *identifier, uint32_t uid, bool path_materialized)
{
	struct container_object *object = calloc(1, sizeof(*object));
	if (!object)
		return NULL;

	object->identifier = strdup(identifier);
	if (!object->identifier) {
		free(object);
		return NULL;
	}
	object->guest_uid = uid;
	object->path_materialized = path_materialized;
	return object;
}

struct container_object *container_query_get_single_result(struct container_query *query)
{
	if (!query)
		return NULL;
	if (query->container_class != ordinary_app_container_class) {
		query->last_error = query->container_class ? &xpc_invalid_reply : &container_error_invalid_parameters;
		return NULL;
	}

	const char *identifier = single_identifier(query->identifiers);
	size_t length = identifier ? strlen(identifier) : 0;
	if (length == 0 || length >= enrollment_identifier_limit || query->flags != 0 ||
		(query->persona && strcmp(query->persona, CONTAINER_PERSONA_PRIMARY) != 0)) {
		query->last_error = &container_error_invalid_parameters;
		return NULL;
	}

	/* GUESS: a runtime without the startup-data helper reports the documented XPC_INVALID_REPLY failure. */
	if (!__darling_container_lookup_startup_data) {
		query->last_error = &xpc_invalid_reply;
		return NULL;
	}

	uint32_t uid = 0;
	int status = __darling_container_lookup_startup_data(identifier, (uint32_t)length, &uid);
	if (status != 0) {
		query->last_error = (status == EPERM || status == EACCES || status == ENOENT)
			? &not_entitled_for_operation : &xpc_invalid_reply;
		return NULL;
	}

	if (!query->result)
		query->result = create_object(identifier, uid, false);
	query->last_error = query->result ? NULL : &xpc_invalid_reply;
	return query->result;
}

const char *container_get_identifier(const struct container_object *object)
{
	return object ? object->identifier : NULL;
}

uint64_t container_get_class(const struct container_object *object)
{
	return object ? ordinary_app_container_class : 0;
}

uid_t container_get_uid(const struct container_object *object)
{
	return object ? object->guest_uid : 0;
}

const char *container_get_path(const struct container_object *object)
{
	return object && object->path_materialized ? admitted_data_path : NULL;
}

char *container_copy_path(struct container_object *object)
{
	if (!object)
		return NULL;

	char *path = strdup(admitted_data_path);
	if (path)
		object->path_materialized = true;
	return path;
}

struct container_object *container_copy_object(const struct container_object *object)
{
	return object ? create_object(object->identifier, object->guest_uid, object->path_materialized) : NULL;
}

void container_free_object(struct container_object *object)
{
	if (object) {
		free(object->identifier);
		free(object);
	}
}
