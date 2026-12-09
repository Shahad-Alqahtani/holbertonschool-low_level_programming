#include <stdlib.h>
#include "lists.h"

/**
 * add_dnodeint_end - adds a new node at the end of a list
 * @head: pointer to the head of the list
 * @n: value to store in the new node
 *
 * Return: address of the new node, or NULL if it failed
 */
dlistint_t *add_dnodeint_end(dlistint_t **head, const int n)
{
	dlistint_t *new_head;
	dlistint_t *new_tail;

	new_head = malloc(sizeof(dlistint_t));
	if (new_head == NULL)
		return (NULL);

	new_head->n = n;
	new_head->next = NULL;

	if (*head == NULL)
	{
		new_head->prev = NULL;
		*head = new_head;
		return (new_head);
	}

	new_tail = *head;
	while (new_tail->next != NULL)
		new_tail = new_tail->next;

	new_head->prev = new_tail;
	new_tail->next = new_head;

	return (new_head);
}
