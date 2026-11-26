#include <stdio.h>
#include <string.h>
#include "management.h"

int main(int argc, char* argv[])
{
    if (argc == 1)
        management();

    else if (argc == 2 && !strcmp(argv[1], "list"))
        cli();
}