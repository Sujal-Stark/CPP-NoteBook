#include <iostream>
#include <string>

/*
   #Notes: 
   In modern C++ if len(string) <= 15 then it's stack allocated by default
   but if len(Sting) > 15 then it's gonna get heap allocation.
*/


/*
   #Doubts: 
   1. Why Stack allocation is faster than Heap Allocation.
*/

void* operator new(size_t len){
   std::cout << "Length of allocation: " << len << std::endl;
   return malloc(len);
}

int main() {
   std::string name = "Stark StarkStark";
   std::cout << "size of std::string: " << sizeof(std::string) << std::endl;
   std::cout << "size of const char *: " << sizeof(const char *) << std::endl;
   std::cout << "Size of std::size_t: " << sizeof(std::size_t) << std::endl;
   return 0;
}