#include <omp.h>
#include <vector>
#include <iostream>

std::vector<std::vector<int>> p_multiply(std::vector<std::vector<int>> &matrix1, std::vector<std::vector<int>> &matrix2) {
	int n = matrix1.size(), m = matrix1[0].size(),
		q = matrix2[0].size();
	
	std::vector<std::vector<int>> result(n, std::vector<int>(q, 0));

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

	// Print the resulting matrix
	for (int i = 0; i < result.size(); i++) {
		for (int j = 0; j < result[i].size(); j++) {
			std::cout << result[i][j] << " ";
		}
		std::cout << std::endl;
	}

	printf("Execution time: %f seconds\n", end - start);

	return result;
}