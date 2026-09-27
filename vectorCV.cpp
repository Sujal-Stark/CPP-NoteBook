#include <iostream>

/*
   #Notes: 
*/


/*
   #Doubts: 
*/
class Cartesian{
    public:
    int x;
    int y;
    int z;

    Cartesian(){
        this->x = 0;
        this->y = 0;
        this->z = 0;
    }

    Cartesian(int scalar){
        this->x = scalar;
        this->y = scalar;
        this->z = scalar;
    }

    Cartesian(int _x, int _y, int _z){
        this->x = _x;
        this->y = _y;
        this->z = _z;
    }

    Cartesian(const Cartesian& it){
        this->x = it.x;
        this->y = it.y;
        this->z = it.z;

        std::cout << "Copied\n";
    }

    Cartesian(Cartesian&& it){
        this->x = it.x;
        this->y = it.y;
        this->z = it.z;

        std::cout << "Moved\n";
    }

    ~Cartesian(){
        std::cout << "(" 
            << this->x << ", " 
            << this->y << ", " 
            << this->z 
        <<  ") Destroyed\n";
    }

    Cartesian& operator=(const Cartesian& it){
        this->x = it.x;
        this->y = it.y;
        this->z = it.z;
        std::cout << "Copy Assigned\n";
        return *this;
    }

    Cartesian& operator=(Cartesian&& it){
        this->x = it.x;
        this->y = it.y;
        this->z = it.z;
        std::cout << "Move Assigned\n";
        return *this;
    }

    friend std::ostream& operator<< (std::ostream& oss, const Cartesian& it){
        oss << "( " << it.x << ", " << it.y << ", " << it.z << " )";
        return oss;
    }
};

template<typename T>
class VectorCV{
    private:
    T* array = nullptr;
    size_t capacity = 0;
    size_t length = 0;

    void allocate(size_t size){
        if(size < 0)throw std::runtime_error("Can't allocate memory with negative values");
        std::cout << "Under Allocation!!\n";
        this->capacity = size;

        T* temp = new T[size];

        size_t limit = size < this->length? this->capacity : this->length;

        for(size_t i = 0; i < limit; i++){
            temp[i] = std::move(this->array[i]);
        }

        delete[] this->array;
        
        this->array = temp;

        this->capacity = size;
    }

    public:
    VectorCV(){
        allocate(2);
    }

    ~VectorCV(){
        std::cout << "DELETING VECTOR\n";
        delete[] this->array;
    }

    void add(const T& value){
        if(this->length >= this->capacity)allocate(this->capacity + this->capacity/2);

        this->array[this->length] = value;

        this->length++;
    }

    void add(T&& value){
        if(this->length >= this->capacity)allocate(this->capacity + this->capacity/2);

        this->array[this->length] = std::move(value);

        this->length++;
    }

    void clear(){
        for(size_t i = 0; i < this->length; i++){
            this->array[i].~T();
        }
    }

    template<typename... Args> // variatic Template
    T& emplaceBack(Args&&... arguments){
        if(this->length >= this->capacity){
            allocate(this->capacity + this->capacity / 2);
        }

        // this->array[this->length] = T(std::forward<Args>(arguments)...);\

        new (&this->array[this->length]) T(std::forward<Args>(arguments)...);

        return this->array[this->length++];
    }

    size_t size() const {
        return this->length;
    }

    void deleteLast(){
        if(this->length > 0){
            this->length--;
            this->array[this->length].~T();
            std::cout << "----------------\n";
        }

    }

    T& operator[](size_t idx) {
        if(idx >= this->capacity || idx < 0){
            throw std::runtime_error("Invalid index provided!!");
        }

        return this->array[idx];
    }

    const T& operator[](size_t idx) const {
        if(idx >= this->capacity || idx < 0){
            throw std::runtime_error("Invalid index provided!!");
        }

        return this->array[idx];
    }
};

template<typename T>
void Print(const VectorCV<T>& vector){
    for(size_t i = 0; i < vector.size(); i++){
        std::cout << vector[i] << std::endl;
    }

    std::cout << "--------------------------\n";
}

int main(int argc, char const* argv[]) {
    VectorCV<Cartesian> vec;

    vec.emplaceBack();
    vec.emplaceBack(1, 2, 3);
    vec.emplaceBack(3, 4, 5);
    vec.emplaceBack(100, 200, 300);

    Print(vec);

    vec.deleteLast();
    vec.deleteLast();

    Print(vec);

    vec.clear();
    
    Print(vec);

    return 0;
}