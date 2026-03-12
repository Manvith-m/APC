#include"common.h"


void print_lst(Node *lst)
{
    Node * temp = lst;
    while(temp->data == 0) temp = temp->link;
    while(temp)
    {
        printf("%d->",temp->data);
        temp = temp->link;

    }
    printf("NULL\n");
}

void print_list_as_num(Node *lst)
{
    Node * temp = lst;
    while(temp)
    {
        printf("%d",temp->data);
        temp = temp->link;

    }
    printf("\n");
    
}
int sll_len(Node *head)
{
    int len = 0;
    while(head)
    {
        len++;
        head = head->link;
    }
    return len;

}
Node *create_empty_list()
{
    return NULL;
}

void insert_at_last(Node **head, int data)
{
    Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL)
    {
        return;
    }
    newNode->data = data;
    newNode->link = NULL;
    if(*head == NULL)
    {
        *head = newNode;
        return;
    }
    else
    {
        Node *temp = *head;
        while(temp->link != NULL)
            temp = temp->link;
        temp->link = newNode;
    }
    return;
}

void insert_at_first(Node **head, int data)
{
     Node *newNode = malloc(sizeof(Node));
    if(newNode == NULL)
    {
        return;
    }
    newNode->data = data;
    if(*head == NULL)
    {
        *head = newNode;
        return;
    }
    else
    {
        newNode->link = *head;
        *head = newNode;
    }
}

//Reverset the linked list 
void Reverse_list(Node **node)
{
    Node *temp = *node;
    Node *prev = NULL;
    Node *next = NULL;
    while(temp != NULL)
    {
        next = temp->link;   
        temp->link = prev;   
        prev = temp;
        temp = next;
    }
    *node = prev;
}

void free_list(Node **head)
{
    if(*head == NULL)
	{
	    printf("LIST_EMPTY\n");
	    return;
	}
    Node *curr = *head;
    Node *prev = *head;
    while(curr != NULL)
    {
        prev = curr;
        curr = curr->link;
        free(prev);
    }
    *head = NULL;
	return ;
}