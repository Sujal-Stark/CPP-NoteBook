#include <iostream>
#include <chrono>

/*
   
*/

class BenchMarker{
    std::chrono::time_point<std::chrono::high_resolution_clock> current;
    
    public:
    BenchMarker(){
        this->current = std::chrono::high_resolution_clock::now();
    }
    
    ~BenchMarker(){
        std::chrono::time_point<std::chrono::high_resolution_clock> end;
        
        end = std::chrono::high_resolution_clock::now();
    
        int64_t start = std::chrono::time_point_cast<std::chrono::microseconds>(current)
        .time_since_epoch().count();
    
        int64_t finish = std::chrono::time_point_cast<std::chrono::microseconds>(end)
        .time_since_epoch().count();
        
    
        int64_t diff = finish - start;
    
        std::cout << diff << "us - " << (diff * 0.001) << "ms\n";
    }
};

static u_int32_t count = 0;


void* operator new(size_t len){
    count++;

    return malloc(len);
}

class String_View{
    const char * pointer;
    int start = 0;
    int finish = 0;


    public:
    String_View(const char* ptr, int start, int finish){
        this->pointer = ptr;
        this->start = start;
        this->finish = finish;
    }

    int startingIndex() const {
        return this->start;
    }

    int lastIndex() const {
        return this->finish;
    }

    int size() const {
        return this->finish - this->start;
    }

    char getCharacter(int i) const {
        if(i < 0 || i >= this->size())throw std::runtime_error(
            "Array index is out of bound"
        );

        return *(this->pointer + (i + this->start));
    }
};

std::ostream& operator<< (std::ostream& oss, const String_View& view){
    for(int i = 0; i < view.size(); i++){
        oss<<view.getCharacter(i);
    }

    return oss;
}

#define OPTIMIZATION 1

int main(int argc, char const* argv[]) {
    std::string mySting = "This is a very long string and i am gonna optimize, futher i am thinking to push this code into git hub";

#if OPTIMIZATION
    {
        BenchMarker bm;

        for(int i = 0; i < 10000000; i++){
            String_View view1 = String_View(mySting.c_str(), 5, mySting.size());
            // std::cout << "Part1: " << view1 << std::endl;
        
        
            String_View view2 = String_View(mySting.c_str(), 0, mySting.size());
            // std::cout << "Part2: " << view2 << std::endl;
        }
    }
#else
    {
        BenchMarker bm;

        for(int i = 0; i < 10000000; i++){
            std::string partString1 = mySting.substr(5, mySting.size());
            // std::cout << "Part 1: " << partString1 << std::endl;
        
            std::string partString2 = mySting.substr(0, mySting.size());
            // std::cout << "Part 2: " << partString2 << std::endl;
        }
    }

#endif
    std::cout << "number of allocation: " << count << "\n";
    return 0;
}