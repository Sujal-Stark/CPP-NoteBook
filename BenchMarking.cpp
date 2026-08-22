#include <iostream>
#include <chrono>
#include <array>
#include <memory>

/*
    Measuring the performance in C++ can be in many ways but here we are using chrono timer
    along with RAII Rsource Acqisition Is Initialization by Starting the timer while
    creating a class instance and stopping when the class gets destroyed.



*/

class BenchMarker
{
    std::chrono::time_point<std::chrono::high_resolution_clock> current;

public:
    BenchMarker()
    {
        this->current = std::chrono::high_resolution_clock::now();
    }

    ~BenchMarker()
    {
        std::chrono::time_point<std::chrono::high_resolution_clock> end;

        end = std::chrono::high_resolution_clock::now();

        int64_t start = std::chrono::time_point_cast<std::chrono::microseconds>(current)
                            .time_since_epoch()
                            .count();

        int64_t finish = std::chrono::time_point_cast<std::chrono::microseconds>(end)
                             .time_since_epoch()
                             .count();

        int64_t diff = finish - start;

        std::cout << diff << "us - " << (diff * 0.001) << "ms\n";
    }
};

int main(int argc, char const *argv[])
{

    int value = 0;

    {
        BenchMarker bm;

        for (int i = 0; i < 1000000; i++)
        {
            value += 2;
        }
    }

    std::cout << value << std::endl;

    // testing pointers

    struct Coordinates
    {
        int x;
        int y;
    };

    std::cout << "Make Shared\n";

    {
        std::array<std::shared_ptr<Coordinates>, 1000> pointerArray;

        BenchMarker bm;

        for (int i = 0; i < pointerArray.size(); i++)
        {
            pointerArray[i] = std::make_shared<Coordinates>();
        }
    }

    std::cout << "New Shared\n";

    {
        std::array<std::shared_ptr<Coordinates>, 1000> pointerArray;

        BenchMarker bm;

        for (int i = 0; i < pointerArray.size(); i++)
        {
            pointerArray[i] = std::shared_ptr<Coordinates>(new Coordinates());
        }
    }

    std::cout << "Make Unique\n";

    {
        std::array<std::unique_ptr<Coordinates>, 1000> pointerArray;

        BenchMarker bm;

        for (int i = 0; i < pointerArray.size(); i++)
        {
            pointerArray[i] = std::make_unique<Coordinates>();
        }
    }

    return 0;
}
