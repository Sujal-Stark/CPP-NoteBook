#include <iostream>
#include <future>
#include <vector>

/*
    std::async is a part of C++ 17 under Future Libary.

    std::async is useful for parallel programming in C++.
    As modern CPU's have multiple core so when we are doing something
    which is operationally heavy like loading a scene in a game or a scene
    component in a game it's ideal to use all the cores available to us 
    rather than letting one core handle all the stuff. In sequential manner
    our program will be very much slow where std::async schedule threads to 
    run over multiple cores so that processing becomes parallel and 
    the world inside our program loads whenever it is ready significantly 
    decreasing the time to complete the task.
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
    
        std::cout << diff << "us - " << (diff * 0.000001) << "s\n";
    }
};


struct Point{
    int x;
    int y;

    Point(int x, int y){
        this->x = x;
        this->y = y;
    }
};

std::mutex mtex; /*
    Mutex is essentially a variable that is used by threads to local a 
    critical section of the code when a thread is acquiring the critical section
    other threads cannot access that portion of code.
*/

void doSomething(std::vector<Point*>* points){
    std::lock_guard<std::mutex>lock(mtex); /*
        Lock Guars is actually locking the resources up here 
        until the mutex value is not changed to unlock state other
        threads cannot acces the code after this. This part of code 
        is known as critical section.
    */

    for(int i = 0; i < 100000; i++){
        points->push_back(new Point(i, i + 1));
    }

    // Destructor of this lock instance is working as unlock for the mutex
}

std::pair<std::future<void>*, std::vector<Point *>*> func(){
    std::future<void>* loaders = new std::future<void>[100];
    std::vector<Point *>* points = new std::vector<Point *>();

    #define MODE 1

    BenchMarker bm;

    #if MODE

    for(int i = 0; i < 100; i++){
        loaders[i] = std::async(std::launch::async, doSomething, points);
    }

    #else

    for(int i = 0; i < 100; i++){
        doSomething(points);
    }

    #endif

    return {loaders, points};
}

int main(int argc, char const* argv[]) {
    auto it = func();

    std::cout << "CAME" << std::endl;

    return 0;
}