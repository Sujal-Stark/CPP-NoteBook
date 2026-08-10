#include <iostream>
#include <string>
#include <utility>
#include <functional>

/*
    Sometimes a function needs to return variable with different return type in that case
    there are couple of ways to achieve that....
    
    1. you can use An std::array<T> to return multiple values of same datatype.
    
    2. Or may be  std::vector<t> can be used but the variables should be of same type.
    
    3. Another standward way provided by C++ is std::tuple<..> here you can add any number of elements
    and tuple doesn't care about their return type. This is under functional header file.
    though retrieving values from tuple is bit tricky which is shown below.

    4. to use structure and return all the required type of data from it is one of the most
    secure and syntactically beautiful way to do it because you aren't confused about the elements
    you can cheak it anytime.

*/

struct Bucket{
    int data1;
    float data2;
    std::string data3;
};

Bucket doSomething(){
    // Jesus like programming..

    int val1 = 1;
    float val2 = 0.0002f;
    std::string val3 = std::string("Sujal");

    return {val1, val2, val3};
}

std::tuple<int, int, std::string> doSomething1(){
    // again do something horrific here.

    // return {1, 23, "sujal"}; -> one way 

    return std::make_tuple(1, 23, "sujal");
}

int main(int argc, char const *argv[]){
    Bucket bucket = doSomething();
    std::cout << bucket.data1 << "\n";

    std::tuple<int, int, std::string> tup = doSomething1();
    std::cout << std::get<0>(tup) << std::endl; // weird way of fetching value
    std::cout << std::get<1>(tup) << std::endl;
    std::cout << std::get<2>(tup) << std::endl; 
    return 0;
}
