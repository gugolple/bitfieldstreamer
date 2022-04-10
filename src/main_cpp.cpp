#include "main_cpp.h"
#include "bitfieldstreamer_cpp.h"

#include <iostream>

#define SIZE_VAL0 1
#define SIZE_VAL1 3
#define SIZE_VAL2 2
#define SIZE_VAL3 3
#define SIZE_VAL4 12
#define SIZE_VAL5 8
#define SIZE_VAL6 11

struct prueba_fields
{
    unsigned char val0;
    unsigned char val1;
    unsigned char val2;
    unsigned char val3;
    unsigned int val4;
    unsigned int val5;
    unsigned int val6;
};

struct prueba_fields pf = {
    .val0 = 1,
    .val1 = 6,
    .val2 = 0,
    .val3 = 7,
    .val4 = 3900,
    .val5 = 195,
    .val6 = 330
};

int main(int argc __attribute__((unused)), char *argv[] __attribute__((unused)))
{
    using namespace std;
    cout << "Prueba cpp\n";
    return 0;
}