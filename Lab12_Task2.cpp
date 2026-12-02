#include <iostream>

using namespace std;

int cmp = 0, swp = 0;

void show(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// SELECTION SORT, MIN GOES TO FRONT EACH PASS, O(N^2)
void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int mn = i;

        for (int j = i + 1; j < n; j++) {
            cmp++;
            if (arr[j] < arr[mn]) mn = j;
        }

        // SWAP ONLY WHEN MIN IS ELSEWHERE
        if (mn != i) {
            swap(arr[i], arr[mn]);
            swp++;
        }
        cout << "  Pass " << i + 1 << ": ";
        show(arr, n);
    }
}

void run(int src[], int n) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = swp = 0;

    cout << "Selection sort on: ";
    show(src, n);

    selectionSort(a, n);
    cout << "  Comparisons: " << cmp << "  Swaps: " << swp << "\n" << endl;
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};

    run(mixed, 5);
    run(sorted, 5);

    return 0;
}
