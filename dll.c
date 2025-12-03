#include "apc.h"

//
// Doubly Linked List Helper Functions for APC
//

// ------------------------------------------------------------
// Insert node at the beginning of the list
// Example: Insert 5 → (5) <-> (1) <-> (2)
// ------------------------------------------------------------
int dl_insert_first(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;   // memory allocation failed

    new->data = data;
    new->prev = NULL;     // new node will be the first
    new->next = *head;    // current head becomes next of new

    if (*head != NULL)
    {
        (*head)->prev = new;   // link back from old head
    }
    else
    {
        *tail = new;   // list was empty → tail = head = new
    }

    *head = new;   // update head
    return SUCCESS;
}

// ------------------------------------------------------------
// Insert node at the end of the list
// Example: Insert 5 → (1) <-> (2) <-> (5)
// ------------------------------------------------------------
int dl_insert_last(Dlist **head, Dlist **tail, int data)
{
    Dlist *new = malloc(sizeof(Dlist));
    if (new == NULL)
        return FAILURE;

    new->data = data;
    new->next = NULL;     // new node will be last
    new->prev = *tail;    // link back to current tail

    if (*tail != NULL)
    {
        (*tail)->next = new;   // link forward from old tail
    }
    else
    {
        *head = new;   // list was empty → head = tail = new
    }

    *tail = new;   // update tail
    return SUCCESS;
}

// ------------------------------------------------------------
// Convert string operands into digit-by-digit linked lists
// Example: "123" → (1) <-> (2) <-> (3)
// ------------------------------------------------------------
void digit_to_list(Dlist **head1, Dlist **tail1,Dlist **head2, Dlist **tail2,char *argv[])
{
    // Operand 1 → argv[1]
    char *str1 = argv[1];
    for (int i = 0; str1[i] != '\0'; i++)
    {
        dl_insert_last(head1, tail1, str1[i] - '0');
    }

    // Operand 2 → argv[3]
    char *str2 = argv[3];
    for (int i = 0; str2[i] != '\0'; i++)
    {
        dl_insert_last(head2, tail2, str2[i] - '0');
    }
}

// ------------------------------------------------------------
// Print number normally (with sign if negative)
// Example: sign=-1, list=1->2->3 → "-123"
// ------------------------------------------------------------
void print_list(Dlist *head, int sign)
{
    if (!head)
    {
        printf("0\n");   // empty list → number is zero
        return;
    }

    if (sign == -1)
        printf("-");

    Dlist *temp = head;
    while (temp)
    {
        printf("%d", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

// ------------------------------------------------------------
// Print list in full linked list format with arrows
// Example: head1 -> (1) <-> (2) <-> (3) <- tail1
// ------------------------------------------------------------
void print_full_list(Dlist *head, char *name, int sign)
{
    printf("%s -> ", name);

    if (!head)
    {
        printf("(empty)\n");
        return;
    }

    Dlist *temp = head;

    // Print first node with sign if negative
    if (sign == -1)
        printf("(-%d)", temp->data);
    else
        printf("(%d)", temp->data);

    temp = temp->next;

    // Print remaining nodes
    while (temp)
    {
        printf(" <-> (%d)", temp->data);
        temp = temp->next;
    }

    // Tail pointer name formatting
    if (strncmp(name, "head", 4) == 0)
        printf(" <- tail%s\n", name + 4);
    else
        printf(" <- tail\n");
}

// ------------------------------------------------------------
// Delete first node of the list
// ------------------------------------------------------------
int dl_delete_first(Dlist **head, Dlist **tail)
{
    if (*head == NULL)
        return FAILURE;   // list already empty

    Dlist *temp = *head;
    *head = (*head)->next;   // move head forward

    if (*head)
    {
        (*head)->prev = NULL;
    }
    else
    {
        *tail = NULL;   // list becomes empty
    }

    free(temp);   // free old head
    return SUCCESS;
}

// ------------------------------------------------------------
// Delete the entire list
// ------------------------------------------------------------
int dl_delete_list(Dlist **head, Dlist **tail)
{
    while (*head)
    {
        dl_delete_first(head, tail);  // keep deleting first
    }
    return SUCCESS;
}

// ------------------------------------------------------------
// Compare absolute values of two numbers
// Returns:  1 if |head1| > |head2|
//          -1 if |head1| < |head2|
//           0 if equal
// ------------------------------------------------------------
int compare_abs(Dlist *head1, Dlist *head2)
{
    int len1 = 0, len2 = 0;
    Dlist *t1 = head1, *t2 = head2;

    // find lengths
    while (t1) 
    { 
        len1++; t1 = t1->next; 
    }
    while (t2) 
    { 
        len2++; t2 = t2->next; 
    }

    // longer number is bigger
    if (len1 > len2) 
    return 1;
    if (len1 < len2) 
    return -1;

    // same length → compare digit by digit
    t1 = head1;
    t2 = head2;
    while (t1 && t2)
    {
        if (t1->data > t2->data) 
        return 1;
        if (t1->data < t2->data) 
        return -1;
        t1 = t1->next;
        t2 = t2->next;
    }

    return 0; // numbers are equal
}
