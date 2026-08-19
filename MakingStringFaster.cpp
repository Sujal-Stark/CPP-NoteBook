#include <iostream>
#include <string>

/*
    So basically many of the std::string operation allocate memory in the 
    heap while heap memory allocation is much more costlier than stack 
    memory allocation. So it's possible to remove the usage of std::string
    for cases like creating substring or something like that where we are having 
    multiple allocation for strings. 
    std::string_view comes into picture in such cases. where it doesn't create 
    a new string allocation every time but it references the same object in
    the heap everytime we do string operation like substring or something like that.
*/

static u_int32_t count = 0;



void* operator new (size_t size){
    count++;

    std::cout << "Allocating size: " << size << std::endl;
    
    return malloc(size);
}



#define USING_STRING_VIEW 0

#if USING_STRING_VIEW

void print(std::string_view text){
    std::cout << text << std::endl;
}

#else

void print(const std::string& text){
    std::cout << text << std::endl;
}

#endif



int main(int argc, char const* argv[]) {
    std::string name = "Sujal Khan is a very good boy";
    
    #if USING_STRING_VIEW

    print(name);

    std::string_view firstPart = std::string_view(name.c_str(), 15);
    std::string_view secondPart = std::string_view(name.c_str() + 5, name.size());

    #else
    
    print(name);

    std::string firstPart = name.substr(0, 20);
    std::string secondPart = name.substr(10, name.size());

    #endif

    std::cout << "Number of allocation: " << count << std::endl;
    return 0;
}