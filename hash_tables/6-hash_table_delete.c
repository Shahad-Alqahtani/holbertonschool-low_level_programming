#include "hash_tables.h"
#include <stdlib.h>

/**
 * free_nodes - frees all nodes in a linked list
 * @head: the first node
 */
static void free_nodes(hash_node_t *head)
{
	hash_node_t *current_node_pointer;
	hash_node_t *next_node_pointer;

	current_node_pointer = head;

	while (current_node_pointer != NULL)
	{
		next_node_pointer = current_node_pointer->next;

		free(current_node_pointer->key);
		free(current_node_pointer->value);
		free(current_node_pointer);

		current_node_pointer = next_node_pointer;
	}
}

/**
 * hash_table_delete - deletes a hash table
 * @ht: the hash table to delete
 */
void hash_table_delete(hash_table_t *ht)
{
	unsigned long int index_counter;

	if (ht == NULL)
		return;

	for (index_counter = 0; index_counter < ht->size; index_counter++)
		free_nodes(ht->array[index_counter]);

	free(ht->array);
	free(ht);
}
