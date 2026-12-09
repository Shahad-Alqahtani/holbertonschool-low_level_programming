#include "lists.h"
#include <stdlib.h>

/**
 * delete_dnodeint_at_index - deletes a node at a given index
 * @head: pointer to the head of the list
 * @index: index of the node to delete
 *
 * Return: 1 if successful, -1 if it fails
 */
int delete_dnodeint_at_index(dlistint_t **head, unsigned int index)
{
	dlistint_t *current_node_pointer;
	unsigned int index_counter;

	if (head == NULL || *head == NULL)
		return (-1);

	current_node_pointer = *head;
	index_counter = 0;

	while (current_node_pointer != NULL && index_counter < index)
	{
		current_node_pointer = current_node_pointer->next;
		index_counter++;
	}

	if (current_node_pointer == NULL)
		return (-1);

	if (current_node_pointer->prev != NULL)
		current_node_pointer->prev->next = current_node_pointer->next;
	else
		*head = current_node_pointer->next;

	if (current_node_pointer->next != NULL)
		current_node_pointer->next->prev = current_node_pointer->prev;

	free(current_node_pointer);

	return (1);
}
