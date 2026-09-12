#include <iostream>

/*
   #Notes: Here we are trying to create our own Vector Template class which mimics the operation of 
   STL std::Vector<T> class to understand how better api's are written inside C++
*/


/*
   #Doubts: 
*/


template<typename T>
class Vector{
    T* array = nullptr;
    size_t len = 10;
    size_t size = 0;

    bool underThreshold(int num){
        return (4 * (num + 1)) < (3 * this->len);
    }

    public:
    Vector(){
        this->array = new T[this->len];
    }

    size_t length() const{
        return this->size;
    }

    void add(const T& val) {
        if(!underThreshold(this->size + 1)){
            T* temp = this->array;
            this->len *= 2;
            this->array = new T[this->len];

            for(size_t i = 0; i < this->length(); i++){
                this->array[i] = temp[i];
            }

            delete[] temp;
        }

        this->array[this->size++] = val;
    }

    T& get(size_t idx) const{
        if(idx < 0 || idx >= this->size){
            throw std::runtime_error("Array index out of bound!!");
        }

        return this->array[idx];
    }

    T& operator[](size_t idx) const {
        if(idx < 0 || idx >= this->size){
            throw std::runtime_error("Array index out of bound!!");
        }

        return this->array[idx];
    }

    void replace(size_t idx, const T& val) const {
        if(idx < 0 || idx >= this->size){
            throw std::runtime_error("Array index out of bound!!");
        }

        this->array[idx] = val;
    }

    void remove(size_t idx) const{
        if(idx < 0 || idx >= this->size){
            throw std::runtime_error("Array index out of bound!!");
        }

        for(size_t i = idx + 1; i < this->size; i++){
            this->array[i - 1] = this->array[i];
        }
    }

    friend std::ostream& operator<< (std::ostream& oss, Vector<T>& vec){
        oss << "[ ";

        for(size_t i = 0; i < vec.length(); i++){
            oss << vec[i] <<  " ";
        }

        oss << "]";

        return oss;
    }
};

int main(int argc, char const* argv[]) {
    Vector<int> array;

    array.add(1);
    array.add(2);
    array.add(3);
    array.add(4);
    array.add(5);
    array.add(6);
    array.add(7);
    array.add(8);
    array.add(9);
    array.add(10);

    std::cout << array << std::endl;

    array.replace(3, 100);

    std::cout << array << std::endl;

    array.remove(3);

    std::cout << array << std::endl;
    return 0;
}