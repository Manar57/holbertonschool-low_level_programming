#include <stdlib.h>
#include <string.h>
#include "session.h"

/**
 * session_create - creates a session that owns copies of id and data
 * @id: session id (copied)
 * @uid: user id
 * @data: data buffer (copied)
 * @data_len: size of data in bytes
 *
 * Return: the new session, or NULL on failure
 */
session_t *session_create(const char *id, unsigned int uid,
	const unsigned char *data, size_t data_len)
{
	session_t *s;
	size_t id_size;

	if (!id || (!data && data_len > 0))
		return (NULL);

	s = malloc(sizeof(*s));
	if (!s)
		return (NULL);

	s->id = NULL;
	s->uid = uid;
	s->data = NULL;
	s->data_len = 0;

	id_size = strlen(id) + 1;
	s->id = malloc(id_size);
	if (!s->id)
	{
		session_destroy(s);
		return (NULL);
	}
	memcpy(s->id, id, id_size);

	if (!session_set_data(s, data, data_len))
	{
		session_destroy(s);
		return (NULL);
	}

	return (s);
}

/**
 * session_set_data - replaces the data of a session
 * @s: session
 * @data: new data (copied)
 * @data_len: size of data in bytes
 *
 * Return: 1 on success, 0 on failure (old data is kept)
 */
int session_set_data(session_t *s, const unsigned char *data, size_t data_len)
{
	unsigned char *copy = NULL;

	if (!s || (!data && data_len > 0))
		return (0);

	if (data_len > 0)
	{
		copy = malloc(data_len);
		if (!copy)
			return (0);
		memcpy(copy, data, data_len);
	}

	/* free the old buffer only after the copy: data may point inside it */
	free(s->data);
	s->data = copy;
	s->data_len = data_len;
	return (1);
}

/**
 * session_destroy - frees a session and everything it owns
 * @s: session
 */
void session_destroy(session_t *s)
{
	if (!s)
		return;

	free(s->id);
	free(s->data);
	free(s);
}
