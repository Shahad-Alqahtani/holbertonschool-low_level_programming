#include <stdlib.h>
#include "lists.h"

/**
 * free_dlistint - frees a doubly linked list
 * @head: pointer to the first node
 */
void free_dlistint(dlistint_t *head)
{
	dlistint_t *current_node_pointer;
	dlistint_t *next_node_pointer;

	current_node_pointer = head;

	while (current_node_pointer != NULL)
	{
		next_node_pointer = current_node_pointer->next;
		free(current_node_pointer);
		current_node_pointer = next_node_pointer;
	}
}
