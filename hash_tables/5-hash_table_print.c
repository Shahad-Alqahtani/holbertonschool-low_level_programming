#include "hash_tables.h"
#include <stdio.h>

/**
 * hash_table_print - prints a hash table
 * @ht: the hash table to print
 */
void hash_table_print(const hash_table_t *ht)
{
	unsigned long int index_counter;
	hash_node_t *current_node_pointer;
	int first_entry;

	if (ht == NULL)
		return;

	first_entry = 1;
	printf("{");

	for (index_counter = 0; index_counter < ht->size; index_counter++)
	{
		current_node_pointer = ht->array[index_counter];

		while (current_node_pointer != NULL)
		{
			if (first_entry == 0)
				printf(", ");

			printf("'%s': '%s'", current_node_pointer->key,
			       current_node_pointer->value);

			first_entry = 0;
			current_node_pointer = current_node_pointer->next;
		}
	}

	printf("}\n");
}
