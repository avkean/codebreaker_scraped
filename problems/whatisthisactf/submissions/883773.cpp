#include <cstdio>
#include <cstring>

void AC(int*);

void set_sprintf_fmt_string(char *INPUT)
{
    strcpy(INPUT, "Hello");
}

void magic(char *INPUT, char *OUTPUT)
{
    *(void**)INPUT = (void*)AC;
}