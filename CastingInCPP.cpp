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
    2. In Background this type of cast perform some validation operation to check if 
    casting can actually be appropriate or not.
    3. It's evaluated at runtime.
    4. DYNAMIC CAST only works with polymorphic class type (means there should be virtual table 
    in your class)
    5. It stores Run Time Type Information. (RTTI)
    6. just like in java we use instanceOf() in c++ we can use dynamic_cast<T>

    ####
    But i have no idea till now how dyanmic_cast<T> works.
    No better idea what is RTTI 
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


class Entity{
    public:
    virtual void printName(){
        std::cout << "Entity Class Type" << std::endl;
    }
};

class Player : public Entity{
    public:
};

class Enemy : public  Entity{
    public:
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

    // Dyanmic  Cast Ops
    // 1.
    Player *player1 = new Player(); // normal as usual

    // 2.
    Entity *player2 = new Player(); // Dynamic Dispatch and Implicit cast.

    // 3.
    Entity* entity1 = new Entity();
    Player* player3 = (Player *)(new Entity()); // Explicit cast.

    // 4.
    Entity* entity2 = new Enemy();
    Player* player4 = (Player *)entity2; /*
        Now there can actually be issues.
        entity2 instance is having Entity* as reference but it's underlying 
        type is Still Enemy. While casting entity2 into Player * may be 
        compiler will not throw any error and common methods that are both in
        Player and Enemy class will work for sure but any method specially related 
        to Player class will fail or will give us buggy results.
        Dynamic cast checks this casting operation's validity before casting thus it
        gives us extra security over this kind of operations.
    */

    Player* player5 = dynamic_cast<Player *>(entity2); /*
        Make sure your class system has some virtual methods to be marked as 
        polymorphic class type.
    */

    // 5.
    Entity* actuallyPlayer = new Player();
    Entity* actuallyEnemy = new Enemy();

    Player* p0 = dynamic_cast<Player *>(actuallyEnemy);
    Player* p1 = dynamic_cast<Player *>(actuallyPlayer);

    return 0;
}
