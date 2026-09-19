#include <stdio.h>
#include <math.h>


//file used for teleidoscope static library generation
double read() {
    double val;

    if (scanf("%lf", &val) == 1) {
        return val;
    }

    char c;
    while ((c= getchar()) != '\n' && c != EOF) {}
    return -11111111111;
}

//makes "print_n" be replaced with "print.n" in the binary
void print_n(double val) __asm__("print.n");
void print_n(double val) {

    printf("%g\n", val);
}

//makes "print_s" be replaced with "print.s" in the binary
void print_s(const char* str) __asm__("print.s");
void print_s(const char* str) {
    printf("%s\n", str);
}