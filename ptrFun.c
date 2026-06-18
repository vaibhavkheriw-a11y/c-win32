/**
 * Return address of a variable and demonstrate how to use void pointer to access it.
 */

#include <stdio.h>

// Global int variable.
// This variable stores value 10.
int a = 10;

// This function returns void *.
// void * means generic pointer/address.
// It can store address of any data type, but it does not know the real type.
void *data()
{
    // Return the address of global variable a.
    // &a means address of a.
    return &a;
}

int main(int argc, char const *argv[])
{
    // data() returns address of a.
    // b is int *, so b stores address and knows that address has int data.
    int *b = data();

    // data() returns same address of a.
    // c is void *, so c stores address only, but type is unknown.
    void *c = data();

    // b is an address, so use %p to print address.
    // (void *)b is used because %p expects void *.
    printf("Calling b/address: %p", (void *)b);

    // *b means go to the address stored in b and read it as int.
    // Because b is int *, compiler knows how to read the value.
    printf("\nCalling *b/value: %d", *b);

    // c is also an address, so use %p.
    // c stores same address, but it is generic void *.
    printf("\nCalling c/address: %p", c);

    // This will not work:
    // printf("\nCalling *c: %d", *c);
    //
    // Reason:
    // c is void *, so compiler does not know what type of data is at that address.
    // void * = address only, type unknown.

    // (int *)c means type cast c from void * to int *.
    // *(int *)c means treat c as int pointer, then read the int value.
    printf("\nCalling *(int *)c/value: %d", *(int *)c);

    // (int *)c means treat c as int pointer.
    // It is still an address, so print it with %p.
    printf("\nCalling (int *)c/address: %p", (int *)c);

    return 0;
}