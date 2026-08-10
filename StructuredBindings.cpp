#include <iostream>
#include <utility>
#include <string>

/*
    Structured binding was introduced in c++ 17
*/

std::tuple<std::string, int, std::string> createPerson(){
    return {"Sujal", 22, "Programmer"};
}

int main(int argc, char const *argv[]){
    // way one to retrive the data from tuple
    #define TUPLE_TYPE std::tuple<std::string, int, std::string>

    TUPLE_TYPE tup = createPerson();
    std::cout << std::get<0>(tup) << std::endl;
    std::cout << std::get<1>(tup) << std::endl;
    std::cout << std::get<2>(tup) << std::endl;


    // way 2
    TUPLE_TYPE tup1 = createPerson();
    std::string name;
    int age;
    std::string occ;

    std::tie(name, age, occ) = tup1;
    std::cout << name << std::endl;
    std::cout << age << std::endl;
    std::cout << occ << std::endl;

    

    // The sturctured Binding way..
    auto[name1, age1, occ1] = tup1;
    std::cout << name1 << std::endl;
    std::cout << age1 << std::endl;
    std::cout << occ1 << std::endl;

    // TUPLE_TYPE[name1, age1, occ1] = tup1; this will not work

    return 0;
}
