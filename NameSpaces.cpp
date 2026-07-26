#include<iostream>
#include <string>



namespace MyFunctions{
    int doSum(int a, int b){
        return a + b;
    }

    int doSum(int a, int b, int c){
        return a + b + c;
    }

    int data = 5;

    const std::string name = "SUJAL";
}


int main(int argc, char const *argv[]){
    std::cout << MyFunctions::doSum(2, 3) << std::endl;
    std::cout << MyFunctions::doSum(2, 4, 6) << std::endl;

    std::cout << MyFunctions::name << std::endl;
    return 0;
}
