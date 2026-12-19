/* SPDX-License-Identifier: GPL-3.0-only */
/* Copyright (C) 2026 Lubos Dolezel */

#ifndef DARLING_CONTAINER_QUERY_PRIVATE_H
#define DARLING_CONTAINER_QUERY_PRIVATE_H

#include <stdint.h>
#include <xpc/xpc.h>

struct container_error;
struct container_query;

struct container_query *container_query_create(void);
void container_query_free(struct container_query *query);
void container_query_operation_set_flags(struct container_query *query, uint64_t flags);
void container_query_set_class(struct container_query *query, uint64_t container_class);
void container_query_set_identifiers(struct container_query *query, xpc_object_t identifiers);
uint64_t container_query_operation_set_platform(struct container_query *query, uint64_t platform);
void container_query_set_persona_unique_string(struct container_query *query, const char *persona);
const struct container_error *container_query_get_last_error(const struct container_query *query);
void *container_query_get_single_result(struct container_query *query, ...);

#endif
