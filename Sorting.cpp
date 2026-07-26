#include<iostream>
#include <vector>
#include <algorithm>

template<typename T>
std::ostream& operator<<(std::ostream& oss, std::vector<T> array){
    oss << "[ ";
    for(int it : array)oss << it << " ";
    oss << "]";

    return oss;
}

int main(int argc, char const *argv[]){
    std::vector<int> array = {23, 43 ,12 , 67, 15, 1, 3, 5 ,2 ,9 ,0};

    std::cout << "Before sorting:\n" << array << std::endl;

    std::sort(
        array.begin(), array.begin(), 
        [](int a, int b){
            return a < b;
        }
    );

    std::cout << "After Sorting:\n" << array << std::endl;
    
    std::cin.get();
}
