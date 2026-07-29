#include <iostream>

/*
    There are 4 types of C++ style cast...
    1. static_cast<T> 2. dynamic_cast<T>, 3.const_cast<T>, 4 reinterpret_cast<T>
    They achieve all the facilities of Type conversation that C style cast can do.
*/


/*
    STATIC CAST
    1. Type Punning isn't possible in static_cast
    2. Provides compile time checking
*/

/*
    DYNAMIC CAST
    1. Provides runtime checking.
*/

/*
    REINTERPRET CAST
    1. Type punning is possible in dynamic_cast
*/

/*
    CONST CAST

*/

class BASE{
    public:
    BASE(){

    }

    virtual ~BASE(){

    }
};


class Derived : public BASE{
    public:
    Derived(){

    }

    virtual ~Derived(){

    }
};

class AnotherDerived : public BASE{
    public:
    AnotherDerived(){

    }

    virtual ~AnotherDerived(){

    }
};



int main(int argc, char const *argv[]){
    int data = (int)'c';
    std::cout << data << "\n";

    // static cast
    int val = static_cast<int>('c');
    std::cout << data << '\n';

    BASE *base = new BASE();

    int* array = reinterpret_cast<int *>(&base); // Works
    // int* array1 = static_cast<int *>(&base); --> Error

    Derived* base1 = new Derived();
    BASE* poly1 = base1;

    AnotherDerived* ad = dynamic_cast<AnotherDerived *>(poly1);

    if(ad){
        std::cout << "poly1 can't be casted into another derived\n";
    }else {
        std::cout << "Poly1 can be casted into another derived\n";
    }

    return 0;
}
