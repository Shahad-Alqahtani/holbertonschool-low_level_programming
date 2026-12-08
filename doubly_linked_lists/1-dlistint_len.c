#include "lists.h"

/**
 * dlistint_len - returns the number of elements in a doubly linked list
 * @h: pointer to the head of the list
 *
 * Return: number of nodes
 */
size_t dlistint_len(const dlistint_t *h)
{
	size_t tom = 0;
	const dlistint_t *jerry = h;

	while (jerry != NULL)
	{
		tom++;
		jerry = jerry->next;
	}

	return (tom);
}
