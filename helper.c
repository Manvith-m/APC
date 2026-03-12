
#include"helper.h"
#include"mathFuncs.h"


/*
For uneven splits in Karatsuba, the lower half receives the extra digit so that the shift 
exponent m is well-defined and the recursion progresses cleanly.
*/

void split_list(Node **src, Node **Sll_low, Node **Sll_high)
{
     Node *temp = *src;
    Node *lo = *Sll_low;
    Node *hi = *Sll_high;

    if(temp->link == NULL) return;
    if(temp->link != NULL && temp->link->link == NULL)
    {
        lo = temp;
        *Sll_low = lo;
        *Sll_high = temp->link;
        lo->link =NULL;
        return;
    }
    Node *slow = *src;
    Node *fast = *src;
    while(fast->link != NULL && fast->link->link != NULL)
    {
        if(fast->link->link->link != NULL)
            slow = slow->link;
        fast = fast->link->link;
    }

    lo = temp;
    *Sll_low = lo;
    *Sll_high = slow->link;
    slow->link = NULL;
}

Node * multiply_single_node(Node *num1, Node *num2){
    Node *res = NULL;
    
    int product = num1->data * num2->data;
    
    print_list_as_num(num1);
    print_list_as_num(num2);
    printf("%d \n",product);
    if(product == 0)
    {
        insert_at_last(&res, 0);
        return res;
    }
    while(product) 
    {
        insert_at_last(&res, product % BASE);
        product = product / BASE;
    }
    
    return res;
}

void  equalize_sll_lengths(Node **num1, Node **num2)
{
    
    if(sll_len(*num1) == sll_len(*num2)) return;
    
    int len1 = sll_len(*num1);
    int len2 = sll_len(*num2);
    
    while(len1 < len2)
    { 
        insert_at_last(num1,0000);
        len1++;
    }
    
    while(len2 < len1)
    {
        insert_at_last(num2,0000);
        len2++;
    }

}
void clone_list(Node *head,Node **dest)
{
    while(head)
    {
        insert_at_last(dest, head->data);
        head = head->link;
    }
}

void duplicate_list(Node *head, Node **dest)
{
    Node *temp = head;
    Node *temp2 = *dest;
    Node *prev = NULL;

    while(temp && temp2)
    {
        temp2->data = temp->data;
        prev = temp2;
        temp = temp->link;
        temp2 = temp2->link;
    }
    if(temp2)
    {
        prev->link = NULL;
        free_list(&temp2);
    }
    while(temp)
    {
        insert_at_last(dest, temp->data);
        temp = temp->link;
    }
}
void shift_left(Node *head, Node **dest, int m)
{   
    clone_list(head, dest);
    while(m)
    {
        insert_at_first(dest, 0);
        m--;
    }
}

int compare(Node *num1, Node *num2)
{
    Node *temp1 = num1;
    Node *temp2 = num2;

    if(temp1->link == NULL && temp2->link == NULL)
    {
        if(temp1->data > temp2->data) return 1;
        else if(temp1->data < temp2->data) return -1;
        else if(temp1->data == temp2->data) return 0;
    }

    while(temp1->data == 0) temp1 = temp1->link;
    while(temp2->data == 0) temp2 = temp2->link;

    if(sll_len(temp1) > sll_len(temp2)) return 1;
    else if(sll_len(temp1) < sll_len(temp2)) return -1;
    else{
        while(temp1)
        {
            if(temp1->data > temp2->data) return 1;
            else if(temp1->data < temp2->data) return -1;
            else
            {
                temp1 = temp1->link;
                temp2 = temp2->link;
            }
        }
    }
}

int estimate( Node *D, Node *r)
{
    
    
    
    print_lst(D);
    print_lst(r);

    int rhi;
    
    if(r->link == NULL)
        rhi = r->data;
    else
         rhi = r->data * BASE + r->link->data;
    int Q_hat = rhi / D->data;

    while(Q_hat > 0)
    {
        Node *D_hat = create_empty_list();
        clone_list(D, &D_hat);
        scalar_multiplication(&D_hat, Q_hat, 1);

        if(compare(D_hat, r) <= 0)
        {
            free_list(&D_hat);
            return Q_hat;
        }

        free_list(&D_hat);
        Q_hat--;

    }
    return 0;
}