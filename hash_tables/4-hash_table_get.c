#include "hash_tables.h"
#include <string.h>

/**
 * hash_table_get - retrieves a value associated with a key
 * @ht: the hash table
 * @key: the key to search for
 *
 * Return: the value associated with the key, or NULL if not found
 */
char *hash_table_get(const hash_table_t *ht, const char *key)
{
	unsigned long int index;
	hash_node_t *current_node_pointer;

	if (ht == NULL || key == NULL || key[0] == '\0' ||
	    ht->size == 0 || ht->array == NULL)
		return (NULL);

	index = key_index((const unsigned char *)key, ht->size);
	current_node_pointer = ht->array[index];

	while (current_node_pointer != NULL)
	{
		if (strcmp(current_node_pointer->key, key) == 0)
			return (current_node_pointer->value);

		current_node_pointer = current_node_pointer->next;
	}

	return (NULL);
}
