#include <iostream>

/*
   #Notes: 
   A postfix expression is sequenced before each expression in the expression list.

*/


/*
   #Doubts: 
*/

void printSum(int a, int b){
    std::cout << a << " + " << b << " = " << (a + b) << std::endl;
}

int main(int argc, char const* argv[]) {
    int val = 2;
    printSum(val, val++); // 3 + 2 = 5

    val = 2;
    printSum(val++, val); // 2 + 3 = 5

    val = 2;
    printSum(val++, val++); // 3 + 2 = 5

    val = 2;
    printSum(val, ++val); // 3 + 3 = 6
    
    val = 2;
    printSum(++val, val); // 3 + 3 = 6

    val = 2;
    printSum(++val, ++val); // 4 + 4 = 8

    val = 2;
    printSum(val++, ++val); // 3 + 4 = 7

    val = 2;
    printSum(++val, val++); // 4 + 2 = 6

    /*
        In all these case the evaluation order is not fixed
        some cases it's left to right in some cases it's right to
        left and rest of the cases not in any kind of order.
        The output totally depends on compiler machine and debugger.

        Fun fact before C++ 17 these post fix and prefix order could have been
        executed in parallelly but after C++17 it's sequential
    */
    return 0;
}