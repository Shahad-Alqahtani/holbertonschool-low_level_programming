#include "lists.h"
#include <stdio.h>

/**
 * print_list - prints all elements of a list_t list
 * @h: pointer to the first node
 *
 * Return: number of nodes
 */
size_t print_list(const list_t *h)
{
	const list_t *stephen_night;
	size_t scream;

	stephen_night = h;
	scream = 0;

	while (stephen_night != NULL)
	{
		if (stephen_night->str == NULL)
			printf("[0] (nil)\n");
		else
			printf("[%u] %s\n", stephen_night->len,
			       stephen_night->str);

		scream++;
		stephen_night = stephen_night->next;
	}

	return (scream);
}
