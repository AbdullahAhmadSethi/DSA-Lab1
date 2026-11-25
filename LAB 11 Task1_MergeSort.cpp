#include <iostream>

using namespace std;

int total = 0;

// PRINT THE WHOLE ARRAY
void printArr(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

// MERGE TWO SORTED HALVES arr[low..mid] AND arr[mid+1..high], O(N)
void merge(int arr[], int low, int mid, int high) {
    int n1 = mid - low + 1, n2 = high - mid;
    int* L = new int[n1];
    int* R = new int[n2];

    // COPY BOTH HALVES INTO TEMPORARY ARRAYS
    for (int i = 0; i < n1; i++) L[i] = arr[low + i];
    for (int j = 0; j < n2; j++) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = low;

    // <= KEEPS EQUAL ELEMENTS IN ORIGINAL ORDER (STABLE)
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    // COPY WHATEVER IS LEFT IN EITHER HALF
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    delete[] L;
    delete[] R;

    cout << "merge [" << low << ".." << high << "]  ->  ";
    printArr(arr, total);
}

// SPLIT IN HALVES, SORT EACH, THEN MERGE, O(N LOG N)
void mergeSort(int arr[], int low, int high) {
    if (low >= high) return;

    int mid = low + (high - low) / 2;
    mergeSort(arr, low, mid);
    mergeSort(arr, mid + 1, high);
    merge(arr, low, mid, high);
}

// RUN ONE TEST CASE WITH A LABEL
void runTest(const char* name, int arr[], int n) {
    total = n;
    cout << "\n" << name << endl;
    cout << "Before: ";
    printArr(arr, n);

    mergeSort(arr, 0, n - 1);

    cout << "After : ";
    printArr(arr, n);
}

int main() {
    int a[] = {35, 12, 43, 8, 51, 27, 19};
    int b[] = {1, 2, 4, 5, 8};
    int c[] = {8, 5, 4, 2, 1};
    int d[] = {5, 2, 5, 1, 2};
    int e[] = {42};
    int* f = new int[0];

    runTest("Main trace", a, 7);
    runTest("Already sorted", b, 5);
    runTest("Reverse sorted", c, 5);
    runTest("Repeated values", d, 5);
    runTest("Single element (n = 1)", e, 1);
    runTest("Empty array (n = 0)", f, 0);

    delete[] f;

    // EXTRA SPACE: L AND R TOGETHER HOLD UP TO N ELEMENTS, SO O(N)
    return 0;
}
