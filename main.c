/*  Name - Chitambar.G.M
    Batch ID - 25008_020
   
    Description : - This project implements an Arbitrary Precision Calculator (APC) in C that can handle arithmetic operations on integers of any size, far beyond the limits of standard data types. Numbers are represented as doubly linked lists, where each node stores a single digit, enabling efficient manipulation of very large values.

    The project includes:
    Addition – performs digit-wise addition with carry handling addition
    Subtraction – compares magnitudes, swaps operands if needed, performs digit-wise subtraction with borrow, and handles negative results subtraction.
    Multiplication – uses the schoolbook method by generating partial products for each digit, shifting appropriately, and summing them multiplication.
    Division – repeatedly subtracts the divisor from the dividend until smaller, counting how many times this is possible, and producing the quotient.
    Doubly Linked List Utilities – insertion, deletion, comparison, printing, and conversion from strings dll.
    Main Program – validates input, handles signs, selects the operation (+, -, x, /), and displays results in both numeric and linked list form
*/

#include "apc.h"
#include <ctype.h>

/* 
 * Function: is_number
 * -------------------
 * Checks if a string is a valid integer number (with optional + or - sign).
 *
 * str: Input string
 *
 * Returns: 1 if string is a valid number, 0 otherwise
 */
int is_number(const char *str)
{
    if (!str || *str == '\0')
        return 0;   // empty string is not valid

    // allow leading sign
    if (*str == '-' || *str == '+')
        str++;

    if (*str == '\0')
        return 0; // string was only '+' or '-'

    // check remaining characters: must be digits only
    while (*str)
    {
        if (!isdigit((unsigned char)*str))
            return 0;
        str++;
    }

    return 1; // valid number
}

/* 
 * Function: main
 * --------------
 * Entry point of program. Handles input validation, sign handling,
 * operation selection (+, -, x, /), and calls appropriate big-integer
 * arithmetic functions using doubly linked lists.
 */
int main(int argc, char *argv[])
{
    // Argument count validation
    if (argc != 4)
    {
        printf("Usage: %s <num1> <op> <num2>\n", argv[0]);
        return FAILURE;
    }

    // Validate both numbers (only digits and optional sign allowed)
    if (!is_number(argv[1]) || !is_number(argv[3]))
    {
        printf("Error: Only numeric input is allowed.\n");
        return FAILURE;
    }

    // detect and strip signs
    int sign1 = 1, sign2 = 1, resultSign = 1;

    if (argv[1][0] == '-')
    {
        sign1 = -1;
        argv[1]++;   // move pointer to skip the '-'
    }
    else if (argv[1][0] == '+')
    {
        argv[1]++;   // skip the '+'
    }

    if (argv[3][0] == '-')
    {
        sign2 = -1;
        argv[3]++;   // move pointer to skip the '-'
    }
    else if (argv[3][0] == '+')
    {
        argv[3]++;   // skip the '+'
    }

    // initialize linked list pointers for both operands and result
    Dlist *head1 = NULL, *tail1 = NULL;
    Dlist *head2 = NULL, *tail2 = NULL;
    Dlist *headR = NULL, *tailR = NULL;

    // choose operation based on operator argument
    switch (argv[2][0])
    {
        /* ----------------- ADDITION ----------------- */
        case '+':
        {
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);

            printf("\n-----------------------------------------------------------\n");
            printf("                           ADDITION                           ");
            printf("\n-----------------------------------------------------------\n");

            if (sign1 == sign2)
            {
                // same signs: perform normal addition
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                resultSign = sign1;
            }
            else
            {
                // different signs: reduce to subtraction
                int cmp = compare_abs(head1, head2);

                if (cmp == 0)
                {
                    // numbers are equal → result = 0
                    dl_insert_last(&headR, &tailR, 0);
                    resultSign = 1;
                }
                else if (cmp > 0)
                {
                    // |head1| > |head2| → head1 - head2
                    subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                    resultSign = sign1;
                }
                else
                {
                    // |head2| > |head1| → head2 - head1
                    subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                    resultSign = sign2;
                }
            }

            // print input lists and result
            print_full_list(head1, "head1", sign1);
            print_full_list(head2, "head2", sign2);

            printf("Result: ");
            print_list(headR, resultSign);
            print_full_list(headR, "headR", resultSign);
            break;
        }

        /* ----------------- SUBTRACTION ----------------- */
        case '-':
        {
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);

            printf("\n-----------------------------------------------------------\n");
            printf("                         SUBTRACTION                           ");
            printf("\n-----------------------------------------------------------\n");

            if (sign1 != sign2)
            {
                // different signs: reduce to addition
                addition(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                resultSign = sign1;
            }
            else
            {
                // same signs: perform subtraction
                int cmp = compare_abs(head1, head2);

                if (cmp == 0)
                {
                    // numbers are equal → result = 0
                    dl_insert_last(&headR, &tailR, 0);
                    resultSign = 1;
                }
                else if (cmp > 0)
                {
                    // |head1| > |head2| → head1 - head2
                    subtraction(&head1, &tail1, &head2, &tail2, &headR, &tailR);
                    resultSign = sign1;
                }
                else
                {
                    // |head2| > |head1| → head2 - head1
                    subtraction(&head2, &tail2, &head1, &tail1, &headR, &tailR);
                    resultSign = -sign1;
                }
            }

            // print input lists and result
            print_full_list(head1, "head1", sign1);
            print_full_list(head2, "head2", sign2);

            printf("Result: ");
            print_list(headR, resultSign);
            print_full_list(headR, "headR", resultSign);
            break;
        }

        /* ----------------- MULTIPLICATION ----------------- */
        case 'x':
        {
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);

            printf("\n-----------------------------------------------------------\n");
            printf("                      MULTIPLICATION                           ");
            printf("\n-----------------------------------------------------------\n");

            multiplication(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            resultSign = sign1 * sign2; // result sign based on both signs

            // print input lists and result
            print_full_list(head1, "head1", sign1);
            print_full_list(head2, "head2", sign2);

            printf("Result: ");
            print_list(headR, resultSign);
            print_full_list(headR, "headR", resultSign);
            break;
        }

        /* ----------------- DIVISION ----------------- */
        case '/':
        {
            digit_to_list(&head1, &tail1, &head2, &tail2, argv);

            printf("\n-----------------------------------------------------------\n");
            printf("                            DIVISION                           ");
            printf("\n-----------------------------------------------------------\n");

            // Division by zero check
            if (head2 == NULL || (head2->data == 0 && head2->next == NULL))
            {
                printf("Error: Division by zero is undefined.\n");
                return FAILURE;
            }

            division(&head1, &tail1, &head2, &tail2, &headR, &tailR);
            resultSign = sign1 * sign2; // result sign depends on both signs

            // print input lists and result
            print_full_list(head1, "head1", sign1);
            print_full_list(head2, "head2", sign2);

            printf("Result: ");
            print_list(headR, resultSign);
            print_full_list(headR, "headR", resultSign);
            break;
        }

        /* ----------------- UNSUPPORTED OPERATOR ----------------- */
        default:
        {
            printf("Unsupported operator: %s\n", argv[2]);
            return FAILURE;
        }
    }

    return SUCCESS;
}
