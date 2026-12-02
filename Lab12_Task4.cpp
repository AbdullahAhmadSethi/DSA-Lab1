#include <iostream>

using namespace std;

int cmp = 0;
bool trace = false;

void show(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// LOMUTO PARTITION, LAST ELEMENT IS PIVOT, O(N)
int partition(int arr[], int low, int high, int n) {
    int pivot = arr[high], i = low - 1;

    if (trace) cout << "  low=" << low << " high=" << high << " pivot=" << pivot << endl;

    for (int j = low; j < high; j++) {
        cmp++;

        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }

        if (trace) {
            cout << "  j=" << j << " i=" << i << " -> ";
            show(arr, n);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// RECURSIVE QUICK SORT, AVG O(N LOG N), WORST O(N^2)
void quickSort(int arr[], int low, int high, int n) {
    if (low >= high) return;

    int p = partition(arr, low, high, n);

    cout << "Pivot " << arr[p] << " at index " << p << ": ";
    for (int k = 0; k < n; k++) {
        if (k == p) cout << "[" << arr[k] << "] ";
        else cout << arr[k] << " ";
    }
    cout << " | left " << low << ".." << p - 1 << ", right " << p + 1 << ".." << high << endl;
    trace = false;

    quickSort(arr, low, p - 1, n);
    quickSort(arr, p + 1, high, n);
}

void run(int src[], int n, bool t) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = 0;
    trace = t;

    cout << "Quick sort on: ";
    show(src, n);

    quickSort(a, 0, n - 1, n);
    cout << "  Sorted: ";
    show(a, n);
    cout << "  Comparisons: " << cmp << "\n" << endl;
}

int main() {
    int a[] = {6, 2, 4, 5, 3};
    int b[] = {1, 2, 3, 4, 5};
    int c[] = {5, 4, 3, 2, 1};
    int d[] = {3, 3, 3, 3, 3};

    run(a, 5, true);
    run(b, 5, false);
    run(c, 5, false);
    run(d, 5, false);

    // SORTED INPUT GIVES EMPTY LEFT SIDE AND N-1 ON THE RIGHT
    return 0;
}
