#include <iostream>
#include <string>
#include <vector>

int main(int argc, char const *argv[]){
    // Inputs
    std::string text = "Sujal Khan";
    const int divisor = 10;
    std::vector<int> array1 = {23, 34, 45, 56, 78};
    std::vector<int> array2  = {2, 3, 4, 5, 6};

    // basic Lambda
    auto lambda1 = [](){
        std::cout << "This is a basic Lambda" << std::endl;
    };

    // run loops inside
    auto lambda2 = [](){
        for(int i = 0; i < 5; i++){
            std::cout << i << std::endl;
        }
    };

    // takes input as well
    auto lambda3 = [](int a, int b){
        for(int i = 0; i < b; i++){
            std::cout << i * a << std::endl;
        }
    };

    // Takes input by Reference

    auto lambda4 = [](const std::string& text){
        for(int i = 0; i < text.size(); i++){
            std::cout << text[i] << std::endl;
        }
    };

    // capture value by copying
    auto lambda5 = [divisor](const std::vector<int>& array){
        for(int it : array){
            std::cout << it%divisor << std::endl;
        }
    };

    // capture value by reference
    auto lambda6 = [&array2](const std::vector<int>& array1){
        int min = array1.size() <= array2.size() ? array1.size() : array2.size();
        for(int i = 0; i < min; i++){
            std::cout << array1[i] * array2[i] << std::endl;
        }
    };

    auto lambda7 = [&](){
        int min = array1.size() <= array2.size() ? array1.size() : array2.size();
        for(int i = 0; i < min; i++){
            std::cout << array1[i] * array2[i] << std::endl;
        }
    };


    // using them
    lambda1();
    lambda2();
    lambda3(2, 10);
    lambda4(text);
    lambda5(array1);
    lambda6(array1);
    lambda7();
    return 0;
}
