#include <iostream>

using namespace std;

int cmp = 0, swp = 0;

void show(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// NORMAL BUBBLE SORT, N - 1 PASSES, O(N^2)
void bubbleSort(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        for (int j = 0; j < n - 1 - pass; j++) {
            cmp++;

            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swp++;
            }
        }
        cout << "  Pass " << pass + 1 << ": ";
        show(arr, n);
    }
}

// OPTIMIZED, STOPS WHEN A PASS HAS NO SWAPS, BEST CASE O(N)
void bubbleSortOptimized(int arr[], int n) {
    for (int pass = 0; pass < n - 1; pass++) {
        bool swapped = false;

        for (int j = 0; j < n - 1 - pass; j++) {
            cmp++;

            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
                swp++;
                swapped = true;
            }
        }
        cout << "  Pass " << pass + 1 << ": ";
        show(arr, n);

        if (!swapped) break;
    }
}

void run(int src[], int n, bool opt) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = swp = 0;

    cout << (opt ? "Optimized" : "Normal") << " bubble sort on: ";
    show(src, n);

    if (opt) bubbleSortOptimized(a, n);
    else bubbleSort(a, n);

    cout << "  Comparisons: " << cmp << "  Swaps: " << swp << "\n" << endl;
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};

    run(mixed, 5, false);
    run(mixed, 5, true);
    run(sorted, 5, false);
    run(sorted, 5, true);

    // OPTIMIZED STOPS EARLY ON SORTED INPUT, PASS 1 HAS NO SWAPS
    return 0;
}
