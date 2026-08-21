#include <iostream>

/*
    Singleton is a type of Class where we specifically need only one instance for the 
    class for the entire life time of our program or project. By defination we just 
    need one object that work one some data and expose some methods. 

    In languages like everything has to be a class so for that case we need to 
    create a class and make sure to instanciate the same object of that case every single
    time we use new and perform operation on that.

    On other hand C++ is really a flexible language so instead of writing a class a singleton
    behavior can be achieved by a namespace.
*/

// Class Based Approach

class Singleton{
    // static Singleton instance; 

    float IFloat(){
        /* 
            Suppose this is an internal implementation of 
            a very complex method.
        */

        return 0.5f;
    }

    Singleton(){

    }

    public:
    Singleton(const Singleton&) = delete; // deleting copy constructor


    /*
        U can also write this
        Singleton(const Singleton& obj) = delete; // Same thing
    */

    static Singleton& get(){
        static Singleton instance; /*
            As it is declared statically so for the first time it will
            be instantiated and rest of the time will be just referenced
        */
        return instance;
    }

    static void print(){
        std::cout << "This is a singleton class\n";
    }

    static float Float(){
        /*
            Exposed method for IFloat so that we don't 
            need to Write Singleton::get().IFloat() such a 
            complex thing everytime.
        */
        return Singleton::get().IFloat();
    }

};

// Singleton Singleton::instance; 
/*
    Instanciating a static variable.
    But there is another way to do this one...
    explained in Constructor.
*/


// Same thing can be done with Namespace

namespace SingleTonClass{
    float IFloat(){
        /*
            Suppose some complex implementaion
        */

        return 0.5f;
    }

    float Float(){
        return IFloat();
    }

    /*
        Although in case of namespace approach
        we can't make public private to our code and neither
        we can assign the singleton instance to other variable 
        because there isn't no singleton instance at all
    */
};

int main(int argc, char const* argv[]) {
    // Singleton inst = Singleton::get(); -> NOT possible due to copy constructor

    Singleton& inst1 = Singleton::get(); // Completely Fine
    auto& inst2 = Singleton::get(); // Also Completely Fine but you have mention auto& 

    Singleton::get().print();

    std::cout << Singleton::Float() << std::endl;
    return 0;
}