#include "lists.h"

/**
 * get_dnodeint_at_index - returns the node at a given index
 * @head: pointer to the first node
 * @index: index of the node, starting from 0
 *
 * Return: address of the node, or NULL if it does not exist
 */
dlistint_t *get_dnodeint_at_index(dlistint_t *head, unsigned int index)
{
	dlistint_t *current_node_pointer;
	unsigned int index_counter;

	current_node_pointer = head;
	index_counter = 0;

	while (current_node_pointer != NULL)
	{
		if (index_counter == index)
			return (current_node_pointer);

		current_node_pointer = current_node_pointer->next;
		index_counter++;
	}

	return (NULL);
}
