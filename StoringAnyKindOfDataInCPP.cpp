#include <iostream>
#include <any>

/*
   std::any. It is C++ 17 Functionality
*/

void* doSomething(){
    int* val = new int(5);
    return(void *)(val);
}

int main(int argc, char const* argv[]) {
    int val = *(int *)doSomething();
    std::cout << val << std::endl;

    std::any val1;

    val1 = 5;
    std::cout << std::any_cast<int>(val1) << std::endl;

    val1 = std::string("Sujal Khan");
    std::string copy1 = std::any_cast<std::string>(val1); // copy
    std::string& copy2 = std::any_cast<std::string&>(val1); // using reference

    return 0;
}