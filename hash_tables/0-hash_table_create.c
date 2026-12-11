#include "hash_tables.h"
#include <stdlib.h>

/**
 * hash_table_create - creates a hash table
 * @size: size of the array
 *
 * Return: pointer to the new hash table, or NULL if it fails
 */
hash_table_t *hash_table_create(unsigned long int size)
{
	hash_table_t *new_hash_table_pointer;
	unsigned long int index_counter;

	new_hash_table_pointer = malloc(sizeof(hash_table_t));
	if (new_hash_table_pointer == NULL)
		return (NULL);

	new_hash_table_pointer->array = malloc(sizeof(hash_node_t *) * size);
	if (new_hash_table_pointer->array == NULL)
	{
		free(new_hash_table_pointer);
		return (NULL);
	}

	new_hash_table_pointer->size = size;

	for (index_counter = 0; index_counter < size; index_counter++)
		new_hash_table_pointer->array[index_counter] = NULL;

	return (new_hash_table_pointer);
}
