#include <iostream>
#include <variant>
#include <string>

/*
    To achieve this we are gonna use std::varient and this is a C++ 17 feature.
    We just have to mention the types it can possibly take in the template argument.
    And fetch those values using std::get<T>()
    All the types we mentioned ar mapped to index so we can check which data is present.
*/

/*This is my own take though.*/
auto returnSomething(){
    return 'c';
}

/*Using Custom Unions to check to std::variant is type safe union or just structure or class*/
union CustomUnion{
    int intData;
    std::string stringData;
};

/*std::variant can also be used instead of std::optional and provide more data*/

enum class ErrorCodes{
    WRONG_FILE_NAME,
    CANT_OPEN_FILE,
    LOW_MEMORY
};

std::variant<std::string, ErrorCodes> readFile(const std::string& fileName){
    /*Code for reading the file*/
    // if reading fails 
    return {ErrorCodes::LOW_MEMORY}; // using initializer list 
}

std::ostream& operator<<(std::ostream& oss, ErrorCodes code){
    oss<< static_cast<int>(code);
    return oss;
}

int main(int argc, char const* argv[]) {
    std::cout << returnSomething() << std::endl;

    std::variant<std::string, int> data("Sujal"); // Assign via constructor
    std::cout << std::get<std::string>(data) << "\n"; // Data retrieval

    data = 5; // using asignment operator
    std::cout << std::get<int>(data) << "\n";

    /*
        data = true; // some how it can take data type other than mentioned
        std::cout << std::get<bool>(data) << "\n"; // but it can't give us the output
    */

    /*
        What if the data present is String but we are trying to get int? 
        We get an exception for that.
        We can avoid it useing type index embedded in std::variant
        or by using std::get_if method
    */

    // Index approach
    if(data.index() == 1)std::cout << std::get<int>(data) << "\n";
    else std::cout << std::get<std::string>(data) << "\n";

    // get_if approach
    std::string* ptr = std::get_if<std::string>(&data);

    if(ptr)std::cout << *ptr << "\n";
    else std::cout << "Value is not present\n";


    // how variant is working as a type safe union or a structure

    std::cout << "size of int: " <<  sizeof(int) << std::endl;
    std::cout << "size of string: " <<  sizeof(std::string) << std::endl;
    std::cout << "size of data: " <<  sizeof(data) << std::endl;
    std::cout << "size of my Union" << sizeof(CustomUnion) << std::endl;

    // so the answer come out as structure or something like that but not union
    auto result = readFile("");
    
    if(result.index() == 0){
        std::cout << std::get<std::string>(result) << "\n";
    }else std::cout << std::get<ErrorCodes>(result) << "\n";

    return 0;
}