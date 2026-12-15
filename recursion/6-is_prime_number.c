#include "main.h"

/**
 * is_divisible - checks if a number is divisible by a divisor
 * @n: number to check
 * @divisor: possible divisor
 *
 * Return: 1 if divisible, otherwise 0
 */
static int is_divisible(int n, int divisor)
{
	if (divisor > n / divisor)
		return (0);

	if (n % divisor == 0)
		return (1);

	return (is_divisible(n, divisor + 1));
}

/**
 * is_prime_number - checks if a number is prime
 * @n: number to check
 *
 * Return: 1 if prime, otherwise 0
 */
int is_prime_number(int n)
{
	if (n < 2)
		return (0);

	if (is_divisible(n, 2))
		return (0);

	return (1);
}
