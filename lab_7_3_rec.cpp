#include <iostream>
#include <iomanip>

using namespace std;

void Create_Matrix(int** matr, int rows, int colums, int i, int j) {
    if (i < rows) {
        if (j < colums) {
            matr[i][j] = -1 + rand() % (10 + 1 + 1);
            Create_Matrix(matr, rows, colums, i, j + 1);
        }
        else
            Create_Matrix(matr, rows, colums, i + 1, 0);
    }
}

void Print_Matrix(int** matr, int rows, int colums, int i, int j) {
    if (i < rows) {
        if (j < colums) {
            cout << setw(8) << matr[i][j];
            Print_Matrix(matr, rows, colums, i, j + 1);
        }
        else {
            cout << endl << endl;
            Print_Matrix(matr, rows, colums, i + 1, 0);
        }
    }
    else
        cout << endl << endl;
}

void Negative_Search(int** matr, int rows, int colums, int* arr, int& k, int i, int j, bool NoNegElm) {
    if (i < rows) {
        if (j < colums) {
            if (matr[i][j] < 0) {

                NoNegElm = false;
                Negative_Search(matr, rows, colums, arr, k, i, j + 1, NoNegElm);
            }
            else
                Negative_Search(matr, rows, colums, arr, k, i, j + 1, NoNegElm);
        }
        
        else {
            if (NoNegElm == true) {
                arr[k] = i;
                ++k;
            }
            Negative_Search(matr, rows, colums, arr, k, i + 1, 0, true);
            }
    }
}

int Mult_Rows(int** matr, int colums, int i1, int j, int mult) {
    if (j < colums) {
        mult *= matr[i1][j];
        return Mult_Rows(matr, colums, i1, j + 1, mult);
    }
    return mult;
}

void Mult_Arr(int* arr, int* arr1, int k, int** matr, int colums, int i) {
    if (i < k) {
        arr[i] = Mult_Rows(matr, colums, arr1[i], 0, 1);
        Mult_Arr(arr, arr1, k, matr, colums, i + 1);
    }
}


void Arr_Print(int* arr, int k, int i) {
    if (i < k) {
        cout << arr[i] << " ";
        Arr_Print(arr, k, i + 1);
    }
}

void Sum_Diagonals1(int **matr, int rows, int colums, int* arr, int* arr1,int& sum, int i, int k) {
    if (k < rows - 1) {
        if (i < rows - k - 1) {
            sum += matr[i][i + k + 1];
            arr[k] = sum;
            Sum_Diagonals1(matr, rows, colums, arr, arr1, sum, i + 1, k);
        }
        sum = 0;
        Sum_Diagonals1(matr, rows, colums, arr, arr1, sum, 0, k + 1);
    }
}

void Sum_Diagonals2(int** matr, int rows, int colums, int* arr, int* arr1, int& sum, int i, int k) {
    if (k < rows - 1) {
        if (i < rows - k - 1) {
            sum += matr[i + k + 1][i];
            arr1[k] = sum;
            Sum_Diagonals2(matr, rows, colums, arr, arr1, sum, i + 1, k);
        }
        sum = 0;
        Sum_Diagonals2(matr, rows, colums, arr, arr1, sum, 0, k + 1);
    }
}


int main()
{
    bool NoNegElm = true;
    int rows, colums;
    int k = 0;
    int sum = 0; 
    int sum1 = 0;

    cout << "rows "; cin >> rows;
    cout << "colums "; cin >> colums;

    int** matrix = new int* [rows];
    for (int i = 0; i < rows; i++)
        matrix[i] = new int[colums];

    int* negindex = new int[rows];
    int* mult = new int[rows];
    int* sumd = new int[rows];
    int* sumd1 = new int[rows];

    Create_Matrix(matrix, rows, colums, 0, 0);
    Print_Matrix(matrix, rows, colums, 0 ,0);
    Negative_Search(matrix, rows, colums, negindex, k, 0, 0, NoNegElm);
    Mult_Arr(mult, negindex, k, matrix, colums, 0);
    cout << "Multiplication of rows with no negative elements ";
    Arr_Print(mult, k, 0);
    Sum_Diagonals1(matrix, rows, colums, sumd, sumd1, sum, 0, 0);
    cout << endl;
    Sum_Diagonals2(matrix, rows, colums, sumd, sumd1, sum1, 0, 0);
    cout << endl;
    cout << "Sum of upper diagonals  ";
    Arr_Print(sumd, rows - 1, 0);
    cout << endl;
    cout << "Sum of lower diagonals  ";
    Arr_Print(sumd1, rows - 1, 0);
    cout << endl << endl << endl;


    for (int i = 0; i < rows; i++)
        delete[] matrix[i];
    delete[] matrix;

    delete[] negindex;
    delete[] mult;
    delete[]sumd;
    delete[]sumd1;

    return 0;
}

