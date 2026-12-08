#include <stdio.h>
#include <vector>
#include <omp.h>
#include <iostream>
#include <iomanip>
#include <random>
#include <string>
using namespace std;


// Generate a random square matrix
vector<vector<int>> generateMatrix(int size, mt19937& rng) {

    vector<vector<int>> matrix(size, vector<int>(size));

    uniform_int_distribution<int> dist(0, 9);

    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matrix[i][j] = dist(rng);
        }
    }

    return matrix;
}


// OpenMP matrix multiplication
vector<vector<int>> test_p_multiply(
    const vector<vector<int>>& matrix1,
    const vector<vector<int>>& matrix2) {

    int n = matrix1.size();
    int m = matrix1[0].size();
    int q = matrix2[0].size();

    vector<vector<int>> result(n, vector<int>(q, 0));

    double start = omp_get_wtime();

#pragma omp parallel for num_threads(4) schedule(static)
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < m; k++) {
                result[i][j] += matrix1[i][k] * matrix2[k][j];
            }
        }
    }

    double end = omp_get_wtime();

    cout << "Execution time: "
        << fixed << setprecision(6)
        << end - start << " seconds\n";

    return result;
}


// Main function
int main() {

    // Dataset dimensions
    vector<int> sizes = { 128, 256, 512, 1024 };

    // Fixed random seed for reproducibility
    mt19937 rng(42);

    cout << "========================================\n";
    cout << "       OPENMP MATRIX MULTIPLICATION      \n";
    cout << "========================================\n";

    for (int size : sizes) {

        cout << "\nDataset: " << size << " x " << size << endl;

        // Generate input matrices
        vector<vector<int>> matrix1 = generateMatrix(size, rng);
        vector<vector<int>> matrix2 = generateMatrix(size, rng);

        cout << "Matrices generated successfully.\n";

        // Perform multiplication
        vector<vector<int>> result =
            test_p_multiply(matrix1, matrix2);

        cout << "Multiplication completed.\n";

        // Release memory before next dataset
        matrix1.clear();
        matrix2.clear();
        result.clear();
    }

    cout << "\n========================================\n";
    cout << "          ALL TESTS COMPLETED            \n";
    cout << "========================================\n";

    return 0;
}