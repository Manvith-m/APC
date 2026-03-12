#include"karatsuba.h"
#include"helper.h"
#include"mathFuncs.h"

Node *karatsuba(Node **num1, Node **num2)
{
    printf("------------------------------------\n");
    int len1 = sll_len(*num1);
    int len2 = sll_len(*num2);
    if(len1 == 1 && len2 == 1)
    {
        Node *Res = create_empty_list();
        Res = multiply_single_node(*num1, *num2);
        return Res;
    }
    
    // equalize and split
    Node *A = create_empty_list();
    clone_list(*num1, &A);

    Node *B = create_empty_list();
    clone_list(*num2, &B);

    equalize_sll_lengths(&A, &B);
    
    Node *Alow = create_empty_list();
    Node *Ahi = create_empty_list();
    split_list(&A, &Alow, &Ahi);

    Node *Blow = create_empty_list();
    Node *Bhi = create_empty_list();
    split_list(&B, &Blow, &Bhi);

    // calculate Z0
    Node *Z0 = karatsuba(&Alow, &Blow);
    
    // calculate Z2
    Node *Z2 = karatsuba(&Ahi, &Bhi);

    // calculating mid term
    Node *S0 = create_empty_list();
    Node *S1 = create_empty_list();

    add(Alow, Ahi, &S0);

    add(Blow, Bhi, &S1);

    Node *Z1 = karatsuba(&S0, &S1);

    // Calculating teh mid term
    Node *Zmid_temp = create_empty_list();
    int ss = 0;
    add(Z0, Z2, &Zmid_temp);

    Node *Zmid = create_empty_list();
    sub(Z1, Zmid_temp, &Zmid, ss);

    // free temp values

    free_list(&S0);
    free_list(&S1);
    free_list(&Zmid_temp);
    free_list(&Z1);

    // shift the rows and them together
    Node *R0 = create_empty_list();
    int m = sll_len(*num1) / 2;
    shift_left(Z2, &R0, 2*m);

    Node *R1 = create_empty_list();
    shift_left(Zmid, &R1, m);

    Node *Res_temp = create_empty_list();
    add(R0, R1, &Res_temp);

    Node *Result = create_empty_list();
    add(Res_temp, Z0, &Result);

    // free lists
    free_list(&Z0);
    free_list(&Z2);
    free_list(&Zmid);
    free_list(&R0);
    free_list(&R1);
    
    return Result;

}