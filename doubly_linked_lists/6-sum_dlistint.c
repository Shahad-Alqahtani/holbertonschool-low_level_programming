#include "lists.h"

/**
 * sum_dlistint - returns the sum of all values in a list
 * @head: pointer to the first node
 *
 * Return: sum of all values, or 0 if the list is empty
 */
int sum_dlistint(dlistint_t *head)
{
	dlistint_t *current_node_pointer;
	int sum_variable;

	current_node_pointer = head;
	sum_variable = 0;

	while (current_node_pointer != NULL)
	{
		sum_variable += current_node_pointer->n;
		current_node_pointer = current_node_pointer->next;
	}

	return (sum_variable);
}
