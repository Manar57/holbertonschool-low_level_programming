#include <stdlib.h>
#include <string.h>
#include "store.h"

/**
 * store_init - initializes an empty store
 * @st: store
 */
void store_init(store_t *st)
{
	if (st)
		st->head = NULL;
}

/**
 * node_create - creates a list node for a session
 * @s: session
 *
 * Return: the new node, or NULL on failure
 */
static node_t *node_create(session_t *s)
{
	node_t *n = malloc(sizeof(*n));

	if (!n)
		return (NULL);
	n->sess = s;
	n->next = NULL;
	return (n);
}

/**
 * store_add - adds a session, the store takes ownership of it
 * @st: store
 * @s: session, destroyed here if it cannot be added
 *
 * Return: 1 on success, 0 on failure
 */
int store_add(store_t *st, session_t *s)
{
	node_t *n, *cur;

	if (!s)
		return (0);

	if (!st || !s->id)
	{
		session_destroy(s);
		return (0);
	}

	for (cur = st->head; cur; cur = cur->next)
	{
		/* already owned by the store: must not destroy it */
		if (cur->sess == s)
			return (0);
		if (strcmp(cur->sess->id, s->id) == 0)
		{
			session_destroy(s);
			return (0);
		}
	}

	n = node_create(s);
	if (!n)
	{
		session_destroy(s);
		return (0);
	}

	n->next = st->head;
	st->head = n;
	return (1);
}

/**
 * store_get - finds a session by id
 * @st: store
 * @id: session id
 *
 * Return: session still owned by the store, or NULL
 */
session_t *store_get(store_t *st, const char *id)
{
	node_t *cur;

	if (!st || !id)
		return (NULL);

	for (cur = st->head; cur; cur = cur->next)
	{
		if (strcmp(cur->sess->id, id) == 0)
			return (cur->sess);
	}
	return (NULL);
}

/**
 * store_delete - removes a session by id
 * @st: store
 * @id: session id
 * @out: if not NULL, receives the session and the caller must destroy it,
 * otherwise the session is destroyed here
 *
 * Return: 1 if deleted, 0 if not found
 */
int store_delete(store_t *st, const char *id, session_t **out)
{
	node_t *cur, *prev = NULL;

	if (out)
		*out = NULL;

	if (!st || !id)
		return (0);

	for (cur = st->head; cur; prev = cur, cur = cur->next)
	{
		if (strcmp(cur->sess->id, id) != 0)
			continue;

		if (prev)
			prev->next = cur->next;
		else
			st->head = cur->next;

		if (out)
			*out = cur->sess;
		else
			session_destroy(cur->sess);

		free(cur);
		return (1);
	}

	return (0);
}

/**
 * store_destroy - frees all nodes and sessions
 * @st: store
 */
void store_destroy(store_t *st)
{
	node_t *cur, *next;

	if (!st)
		return;

	for (cur = st->head; cur; cur = next)
	{
		next = cur->next;
		session_destroy(cur->sess);
		free(cur);
	}
	st->head = NULL;
}
