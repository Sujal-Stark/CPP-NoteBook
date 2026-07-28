#include <iostream>

struct D2{
    int x;
    int y;
};


struct D4{
    union {
        struct {
            int w; int x; int y; int z;
        };
        
        struct{
            D2 a; D2 b;
        };
        
    };
};


std::ostream& operator<< (std::ostream& oss, const D2& coor){
    oss << "[ " << coor.x << ", " << coor.y << " ]";
    return oss;
}

int main(int argc, char const *argv[]){
    D4 coor1 = {1, 2, 3, 4};

    std::cout << coor1.a << std::endl;
    std::cout << coor1.b << std::endl;
    return 0;
}
