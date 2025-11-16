#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h> 

#define ARRAY_SIZE 10000  
#define MAX_VAL 1000000  
#define NUM_RUNS 100       

void create_random_array(int arr[], int size, int max_val) {
	for (int i = 0; i < size; i++) {
		arr[i] = rand() % (max_val + 1);
	}
}

long long insertion_sort(int arr[], int n) {
	long long comparisons = 0;
	int i, key, j;
	for (i = 1; i < n; i++) {
		key = arr[i];
		j = i - 1;

		while (j >= 0 && (++comparisons, arr[j] > key)) {
			arr[j + 1] = arr[j];
			j = j - 1;
		}
		if (j >= 0) {
			comparisons++;
		}

		arr[j + 1] = key;
	}
	return comparisons;
}

long long shell_sort_basic(int arr[], int n) {
	long long comparisons = 0;

	for (int gap = n / 2; gap > 0; gap /= 2) {
		for (int i = gap; i < n; i++) {
			int temp = arr[i];
			int j;

			for (j = i; j >= gap && (++comparisons, arr[j - gap] > temp); j -= gap) {
				arr[j] = arr[j - gap];
			}
			arr[j] = temp;
		}
	}
	return comparisons;
}

long long shell_sort_optimal(int arr[], int n) {
	long long comparisons = 0;

	int h = 1;
	while (h < n / 3) {
		h = 3 * h + 1;
	}

	for (int gap = h; gap > 0; gap = (gap - 1) / 3) {
		for (int i = gap; i < n; i++) {
			int temp = arr[i];
			int j;

			for (j = i; j >= gap && (++comparisons, arr[j - gap] > temp); j -= gap) {
				arr[j] = arr[j - gap];
			}
			arr[j] = temp;
		}
	}
	return comparisons;
}


int main() {
	srand(time(NULL));

	long long total_insertion_comps = 0;
	long long total_shell_basic_comps = 0;
	long long total_shell_optimal_comps = 0;

	int* original_arr = (int*)malloc(ARRAY_SIZE * sizeof(int));
	int* working_arr = (int*)malloc(ARRAY_SIZE * sizeof(int));

	if (original_arr == NULL || working_arr == NULL) {
		printf("메모리 할당 오류\n");
		return 1;
	}

	printf("%d개 데이터, %d회 실행으로 평균 비교 횟수 측정 시작...\n\n", ARRAY_SIZE, NUM_RUNS);

	for (int i = 0; i < NUM_RUNS; i++) {
		create_random_array(original_arr, ARRAY_SIZE, MAX_VAL);

		memcpy(working_arr, original_arr, ARRAY_SIZE * sizeof(int));
		total_insertion_comps += insertion_sort(working_arr, ARRAY_SIZE);

		memcpy(working_arr, original_arr, ARRAY_SIZE * sizeof(int));
		total_shell_basic_comps += shell_sort_basic(working_arr, ARRAY_SIZE);

		memcpy(working_arr, original_arr, ARRAY_SIZE * sizeof(int));
		total_shell_optimal_comps += shell_sort_optimal(working_arr, ARRAY_SIZE);

		if ((i + 1) % 10 == 0) {
			printf("... %d회 실행 완료\n", i + 1);
		}
	}

	printf("\n--- 최종 결과 (100회 실행 평균) ---\n");

	printf("1. 단순 삽입 정렬 평균 비교 횟수: %.0f 회\n",
		(double)total_insertion_comps / NUM_RUNS);

	printf("2. 기본 쉘 정렬 (N/2) 평균 비교 횟수: %.0f 회\n",
		(double)total_shell_basic_comps / NUM_RUNS);

	printf("3. Knuth 간격 쉘 정렬 평균 비교 횟수: %.0f 회\n",
		(double)total_shell_optimal_comps / NUM_RUNS);

	free(original_arr);
	free(working_arr);

	return 0;
}