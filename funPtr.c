/**
 * Function pointers.
 */

#include <stdio.h>

// This is a normal function.
// It returns void, meaning it returns nothing.
// It takes no parameters.
// It prints "Hello".
void printMyData()
{
    printf("Hello");
}

int main()
{
    // This creates a function pointer variable named myFuPtr.
    //
    // void means the function returns nothing.
    // (*myFuPtr) means myFuPtr is a pointer to a function.
    // () means that function takes no parameters.
    //
    // = printMyData means store the address of printMyData in myFuPtr.
    // We do not write printMyData() here, because that would call the function now.
    void (*myFuPtr)() = printMyData;

    // This calls the function through the function pointer.
    // It is the same as calling printMyData().
    myFuPtr();

    return 0;
}