/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Lubos Dolezel */

#ifndef DARLING_CONTAINER_QUERY_PRIVATE_H
#define DARLING_CONTAINER_QUERY_PRIVATE_H

#include <stdint.h>
#include <sys/types.h>
#include <xpc/xpc.h>

struct container_error;
struct container_object;
struct container_query;

struct container_query *container_query_create(void);
void container_query_free(struct container_query *query);
void container_query_operation_set_flags(struct container_query *query, uint64_t flags);
void container_query_set_class(struct container_query *query, uint64_t container_class);
void container_query_set_identifiers(struct container_query *query, xpc_object_t identifiers);
uint64_t container_query_operation_set_platform(struct container_query *query, uint64_t platform);
void container_query_set_persona_unique_string(struct container_query *query, const char *persona);
const struct container_error *container_query_get_last_error(const struct container_query *query);

/* The query owns the returned object. Use container_copy_object to keep an
 * independently owned result after freeing the query. */
struct container_object *container_query_get_single_result(struct container_query *query);
const char *container_get_identifier(const struct container_object *object);
uint64_t container_get_class(const struct container_object *object);
uid_t container_get_uid(const struct container_object *object);
const char *container_get_path(const struct container_object *object);
char *container_copy_path(struct container_object *object);
struct container_object *container_copy_object(const struct container_object *object);
void container_free_object(struct container_object *object);

#endif
