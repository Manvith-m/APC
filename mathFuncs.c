#include"mathFuncs.h"

void add(Node *num1, Node *num2, Node **result)
{
    
    int carry = 0;
    int sum = 0;
    while(num1 && num2)
    {
        sum = num1->data + num2->data + carry;
        carry = sum / CARRY_BASE;
        sum = sum % CARRY_BASE;
        insert_at_last(result,sum);        
        num1 = num1->link;
        num2 = num2->link;
    }
    while(num1)
    {
        sum = num1->data + carry;
        carry = sum / CARRY_BASE;
        sum = sum % CARRY_BASE;
        insert_at_last(result, sum);
        num1 = num1->link;
    }
    while(num2)
    {
        sum = num2->data + carry;
        carry = sum / CARRY_BASE;
        sum = sum % CARRY_BASE;
        insert_at_last(result, sum);
        num2 = num2->link;
    }
    if(carry)
    {
        
        insert_at_last(result, carry);
    }
    return;
}

void sub(Node *num1, Node *num2, Node **result, int sign_flag)
{
    int carry = 0;
    int diff = 0;
    int LSB_flag = 0;
    while(num1 && num2)
    {
       diff = num1->data + (COMP_BASE(num2->data)) + carry;
       if(!LSB_flag){
        diff = diff +1;
        LSB_flag = 1;
       }
       carry = diff / CARRY_BASE;
       diff = diff % CARRY_BASE;
       insert_at_last(result, diff);
       num1 = num1->link;
       num2 = num2->link;
    }
    while(num1)
    {
        diff = num1->data +  COMP_BASE(0) + carry;
        carry = diff / CARRY_BASE;
        diff = diff % CARRY_BASE;
        insert_at_last(result, diff);
        num1 = num1->link;
    }
    while(num2)
    {
        diff = COMP_BASE(num2->data) + carry;
        carry = diff / CARRY_BASE;
        diff = diff % CARRY_BASE;
        insert_at_last(result, diff);
        num2 = num2->link;
    }
    if(!carry)
    {
        Node *temp = *result;
        sign_flag = 1;
        while(temp)
        {
            temp->data = COMP_BASE(temp->data);
            if(LSB_flag)
            {
                temp->data = temp->data + 1;
                LSB_flag = 0;
            }
            temp = temp->link;
        }
    }
    return;
}

void scalar_multiplication(Node **num1, int scalar, int rev_flag)
{
    int carry = 0;
    if(rev_flag == 1) Reverse_list(num1);
    Node *temp = *num1;
    while(temp)
    {
        
        temp->data = ( temp->data * scalar ) + carry;
        carry = temp->data / CARRY_BASE;
        temp->data = temp->data % CARRY_BASE; 
        temp = temp->link;
    }
    if(carry)
    {
        insert_at_last(num1, carry);
    }
    if(rev_flag) Reverse_list(num1);
}
