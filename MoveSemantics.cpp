#include <iostream>
#include <stdio.h>
#include <string.h>
#include <ostream>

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

    void printData() {
        for(int i = 0; i < this->size; i++){
            std::cout << this->m_data[i];
        }

        std::cout << std::endl;
    }

    void setNULL(){
        // For safe data clean in Move semantics.
        this->size = 0;
        this->m_data = nullptr;
    }

    String& operator=(String&& data){
        std::cout << "Move Assignment!\n";

        if(&data != this){
            delete[] this->m_data; /*
                This operation is really important as m_data already has something
                now if we just assign new pointer to it then the address it was pointing
                earlier would be stray leading to memory leak.
            */
    
            this->size = data.getSize();
            this->m_data = new char[this->size];
            this->m_data = data.getData();
            data.setNULL();
        }

        return *this;
    }

    /*
        String& operator=(String& data){
            std::cout << "Copy Assignment!\n";

            if(&data != this){
                delete[] this->m_data; // same reason
        
                this->size = data.getSize();
                this->m_data = new char[this->size];
                memcpy(this->m_data, data.getData(), this->size);
            }

            return *this;
        }
    */
};

std::ostream& operator<<(std::ostream& oss, const String* content){
    if(content == nullptr)oss << "NULL\n";
    else oss << content->getData() << "\n";

    return oss;
}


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

    // std::move
    String data = "STARK";
    // String copied_data = data; // Copy as we all know

    String moved_data1 = (String&&)data; /*
        By explicitly type casting data into temporary String variable
        we bascially triggered the use of move constructor.
        But this type of type casting is unsafe as we may not know the 
        type is convertable or not at run time.
    */

    // std::cout << "Output: " << &data << std::endl; // Gives no output as data is null

    std::cout << "Output: " << &moved_data1 << "\n";

    String moved_data2 = std::move(moved_data1); /*
        In this case we can't put variable data because it's already pointing to nullptr.
        the data is moved to moved_data1 so we have to use that.
    */

    std::cout << "Output: " << &moved_data2 << "\n";

    moved_data2 = std::move(String("DATA THING")); /*
        Here basically move assingment operator will be used because moved_data2 is not
        empty my default so we have to do some extra operation to move the data to moved_data2
    */

    String apple = "apple"; /*
        Implicit conversion
    */

    String dest;
    
    std::cout << "Before Moving:\n";

    std::cout <<"APPLE VAR: ";
    apple.printData();

    std::cout <<"DEST VAR: " << "\n";
    dest.printData();

    dest = std::move(apple);
    std::cout << "CAME\n";

    std::cout << "After Moving:\n";

    std::cout <<"APPLE VAR: ";
    apple.printData();

    std::cout <<"DEST VAR: " << "\n";
    dest.printData();

    return 0;
}