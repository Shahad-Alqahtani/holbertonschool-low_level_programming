#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * hash_table_set - adds or updates an element in the hash table
 * @ht: the hash table
 * @key: the key
 * @value: the value associated with the key
 *
 * Return: 1 if successful, 0 otherwise
 */
int hash_table_set(hash_table_t *ht, const char *key, const char *value)
{
	unsigned long int index;
	hash_node_t *current_node_pointer;
	hash_node_t *new_node_pointer;
	char *value_copy;
	char *key_copy;

	if (ht == NULL || key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	current_node_pointer = ht->array[index];

	while (current_node_pointer != NULL)
	{
		if (strcmp(current_node_pointer->key, key) == 0)
		{
			value_copy = strdup(value);
			if (value_copy == NULL)
				return (0);

			free(current_node_pointer->value);
			current_node_pointer->value = value_copy;
			return (1);
		}
		current_node_pointer = current_node_pointer->next;
	}

	new_node_pointer = malloc(sizeof(hash_node_t));
	if (new_node_pointer == NULL)
		return (0);

	key_copy = strdup(key);
	if (key_copy == NULL)
	{
		free(new_node_pointer);
		return (0);
	}

	value_copy = strdup(value);
	if (value_copy == NULL)
	{
		free(key_copy);
		free(new_node_pointer);
		return (0);
	}

	new_node_pointer->key = key_copy;
	new_node_pointer->value = value_copy;
	new_node_pointer->next = ht->array[index];
	ht->array[index] = new_node_pointer;

	return (1);
}
