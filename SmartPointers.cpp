#include <iostream>
#include <memory>

/*
    Unique Pointers -> They are scoped pointers, that means when they are out of scope the memory is freed from heap. And we can't copy this pointer that means you can't have two unique pointers that reference to the same memory location.

*/


/*
    Shared Pointer -> This basically has a count for reference how many pointers are pointing to a block of memory. When a new pointer points to the memory the reference counter increases. When pointer goes out of scope the reference counter decreases by one. Now if the reference counter goes 0 then the shared pointer also dies.
    IT allocates a seperate controller block in memory that handles this reference counting. (Over head)

*/

/*
    Weak pointer -> It doesn't take the responsibility of the memory so it doesn't contribute in increasing the life of the pointer so it doesn't increase the reference counter. It is just helpful to check if the memory is still alive or not.
*/

class Entity{
    public:
    Entity(){
        std::cout << "Entity Object is created\n";
    }

    ~Entity(){
        std::cout << "Entity Object is deleted\n";
    }

    void print() const {
        std::cout << "Hello\n";
    }
};

int main(int argc, char const *argv[]){
    {
        std::unique_ptr<Entity> ptr = std::make_unique<Entity>();
        ptr->print();
    }

    std::cout << "------------------------\n";

    {
        std::shared_ptr<Entity> ptr1;
        std::weak_ptr<Entity> ptr3;

        {
            std::shared_ptr<Entity> ptr2 = std::make_shared<Entity>();
            ptr1 = ptr2; // sharing same resource
            ptr3 = ptr2; // a weak pointer.
        }
    }

    return 0;
}
