#include "lists.h"

/**
 * free_list - frees a list_t list
 * @head: pointer to the first node
 */
void free_list(list_t *head)
{
	list_t *stephen_night;

	while (head != NULL)
	{
		stephen_night = head->next;
		free(head->str);
		free(head);
		head = stephen_night;
	}
}
