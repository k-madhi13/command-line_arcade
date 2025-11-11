// Program to display the texts in formatted version
#include <stdio.h>

#include "design.h"

void print_design(int len)
{
    // Print the design +----------+
    printf("+");
    for (int i = 0; i < len - 2; i++)
    {
        printf("-");
    }
    printf("+\n");
}
