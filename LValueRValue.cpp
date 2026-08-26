#include <iostream>
#include <string>
/*
   #Notes: 
   LValue -> Locator Value, or a value that has some kind of location.
   RValue -> A value literal like 10, 9, "Stark";
*/


/*
   #Doubts: 
*/

int returnSomething(){
    return 10;
    /*
        This is method is returning a rValue
    */
}

static int data = 5;
int& returnSomethingModifiableLValue(){
    return data; /*
        Returns the reference of data variable not just the value inside 
        data variable as a result it becomes a LValue rather than a RValue
    */
}

int* returnIntPointer(){
    return &data;
    /*
        This function returns a pointer to an integer a hex decimal location
        so it is not an LValue it is an RValue.
        if you can't assign another address to it but 
        if you deference the address you can add new value in that location.
    */
}

void doSomething(int value){
    // doing serious stuff. Very Serious!!
}

void doSomethingWthReference(int& value){
    // Doing something more serious stuff..
}

void takeString(std::string& ref){
    // again doing something very hard stuff that i don't 
    // even know.

    /*
        This method is not going to take r values because 
        r values will be thrown away after the end of line.

        but if we change the signature to const std::string& ref
        then suddenly C++ allows r values as well. Two reasons.
        1. the method will not write the ref variable as a result 
        we can't make changes to a temporarily living value which will 
        be deleted As soon As the method will return 
        2. C++ extends the life of that temporary value till the end 
        of the lifetime of variable (ref)
    */
}

void TAKE_VALUE(std::string& ref){
    // this method will only take LValues    
    std::cout << "[LValue]: " << ref << std::endl;
}

void TAKE_VALUE(std::string&& ref){
    // this method will only take RValue
    std::cout << "[RValue]: " << ref << std::endl;
}

void TAKE_BOTH(const std::string& ref){
    std::cout << "[RValue or LValue]: " << ref << std::endl;
}


int main(int argc, char const* argv[]) {
    int i = 10; /*
        CASE 1
        A RValue 10 is assigned to a LValue i;
    */

    int a = i; /*
        CASE 2
        Here the value of LValue i is assigned in another lValue a;
    */

    /*
        10 = i;
        CASE 3
        definitely not possible because 10 is a not a location where the value of i will
        can be stored 10 it self is a value.
    */

    a = returnSomething(); /*
        same as CASE 1. Here the function is returning an Rvalue.
    */

    
    /*
        returnSomething() = a;
        or returnSomething() = 5;

        Same as CASE 3 because function returns an Rvalue while we are assinging
        something to it.
    */

    std::cout << "Before Modification: " << data << std::endl;
    returnSomethingModifiableLValue() = 10; /*
        This will work becasue the function is returning the reference of 
        modifiable lValue
    */
    std::cout << "After (first) Modification: " << data << std::endl;

    *returnIntPointer() = 15;
    std::cout << "After (second) Modification: " << data << std::endl;

    /*
        returnIntPointer() = nullptr;
        Returns a hex decimal location which is a RValue can't assign
    */

    doSomething(a); /*
        Simply passing a LValue 
        in method's own stack something like this is happening.
        int value = a; CASE 2
    */

    doSomething(10);/*
        passing with RValue
        here something like this is happening..
        int valu = 10; CASE 1
    */

    doSomethingWthReference(a); /*
        Works perfectly fine because the location of a is being
        passed to the function.
    */

    /*
        how ever you can't get any reference from an RValue.
        can you? in normal way you can't because Rvalue isn't having any 
        location.

        doSomethingWthReference(10); fails because 
        we can't do this.. int& value = 10; // 10 has no location currently.       
    */

    /*
        int& ref = 10;
        initial value of reference to non-const must be an lvalue
        but to solvet there is an work around a special case....
        explained below.
    */


    const int& ref = 10; /*
        so why this is happening. It's there to support getting reference from
        both LValue and RValue.
        Probably while compilation this might be happening...
        int temp = 10;
        const int& ref = temp;
    */

    std::string firstName = "Sujal ";
    std::string lastName = "Khan";

    std::string fullName = firstName + lastName;
    
    takeString(firstName); // lValue Confirmed
    takeString(lastName); // LValue fonfrimed
    takeString(fullName); // LValue confirmed
    /*
        takeString(firstName + lastName); // this is rValue 
        why? if we check the overloaded + operator for std::string()
        we can see that it creates a new object at heap and returns it 
        location as a result a new std::string() object is created 
        now the issue starts occurring. as a new std::string() is created 
        this is annonymous as a result it becomes a pure RValue so
        even if the function takes this value as reference the value will be 
        destroyed at teh end of the statement. 

    */
    // takeString(std::string()); same resason annonymous string object.

    TAKE_VALUE(fullName);
    TAKE_VALUE(firstName + lastName);
    return 0;
}