/* additional.c
    Usage : ./additional [num 1] [num 2] [num 3] [num 4]
    Function : 
    Print the result of 'fibonacci' system call using [num 1] as parameter
    Print the result of 'max_of_four_int' system call using [num 1, 2, 3, 4] as parameter
*/

#include <stdio.h>
#include <stdlib.h>
#include <syscall.h>

int main (int argc, char **argv){  
    if (argc != 5) {
        printf ("Usage: ./additional [num1] [num2] [num3] [num4]\n");
        return EXIT_FAILURE;
    }
  
    int num1 = atoi(argv[1]);
    int num2 = atoi(argv[2]);
    int num3 = atoi(argv[3]);
    int num4 = atoi(argv[4]);

    printf("%d %d\n", fibonacci(num1), max_of_four_int(num1, num2, num3, num4));

    return EXIT_SUCCESS;
}