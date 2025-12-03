#include "apc.h"

/*
 * Function: division
 * -------------------
 * Performs integer division of two big numbers stored in doubly linked lists
 * using repeated subtraction.
 *
 * Parameters:
 *   head1, tail1 → dividend (first number)
 *   head2, tail2 → divisor  (second number)
 *   headR, tailR → quotient (result of division)
 *
 * Returns:
 *   SUCCESS if division is performed
 *   FAILURE if any error occurs
 *
 * Notes:
 *   - This implementation uses repeated subtraction (slow for large numbers).
 *   - Only quotient is stored in headR/tailR.
 *   - Remainder is discarded.
 */
int division(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2, Dlist **headR, Dlist **tailR)
{
    // Step 1: Clear any existing content in result list
    if (*headR || *tailR)
    {
        dl_delete_list(headR, tailR);
    }

    unsigned long int count = 0;  // quotient value (risk of overflow!)

    // Step 2: Make a working copy of dividend so that *head1 is not destroyed
    Dlist *workH = NULL, *workT = NULL;
    for (Dlist *tmp = *head1; tmp; tmp = tmp->next)
    {
        dl_insert_last(&workH, &workT, tmp->data);
    }

    // Step 3: Repeated subtraction loop
    while (1)
    {
        Dlist *temp1 = workH, *temp2 = *head2;
        int list1 = 0, list2 = 0, flag = 0;

        // Count digits in dividend (workH)
        while (temp1)
        {
            list1++;
            temp1 = temp1->next;
        }

        // Count digits in divisor (*head2)
        while (temp2)
        {
            list2++;
            temp2 = temp2->next;
        }

        // Case 1: Dividend < Divisor → stop division
        if (list1 < list2)
        {
            // Convert quotient (count) into digit list and store in result
            char buffer[50];
            sprintf(buffer, "%lu", count);
            for (int i = 0; buffer[i] != '\0'; i++)
            {
                dl_insert_last(headR, tailR, buffer[i] - '0');
            }

            dl_delete_list(&workH, &workT); // cleanup
            return SUCCESS;
        }
        // Case 2: Dividend and Divisor have equal length
        else if (list1 == list2)
        {
            temp1 = workH;
            temp2 = *head2;

            // Compare digit by digit
            while (temp1)
            {
                if (temp1->data > temp2->data)
                {
                    flag = 1;  // dividend > divisor
                    break;
                }
                else if (temp1->data < temp2->data)
                {
                    // Dividend < Divisor → stop
                    char buffer[50];
                    sprintf(buffer, "%lu", count);
                    for (int i = 0; buffer[i] != '\0'; i++)
                    {
                        dl_insert_last(headR, tailR, buffer[i] - '0');
                    }

                    dl_delete_list(&workH, &workT); // cleanup
                    return SUCCESS;
                }

                temp1 = temp1->next;
                temp2 = temp2->next;
            }

            if (!flag)
            {
                // Numbers are exactly equal → treat as dividend >= divisor
                flag = 1;
            }
        }
        // Case 3: Dividend has more digits than divisor → division possible
        else
        {
            flag = 1;
        }

        // Step 4: Perform subtraction if dividend >= divisor
        if (flag == 1)
        {
            count++;  // increment quotient

            // workH = workH - divisor
            Dlist *hSub = NULL, *tSub = NULL;
            subtraction(&workH, &workT, head2, tail2, &hSub, &tSub);

            // Free old dividend
            dl_delete_list(&workH, &workT);

            // Update working dividend with new value
            workH = hSub;
            workT = tSub;
        }
    }
}
