#include <iostream>
#include <thread>

static bool stopped = false;

void doowork(){
    using namespace std::chrono_literals;

    for(int i = 0; i < 1000; i++){
        std::cout << "Current number: " << (i + 1) << std::endl;
        std::this_thread::sleep_for(1s);
        if(stopped)break;
    }
}

int main(int argc, char const *argv[]){
    void(*func)() = doowork;

    std::thread myThread = std::thread(
        [](){
            using namespace std::chrono_literals;
            
            std::cout << "Current thread id: " << std::this_thread::get_id() << std::endl;
            
            for(int i = 0; i < 1000; i++){
                std::cout << "Current number: " << (i + 1) << std::endl;
                std::this_thread::sleep_for(1s);
                if(stopped)break;
            }
        }
    );

    // std::thread myThread = std::thread(func);
    
    std::cin.get();
    stopped = true;

    myThread.join();

    std::cout << "Finished.." << std::endl;

    std::cin.get();
    return 0;
}
