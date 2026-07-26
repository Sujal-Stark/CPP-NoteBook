#include <iostream>

struct Matrix{
    int** mat;
    int row;
    int col;

    public:
    Matrix(int** _mat, int _row, int _col){
        this->mat = _mat;
        this->row = _row;
        this->col = _col;
    }

    ~Matrix(){
        for(int i = 0; i < row; i++){
            delete[] mat[i];
        }

        delete[] mat;


        std::cout << "Removed Mother fucker" << std::endl;
    }
};

std::ostream& operator<<(std::ostream& oss, const Matrix& matrix){
    oss << "[ ";

    for(int i = 0; i < matrix.row; i++){
        oss << "[ ";
        for(int j = 0; j < matrix.col; j++){
            oss << matrix.mat[i][j] << " ";
        }
        oss << "]";
    }

    oss << " ]";
    
    return oss;
}

int main(int argc, char const *argv[]){
    int* oneD = new int[5]; // Pointer to an Integer Array

    for(int i = 0; i < 20; i++){
        std::cout << oneD[i] << std::endl;
    }

    int** twoD = new int*[5]; // Poitner to an array of Integer Array Pointer

    for(int i = 0; i < 5; i++){
        twoD[i] = new int[5];
    }

    for(int i = 0; i < 5; i++){
        for(int j = 0; j < 5; j++){
            twoD[i][j] = (i + 1) * (j + 1);
        }
    }

    Matrix *mat = new Matrix(twoD, 5, 5);
    std::cout << *(mat) << std::endl;

    delete mat;
    return 0;
}
