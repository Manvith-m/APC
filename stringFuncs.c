#include"stringFuncs.h"


void strrev(char *str)
{
    char *s1 = str;
    char *s2 = str + strlen(str) - 1;
    while(s2 > s1)
    {
        char temp = *s1;
        *s1 = *s2;
        *s2 = temp;
        s2--;
        s1++;
    }
}

void str_to_lst(char *str, Node ** head)
{
    
    while(strlen(str)/4)
    {
        char *s1 = str + (strlen(str) - 4);
        // printf("%s - %d\n",s1,atoi(s1));
        insert_at_last(head,atoi(s1));
        str[strlen(str) - 4] = '\0';
    }
    if(strlen(str) != 0)
    {
        // printf("%s - %d\n",str,atoi(str));
        insert_at_last(head,atoi(str));
    }
}