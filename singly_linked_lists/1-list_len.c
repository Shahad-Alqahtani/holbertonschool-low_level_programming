#include "lists.h"

/**
 * list_len - returns the number of elements in a list
 * @h: pointer to the first node
 *
 * Return: number of nodes
 */
size_t list_len(const list_t *h)
{
	const list_t *stephen_night;
	size_t scream;

	stephen_night = h;
	scream = 0;

	while (stephen_night != NULL)
	{
		scream++;
		stephen_night = stephen_night->next;
	}

	return (scream);
}
