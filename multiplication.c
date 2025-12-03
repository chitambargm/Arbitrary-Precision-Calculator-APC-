#include "apc.h"

/*
 * Function: multiplication
 * ------------------------
 * Multiplies two big integers stored as doubly linked lists.
 *
 * Parameters:
 *   head1, tail1 : pointers to operand1 list
 *   head2, tail2 : pointers to operand2 list
 *   headR, tailR : pointers to the result list
 *
 * Approach:
 *   - Classic "schoolbook" multiplication:
 *       123 × 45 = (123 × 5) + (123 × 4 × 10)
 *   - For each digit of operand2 (from right to left):
 *       → Multiply it with operand1 → create partial product
 *       → Add zeros (place shifting)
 *       → Add partial product into result
 */
int multiplication(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    Dlist *temp2 = *tail2;   // start from least significant digit of operand2
    int count = 0;           // number of place value shifts

    // Step 0: Ensure result list is empty
    if (*headR || *tailR)
    {
        dl_delete_list(headR, tailR);
    }

    // Loop over digits of operand2 (from right to left)
    while (temp2)
    {
        Dlist *temp1 = *tail1;          // traverse operand1 from right to left
        Dlist *headP = NULL, *tailP = NULL;  // partial product list
        int carry = 0;

        // Step 1: Add trailing zeros for place shifting
        // Example: multiplying 123 × 40 → add one zero first
        for (int i = 0; i < count; i++)
        {
            dl_insert_first(&headP, &tailP, 0);
        }

        // Step 2: Multiply each digit of operand1 by current digit of operand2
        while (temp1)
        {
            int mul = temp1->data * temp2->data + carry;

            // Insert result digit at front of partial product
            dl_insert_first(&headP, &tailP, mul % 10);

            // Carry for next digit
            carry = mul / 10;

            // Move left in operand1
            temp1 = temp1->prev;
        }

        // Step 2b: If carry remains, insert it at the front
        if (carry)
        {
            dl_insert_first(&headP, &tailP, carry);
        }

        // Step 3: Add partial product into accumulated result
        Dlist *newHead = NULL, *newTail = NULL;
        addition(headR, tailR, &headP, &tailP, &newHead, &newTail);

        // Free old result and replace with new sum
        dl_delete_list(headR, tailR);
        *headR = newHead;
        *tailR = newTail;

        // Free partial product (already added)
        dl_delete_list(&headP, &tailP);

        // Step 4: Move left in operand2 (next higher digit)
        count++;
        temp2 = temp2->prev;
    }

    // Step 5: Remove leading zeros (but keep one if result is 0)
    while (*headR && (*headR)->data == 0 && (*headR)->next)
    {
        dl_delete_first(headR, tailR);
    }

    return SUCCESS;
}
