#include <iostream>
#include <chrono>
#include <thread>

class Timer{
    std::chrono::time_point<std::chrono::system_clock> now, then;
    std::chrono::duration<float> gap;

    public:
    Timer(){
        now = std::chrono::high_resolution_clock::now();
    }

    ~Timer(){
        then = std::chrono::high_resolution_clock::now();
        gap = then - now;

        float ms = gap.count() * 1000.00f;
        std::cout << ms << "ms" << std::endl;

    }
};

void func(){
    Timer timer;

    for(int i = 0; i < 1000; i++){
        std::cout << "Hello Sujal\n";
    }
}

int main(int argc, char const *argv[]){
    using namespace std::literals::chrono_literals;

    auto first = std::chrono::high_resolution_clock::now();
    std::this_thread::sleep_for(1s);
    auto second = std::chrono::high_resolution_clock::now();
    std::chrono::duration<float> gap = second - first;

    std::cout << gap.count() << std::endl;
    
    func();
    return 0;
}
