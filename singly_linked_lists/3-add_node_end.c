#include "lists.h"
#include <string.h>

/**
 * add_node_end - adds a new node at the end of a list
 * @head: pointer to the head of the list
 * @str: string to duplicate
 *
 * Return: address of the new node, or NULL if it fails
 */
list_t *add_node_end(list_t **head, const char *str)
{
	list_t *stephen_night;
	list_t *current;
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
	stephen_night->next = NULL;

	if (*head == NULL)
	{
		*head = stephen_night;
		return (stephen_night);
	}

	current = *head;
	while (current->next != NULL)
		current = current->next;

	current->next = stephen_night;

	return (stephen_night);
}
