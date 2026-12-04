#include "lists.h"
#include <string.h>

/**
 * add_node - adds a new node at the beginning of a list
 * @head: pointer to the head of the list
 * @str: string to duplicate
 *
 * Return: address of the new node, or NULL if it fails
 */
list_t *add_node(list_t **head, const char *str)
{
	list_t *stephen_night;
	unsigned int scream;

	if (head == NULL || str == NULL)
		return (NULL);

	stephen_night = malloc(sizeof(list_t));
	if (stephen_night == NULL)
		return (NULL);

	stephen_night->str = strdup(str);
	if (stephen_night->str == NULL)
	{
		free(stephen_night);
		return (NULL);
	}

	scream = 0;
	while (str[scream] != '\0')
		scream++;

	stephen_night->len = scream;
	stephen_night->next = *head;
	*head = stephen_night;

	return (stephen_night);
}
