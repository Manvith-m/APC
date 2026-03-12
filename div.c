#include"div.h"
#include"mathFuncs.h"
#include"karatsuba.h"

Node * divide(Node *num1, Node *num2)
{
    Node *Q_lst = create_empty_list(); // quotient list
    Node *R_lst = create_empty_list(); // remainder list
    Node *R_temp = create_empty_list();
    Node *D_temp = create_empty_list();
    
    Node *temp = num1; // pointer to dividend
    printf("entered function..\n");
    while(temp)
    {
        insert_at_last(&R_lst, temp->data);
        int flag = compare(num2, R_lst);
        
        if(flag == 1)
        {
            insert_at_last(&Q_lst,0);
        }
        else
        {
            // estimate and iterate     
            printf("here..\n");
            int q = estimate(num2, R_lst) ;
            
            insert_at_last(&Q_lst, q);
            
            duplicate_list(num2, &D_temp);
            scalar_multiplication(&D_temp, q, 1);
            // sub
            Reverse_list(&R_lst);
            Reverse_list(&D_temp);
            R_temp = create_empty_list();
            sub(R_lst, D_temp, &R_temp, 0); // sub require teh reversal
            
            
            Reverse_list(&R_temp);
            duplicate_list(R_temp,&R_lst);

            free_list(&R_temp);
            
        }
        temp = temp->link;

    }
    return R_lst;
}