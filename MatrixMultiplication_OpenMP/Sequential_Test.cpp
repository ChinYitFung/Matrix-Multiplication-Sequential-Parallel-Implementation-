
#include <iostream>
#include <vector>
#include <iomanip>
using namespace std;

// Function to multiply two matrices
vector<vector<int>> st_multiply(vector<vector<int>>& mat1,
    vector<vector<int>>& mat2) {

    int n = mat1.size();
    int m = mat1[0].size();
    int q = mat2[0].size();

    // Initialize result matrix
    vector<vector<int>> res(n, vector<int>(q, 0));

    // Matrix multiplication
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < q; j++) {
            for (int k = 0; k < m; k++) {
                res[i][j] += mat1[i][k] * mat2[k][j];
            }
        }
    }

    return res;
}
