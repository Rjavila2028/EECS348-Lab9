#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
using namespace std;

using Matrix = vector<vector<int>>;

// Reads two N×N matrices from file
void readMatrices(ifstream &file, int &N, Matrix &A, Matrix &B) {
    file >> N;
    A = Matrix(N, vector<int>(N));
    B = Matrix(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> A[i][j];
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            file >> B[i][j];
}

// Display matrix with aligned columns
void displayMatrix(const Matrix &mat) {
    for (const auto &row : mat) {
        for (int val : row)
            cout << setw(4) << val;
        cout << endl;
    }
}

// Add two matrices
Matrix addMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            result[i][j] = A[i][j] + B[i][j];
    return result;
}

// Multiply two matrices
Matrix multiplyMatrices(const Matrix &A, const Matrix &B) {
    int N = A.size();
    Matrix result(N, vector<int>(N, 0));
    for (int i = 0; i < N; ++i)
        for (int j = 0; j < N; ++j)
            for (int k = 0; k < N; ++k)
                result[i][j] += A[i][k] * B[k][j];
    return result;
}

// Sum of diagonals
void sumDiagonals(const Matrix &mat) {
    int N = mat.size();
    int mainSum = 0, secondarySum = 0;
    for (int i = 0; i < N; ++i) {
        mainSum += mat[i][i];
        secondarySum += mat[i][N - i - 1];
    }
    cout << "Main Diagonal Sum: " << mainSum << endl;
    cout << "Secondary Diagonal Sum: " << secondarySum << endl;
}

// Swap rows
void swapRows(Matrix &mat, int r1, int r2) {
    int N = mat.size();
    if (r1 >= 0 && r2 >= 0 && r1 < N && r2 < N)
        swap(mat[r1], mat[r2]);
    else
        cout << "Invalid row indices.\n";
}

// Swap columns
void swapCols(Matrix &mat, int c1, int c2) {
    int N = mat.size();
    if (c1 >= 0 && c2 >= 0 && c1 < N && c2 < N) {
        for (int i = 0; i < N; ++i)
            swap(mat[i][c1], mat[i][c2]);
    } else {
        cout << "Invalid column indices.\n";
    }
}

// Update value
void updateValue(Matrix &mat, int row, int col, int newVal) {
    int N = mat.size();
    if (row >= 0 && col >= 0 && row < N && col < N)
        mat[row][col] = newVal;
    else
        cout << "Invalid indices.\n";
}

int main() {
    ifstream file("input.txt");
    if (!file) {
        cout << "Error opening input file.\n";
        return 1;
    }

    int N;
    Matrix A, B;
    readMatrices(file, N, A, B);

    cout << "Matrix A:\n";
    displayMatrix(A);
    cout << "\nMatrix B:\n";
    displayMatrix(B);

    cout << "\nAdded Matrix:\n";
    displayMatrix(addMatrices(A, B));

    cout << "\nMultiplied Matrix:\n";
    displayMatrix(multiplyMatrices(A, B));

    cout << "\nDiagonal Sums of Matrix A:\n";
    sumDiagonals(A);

    cout << "\nSwapping rows 0 and 3 in Matrix A:\n";
    swapRows(A, 0, 3);
    displayMatrix(A);

    cout << "\nSwapping columns 1 and 2 in Matrix A:\n";
    swapCols(A, 1, 2);
    displayMatrix(A);

    cout << "\nUpdating A[2][2] to 99:\n";
    updateValue(A, 2, 2, 99);
    displayMatrix(A);

    file.close();
    return 0;
}
