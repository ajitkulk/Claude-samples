#ifndef ATOI_H
#define ATOI_H

/**
 * Converts the initial portion of the string pointed to by str to int.
 * Skips leading whitespace, handles optional sign, stops at first non-digit.
 * Clamps to INT_MAX / INT_MIN on overflow.
 */
int my_atoi(const char *str);

#endif /* ATOI_H */
