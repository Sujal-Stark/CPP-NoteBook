#include <iostream>
#include <string>
#include <fstream>
#include <optional>


/*
    std::optional is included in C++ 17

    It's really helpful to check if there's a value present or not.
*/


std::string readFile(const std::string& addr){
    std::ifstream stream(addr);

    if(stream){
        std::string output;
        std::string line;

        while (std::getline(stream, line)){
            output += line;
        }
        
        return output; // Stream automatically closes.
    }
    
    
    return {};
}


// doing the same thing with Optional
std::optional<std::string> readFile2(const std::string& addr){
    std::ifstream stream(addr);
    
    if(stream){
        std::string output;
        std::string line;
        
        while(std::getline(stream, line)){
            output += line;
            output += "\n";
        }

        return output;
    }

    return {};
}

int main(int argc, char const* argv[]) {
    std::string fileName = std::string("Sample/sampleText.txt");
    std::optional<std::string> output = readFile2(fileName);

    if(output.has_value()){
        std::cout << "File opened SuccessFully\n";
        std::cout << output.value() << std::endl;
    }else std::cout << "Unable to open the file\n";

    return 0;
}