#include <iostream>
#include <future>
#include <vector>

/*
    std::async is a part of C++ 17 under Future Libary
*/

void doSomething(){
    for(int i = 0; i < 100000; i++){
        std::cout << i + 1 << std::endl;
    }
}

void func(){
    std::future<void> loaders[100];

    for(int i = 0; i < 100; i++){
        loaders[i] = std::async(std::launch::async, doSomething);
    }
}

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
    
        std::cout << diff << "us - " << (diff * 0.000001) << "s\n";
    }
};

int main(int argc, char const* argv[]) {
    #define MODE 1

    #if MODE
    {
        BenchMarker bm;
        
        func();
    }
    
    #else 
    {
        BenchMarker bm;
        for(int i = 0; i < 100; i++){
            doSomething();
        }
    }

    #endif

    return 0;
}