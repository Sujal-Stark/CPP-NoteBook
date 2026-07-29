#include <iostream>

class Base{
    public:
    Base(){
        std::cout << "Base Constructor\n";
    }

    virtual ~Base(){
        std::cout << "Base Destructor\n";

        /*
            Adding this virtual is important otherwise while polymorphism if someone does 
            Base *poly = new Derived();
            then only destructor of Base class will be executed.
            Not the destructor of child class, hence there can be leak of memory best way is to put 
            the Base class destructor as virtual in that way the compiler will also look for destructor in 
            Derived class and execute that.
        */
    }
};

class Derived : public Base{
    public:
    Derived(){
        std::cout << "Derived Constructor\n";
    }

    ~Derived(){
        std::cout << "Derived Destructor\n";
    }
};

int main(int argc, char const *argv[]){
    Base* base = new Base();
    delete base;
    std::cout << "\n-----------------------\n\n";

    Derived* derived = new Derived();
    delete derived;

    std::cout << "\n-------------------------\n\n";

    Base* poly = new Derived();
    delete poly;
    return 0;
}
