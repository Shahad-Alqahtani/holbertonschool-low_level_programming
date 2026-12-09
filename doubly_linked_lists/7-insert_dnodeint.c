#include "lists.h"
#include <stdlib.h>

/**
 * insert_dnodeint_at_index - inserts a node at a given index
 * @h: pointer to the head of the list
 * @idx: index where the new node is inserted
 * @n: value to insert
 *
 * Return: address of the new node, or NULL if it fails
 */
dlistint_t *insert_dnodeint_at_index(dlistint_t **h, unsigned int idx, int n)
{
	dlistint_t *current_node_pointer;
	dlistint_t *new_node_pointer;
	unsigned int index_counter;

	if (h == NULL)
		return (NULL);

	if (idx == 0)
		return (add_dnodeint(h, n));

	current_node_pointer = *h;
	index_counter = 0;

	while (current_node_pointer != NULL && index_counter < idx)
	{
		current_node_pointer = current_node_pointer->next;
		index_counter++;
	}

	if (index_counter != idx)
		return (NULL);

	if (current_node_pointer == NULL)
		return (add_dnodeint_end(h, n));

	new_node_pointer = malloc(sizeof(dlistint_t));
	if (new_node_pointer == NULL)
		return (NULL);

	new_node_pointer->n = n;
	new_node_pointer->prev = current_node_pointer->prev;
	new_node_pointer->next = current_node_pointer;

	current_node_pointer->prev->next = new_node_pointer;
	current_node_pointer->prev = new_node_pointer;

	return (new_node_pointer);
}
