#include "hash_tables.h"
#include <stdlib.h>
#include <string.h>

/**
 * update_value - updates the value of an existing node
 * @node: node to update
 * @value: new value
 *
 * Return: 1 on success, 0 on failure
 */
static int update_value(hash_node_t *node, const char *value)
{
	char *value_copy;

	value_copy = strdup(value);
	if (value_copy == NULL)
		return (0);

	free(node->value);
	node->value = value_copy;

	return (1);
}

/**
 * add_new_node - adds a new node at the beginning
 * @ht: the hash table
 * @key: the key
 * @value: the value
 * @index: index in the array
 *
 * Return: 1 on success, 0 on failure
 */
static int add_new_node(hash_table_t *ht, const char *key,
			const char *value, unsigned long int index)
{
	hash_node_t *new_node_pointer;

	new_node_pointer = malloc(sizeof(hash_node_t));
	if (new_node_pointer == NULL)
		return (0);

	new_node_pointer->key = strdup(key);
	if (new_node_pointer->key == NULL)
	{
		free(new_node_pointer);
		return (0);
	}

	new_node_pointer->value = strdup(value);
	if (new_node_pointer->value == NULL)
	{
		free(new_node_pointer->key);
		free(new_node_pointer);
		return (0);
	}

	new_node_pointer->next = ht->array[index];
	ht->array[index] = new_node_pointer;

	return (1);
}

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

	if (ht == NULL || ht->size == 0 || ht->array == NULL ||
	    key == NULL || key[0] == '\0' || value == NULL)
		return (0);

	index = key_index((const unsigned char *)key, ht->size);
	current_node_pointer = ht->array[index];

	while (current_node_pointer != NULL)
	{
		if (strcmp(current_node_pointer->key, key) == 0)
			return (update_value(current_node_pointer, value));

		current_node_pointer = current_node_pointer->next;
	}

	return (add_new_node(ht, key, value, index));
}
