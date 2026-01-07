#include "header.h"

int main()
{
    system("clear"); // Clears the screen when shell starts
    char prompt[] = "minishell$";
    char input_string[25];
    scan_input(prompt,input_string);
}
