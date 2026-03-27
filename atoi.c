/**
 * Custom implementation of atoi() - converts a string to an integer.
 *
 * Behavior:
 * - Skips leading whitespace
 * - Handles optional leading '+' or '-'
 * - Reads digits until a non-digit character or end of string
 * - Clamps to INT_MAX / INT_MIN on overflow
 * - Returns 0 for strings with no valid digits
 */

#include "atoi.h"
#include <limits.h>
#include <stddef.h>

int my_atoi(const char *str) {
    if (str == NULL) {
        return 0;
    }

    int i = 0;

    /* Skip leading whitespace */
    while (str[i] == ' ' || str[i] == '\t' || str[i] == '\n' ||
           str[i] == '\r' || str[i] == '\f' || str[i] == '\v') {
        i++;
    }

    /* Determine sign */
    int sign = 1;
    if (str[i] == '-') {
        sign = -1;
        i++;
    } else if (str[i] == '+') {
        i++;
    }

    /* Parse digits, clamp on overflow */
    int result = 0;
    while (str[i] >= '0' && str[i] <= '9') {
        int digit = str[i] - '0';

        /* Check overflow before multiplying */
        if (result > (INT_MAX - digit) / 10) {
            return (sign == 1) ? INT_MAX : INT_MIN;
        }

        result = result * 10 + digit;
        i++;
    }

    return sign * result;
}
