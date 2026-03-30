// swap helper function for quicksort
void swap(int *indices, int *array, int i, int j) {
	// swap values
	int temp = array[i];
	array[i] = array[j];
	array[j] = temp;
	// swap indices
	temp = indices[i];
	indices[i] = indices[j];
	indices[j] = temp;
}

// partition helper function for quicksort
int partition(int *indices, int *array, int low, int high) {
	// choose first element as pivot
	int pivot = array[low];
	// i - first index after pivot
	int i = low+1;
	for (int j = low+1; j <= high; j++) {
		if (array[j] < pivot) {
			// bring elements smaller than pivot to the first part of the array
			swap(indices, array, i, j);
			// move pivot forward
			i++;
		}
	}
	// move pivot to proper it's index
	swap(indices, array, i-1, low);
	// return pivot index
	return i-1;
}

// quicksort that also saves original indices of numbers
void quicksort(int *indices, int *array, int start, int end) {
	if (start >= end) return;
	int pivot_index = partition(indices, array, start, end);
	quicksort(indices, array, start, pivot_index-1);
	quicksort(indices, array, pivot_index+1, end);
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
	// create array for remembering original indices
	int *indices = (int*) malloc(numsSize*sizeof(int));
	for (int i = 0; i < numsSize; i++) {
		indices[i] = i;
	}
	// run quicksort that saves original indices
	quicksort(indices, nums, 0, numsSize-1);
	// i, j - indices in sorted array of solution
	int i = 0;
	int j = numsSize-1;
	// we assume that a solution exists, so no need to check if indices cross
	while (nums[i] + nums[j] != target) {
		// keep moving indices closer together until we reach the result
		while (nums[i] + nums[j] < target) i++;
		while (nums[i] + nums[j] > target) j--;
	}
	*returnSize = 2;
	int *result = (int*) malloc(2*sizeof(int));
	// get original indices
	result[0] = indices[i];
	result[1] = indices[j];
	free(indices);
	return result;
}

