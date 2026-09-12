#include <iostream>
#include <vector>
#include <unordered_map>

/*
   #Notes: Iterators is a way to iterator over a collection of elements.
*/


/*
   #Doubts: 
*/

std::ostream& operator<< (std::ostream& oss, const std::vector<int>& vec) {
    oss << "[ ";

    for(const int& it : vec){
        oss << it << " ";
    }

    oss << "]";

    return oss;
}


int main(int argc, char const* argv[]) {
    std::vector<int> vec = {1, 2, 3, 4, 5};
    vec.push_back(10);

    // Basic for loop

    std::cout << "Normal for loop: " << std::endl;
    for(int i = 0; i < vec.size(); i++){
        std::cout << vec[i] << std::endl;
    }

    std::cout << "Range based for loop: " << std::endl;
    for(const int& it : vec){
        std::cout << it << std::endl;
    }

    std::cout << "Operator overload version: " << std::endl;
    std::cout << vec << std::endl;

    std::cout << "Using Iterator: " << std::endl;
    for(std::vector<int>::iterator it = vec.begin(); it != vec.end(); it++){
        std::cout << *it << std::endl;
    }

    /*
        For vectors range based for loop is actually the short form of iterator. So we generally do not 
        use iterator for basic iteration in vectors or arrays. But for Maps or trees using iterators 
        are really helpful.
    */

    std::unordered_map<std::string, int> map;

    map["Sujal"] = 1;
    map["Stark"] = 2;
    map["Kean"] = 3;

    for(std::unordered_map<std::string, int>::const_iterator it = map.begin(); it != map.end(); it++){
        const std::string& key = it->first;
        const int val = it->second;

        std::cout << key << " = " << val << std::endl;
    }

    std::cout << "Using Range based for loop: " << std::endl;

    for(std::pair<std::string, int> kv : map){
        const std::string& key = kv.first;
        const int val = kv.second;

        std::cout << key << " = " << val << std::endl;
    }
 

    std::cout << "Structured Binding way: " << std::endl;

    for(auto[key, val] : map){
        std::cout << key << " = " << val << std::endl;
    }
    return 0;
}