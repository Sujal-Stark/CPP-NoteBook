#include <iostream>


struct Integers{
    int x;
    int y;
};

int main(int argc, char const *argv[]){
    // case 1
    int a = 50;
    double value = *((double *)&a);
    std::cout << value << std::endl;

    // case 2
    Integers integers = {10, 20};
    int data = *((int *)(&integers));
    std::cout << *(&data + 2) << std::endl;

    // case 3
    double var1 = 12354;
    int* array = (int *)&var1;
    std::cout << array[0] << std::endl;
    std::cout << array[1] << std::endl;
    
    // case 4
    int var2 = 1000234;
    char *array1 = (char *)&var2;
    std::cout << array1[0] << std::endl;
    std::cout << array1[1] << std::endl;
    std::cout << array1[2] << std::endl;
    std::cout << array1[3] << std::endl;

    // case 5
    int y = ((int *)&integers)[1];
    std::cout << y << std::endl;

    // case 6
    int y1 = *((int *)((char *)&integers + 4));
    std::cout << y1 << std::endl;

    std::cin.get();
    return 0;
}
