#include<iostream>

void WRITE(){
    std::cout << "Writing something imporatnt" << std::endl;
}

int THROW_NUMBER(){
    return 5;
}

int main(int argc, char const *argv[]){
    auto func = WRITE;
    func();

    void(*sujal)() = WRITE;
    sujal();

    int(* Maitri)() = THROW_NUMBER;
    std::cout << Maitri() << std::endl; 

    return 0;
}
