#include <iostream>

using namespace std;

long long cmp = 0;
int total = 0;
bool trace = false;

// PRINT THE WHOLE ARRAY
void printArr(int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

// LOMUTO PARTITION WITH LAST ELEMENT AS PIVOT, O(N)
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {
        cmp++;
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    // PLACE PIVOT BETWEEN THE SMALLER AND LARGER REGIONS
    swap(arr[i + 1], arr[high]);

    if (trace) {
        cout << "pivot " << pivot << "  pi " << i + 1 << "  ->  ";
        printArr(arr, total);
    }
    return i + 1;
}

// SORT BOTH SIDES OF THE PIVOT, pi IS EXCLUDED, O(N LOG N) AVERAGE
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// RUN ONE TEST CASE, OPTIONALLY PRINTING EVERY PARTITION
void runTest(const char* name, int arr[], int n, bool t) {
    cout << "\n" << name << endl;
    cout << "Before: ";
    printArr(arr, n);

    cmp = 0;
    total = n;
    trace = t;
    quickSort(arr, 0, n - 1);

    cout << "After : ";
    printArr(arr, n);
    cout << "Comparisons: " << cmp << endl;
}

int main() {
    int a[] = {2, 1, 5, 4, 6, 3};
    int b[] = {35, 12, 43, 8, 51, 27, 19};
    int c[] = {5, 1, 4, 2, 8};
    int d[] = {1, 2, 4, 5, 8};
    int e[] = {8, 5, 4, 2, 1};
    int f[] = {7, 7, 7, 7, 7};
    int g[] = {42};
    int* h = new int[0];

    runTest("Trace 1", a, 6, true);
    runTest("Trace 2", b, 7, true);
    runTest("Random order", c, 5, false);
    runTest("Already sorted", d, 5, false);
    runTest("Reverse sorted", e, 5, false);
    runTest("Repeated values", f, 5, false);
    runTest("Single element (n = 1)", g, 1, false);
    runTest("Empty array (n = 0)", h, 0, false);

    delete[] h;

    // SORTED AND REVERSE INPUT GIVE N(N-1)/2 COMPARISONS = O(N^2)
    return 0;
}
