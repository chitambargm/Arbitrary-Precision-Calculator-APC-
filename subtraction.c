#include "apc.h"

/*
 * Function: subtraction
 * ----------------------
 * Subtracts two big integers stored in doubly linked lists.
 *
 * Parameters:
 *   head1, tail1 : pointers to operand1 list
 *   head2, tail2 : pointers to operand2 list
 *   headR, tailR : result list (created inside this function)
 *
 * Approach:
 *   1. Compare operand lengths to decide which is bigger.
 *      - If operand2 > operand1 → swap them → mark result as negative.
 *   2. Traverse from least significant digit (tail side),
 *      perform digit-wise subtraction with borrow handling.
 *   3. Remove leading zeros.
 *   4. Apply negative sign if needed.
 */
int subtraction(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,Dlist **headR, Dlist **tailR)
{
    int flag = 0;  // To mark if result should be negative

    /* -------- Step 1: Compare operands to decide sign -------- */
    int len1 = 0, len2 = 0;
    Dlist *tmp;

    // Count digits in operand1
    tmp = *head1;
    while (tmp)
    {
        len1++;
        tmp = tmp->next;
    }

    // Count digits in operand2
    tmp = *head2;
    while (tmp)
    {
        len2++;
        tmp = tmp->next;
    }

    if (len1 < len2)
    {
        // Swap so bigger number is always operand1
        Dlist *h = *head1, *t = *tail1;
        *head1 = *head2; *tail1 = *tail2;
        *head2 = h;      *tail2 = t;
        flag = 1; // result negative
    }
    else if (len1 == len2)
    {
        // Compare digit by digit from MSB
        Dlist *a = *head1, *b = *head2;
        while (a && b && a->data == b->data)
        {
            a = a->next;
            b = b->next;
        }

        if (a && b && a->data < b->data)
        {
            // Swap operands if operand2 is bigger
            Dlist *h = *head1, *t = *tail1;
            *head1 = *head2; *tail1 = *tail2;
            *head2 = h;      *tail2 = t;
            flag = 1;
        }
    }

    /* -------- Step 2: Perform subtraction from LSB -------- */
    Dlist *temp1 = *tail1, *temp2 = *tail2;
    int borrow = 0;

    while (temp1 || temp2)
    {
        int d1 = 0, d2 = 0;

        if (temp1)
        {
            d1 = temp1->data;
            temp1 = temp1->prev;
        }

        if (temp2)
        {
            d2 = temp2->data;
            temp2 = temp2->prev;
        }

        // Apply borrow from previous step
        d1 -= borrow;
        borrow = 0;

        // If d1 < d2, we need to borrow
        if (d1 < d2)
        {
            d1 += 10;
            borrow = 1;
        }

        // Store difference in result list
        dl_insert_first(headR, tailR, d1 - d2);
    }

    /* -------- Step 3: Remove leading zeros -------- */
    while (*headR && (*headR)->data == 0 && (*headR)->next)
    {
        dl_delete_first(headR, tailR);
    }

}
