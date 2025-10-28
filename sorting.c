#include<stdio.h>
#include<stdlib.h>

// Function to swap two elements
void swap(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

// Partition function for quicksort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];    // Choose last element as pivot
    int i = (low - 1);        // Index of smaller element
    
    for (int j = low; j <= high - 1; j++) {
        // If current element is smaller than or equal to pivot
        if (arr[j] <= pivot) {
            i++;    // Increment index of smaller element
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

// Quicksort function
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        // Partitioning index
        int pi = partition(arr, low, high);
        
        // Recursively sort elements before and after partition
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Function to print array
void printArray(int arr[], int size) {
    printf("Sorted array: ");
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main(){
    int n, i;
    int *ele;
    
    printf("Input number of elements in array: ");
    scanf("%d", &n);
    
    ele = (int*)calloc(n, sizeof(int));
    if (ele == NULL){
        printf("Memory allocation failed!\n");
        return 1;
    }
    
    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; ++i){
        printf("element %d: ", i + 1);
        scanf("%d", ele + i);
    }
    
    printf("\nOriginal array: ");
    for (i = 0; i < n; i++) {
        printf("%d ", ele[i]);
    }
    printf("\n");
    
    // Call quicksort
    quickSort(ele, 0, n - 1);
    
    // Print sorted array
    printArray(ele, n);
    
    // Free allocated memory
    free(ele);
    
    return 0;
}