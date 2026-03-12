#include"common.h"
#include"stringFuncs.h"
#include"mathFuncs.h"
#include"karatsuba.h"
#include"div.h"

int main(int argc, char *argv[])
{
    DB database;

    database.num1 = NULL;
    database.num2 = NULL;
    database.result = NULL;
    database.sign_flag = 0;

    if(argc > 1)
    {
        printf("string present maybe..\n");
    }
    

    char *num1_str = strdup(argv[1]);
    char *num2_str = strdup(argv[2]);

    str_to_lst(num1_str, &(database.num1));
    str_to_lst(num2_str, &(database.num2));

    Reverse_list(&(database.num1));
    Reverse_list(&(database.num2));
    // print_lst(database.num2);
    // duplicate_list(database.num1, &(database.num2));
    // print_lst(database.num2);
    database.result = divide(database.num1, database.num2);
    print_lst(database.result);
    // for division we need to normalise the result
    

}


