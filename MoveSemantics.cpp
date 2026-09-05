#include <iostream>
#include <stdio.h>
#include <string.h>

/*
   #Notes: It eliminates the need of redundant heap allocation of an object
   when a function returns that object to another place. 
   Instead of: 
   1. Creating an object in function stack
   2. returning it.
   3. A new copy of the object is returned.
   4. Object on stack is deleted.
   
   Move semantics follow this.
   1. Creating an object in function stack
   2. Return it.
   3. The pointer to the object is passed on. (Ownership changed)
   4. The variable which was holding the location is set to null
   5. destructor now deletes null_ptr which has no effect.

   This procudure reduces heap allocation -> makes execution faster.
*/


/*
   #Doubts: 
*/


class String{
    char* m_data;
    u_int32_t size;

    public:
    String() = default;

    String(const char* data){
        std::cout << "CREATED\n";

        this->size = strlen(data);
        this->m_data = new char[this->size];
        memcpy(this->m_data, data, this->size);
    }

    // Copy Constructor.
    String(const String& str){
        std::cout << "COPIED\n";
        this->size = str.getSize();
        this->m_data = new char[this->size];
        memcpy(this->m_data, str.getData(), this->size);
    }

    // move semantics.
    String(String&& str){
        std::cout << "MOVED\n";

        this->size = str.getSize();
        m_data = str.getData();
        str.setNULL();

    }

    ~String(){
        std::cout << "DELETED\n";
        delete m_data;
    }

    u_int32_t getSize() const{
        return this->size;
    }

    char* getData() const{
        return this->m_data;
    }

    void setNULL(){
        // For safe data clean in Move semantics.
        this->size = 0;
        this->m_data = nullptr;
    }
};


class Entity{
    String NAME;

    public:
    Entity(const String& name) : NAME(name){
    }

    Entity(String&& name) : NAME(std::move(name)){

    };

    void print(){
        std::cout << this->NAME.getData() << "\n";
    }
};

int main(int argc, char const* argv[]) {
    Entity entity(String("STARK"));
    entity.print();
    return 0;
}