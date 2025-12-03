#include "apc.h"

/*
 * Function: addition
 * ------------------
 * Adds two big integers stored as doubly linked lists.
 *
 * Parameters:
 *   head1, tail1 : pointers to the first and last node of operand1
 *   head2, tail2 : pointers to the first and last node of operand2
 *   headR, tailR : pointers to the result list (will be filled with sum)
 *
 * Example:
 *   123 (head1→1→2→3) + 789 (head2→7→8→9)
 *   Result: 912 (headR→9→1→2)
 */
int addition(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    // Start from the least significant digit (tail)
    Dlist *temp1 = *tail1, *temp2 = *tail2;
    int carry = 0;

    // Continue until both lists are processed and no carry remains
    while (temp1 || temp2 || carry)
    {
        int d1 = 0, d2 = 0;

        // Take digit from operand1 if available
        if (temp1)
        {
            d1 = temp1->data;
            temp1 = temp1->prev;   // move left
        }

        // Take digit from operand2 if available
        if (temp2)
        {
            d2 = temp2->data;
            temp2 = temp2->prev;   // move left
        }

        // Calculate sum of digits + carry
        int sum = d1 + d2 + carry;

        // Insert result digit at the front of result list
        dl_insert_first(headR, tailR, sum % 10);

        // Carry for next iteration
        carry = sum / 10;
    }
    return 0;
}
