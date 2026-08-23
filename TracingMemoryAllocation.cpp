#include <iostream>

/*
   #Notes: 
*/


/*
   #Doubts: 
*/

struct MemoryTracker{
    u_int64_t allocatingMemory = 0;
    u_int64_t deAllocatingMemory = 0;

    void printDifference(){
        std::cout << "Diff: " << allocatingMemory - deAllocatingMemory << "\n";
    }
};

static MemoryTracker tracker;

struct Vecors{
    int x;
    int y;
    int z;
};

void* operator new (size_t size){
    tracker.allocatingMemory += size;
    return malloc(size);
}

void operator delete(void* mem, size_t size){
    tracker.deAllocatingMemory += size;
    free(mem);
}

int main(int argc, char const* argv[]) {
    tracker.printDifference();
    {
        Vecors* vector = new Vecors;
        tracker.printDifference();
        delete vector;
        tracker.printDifference();
    }

    std::cout << "Outside of the block" << std::endl;

    return 0;
}