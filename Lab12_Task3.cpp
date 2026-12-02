#include <iostream>

using namespace std;

int cmp = 0, shifts = 0;

void show(int a[], int n) {
    for (int i = 0; i < n; i++) cout << a[i] << " ";
    cout << endl;
}

// INSERTION SORT USING SHIFTS, STABLE, BEST O(N), WORST O(N^2)
void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; i++) {
        int key = arr[i], j = i - 1, moved = 0;

        // SHIFT BIGGER VALUES RIGHT, CHECK J FIRST
        while (j >= 0) {
            cmp++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                shifts++;
                moved++;
                j--;
            } else break;
        }
        arr[j + 1] = key;

        cout << "  Key " << key << ", shifted " << moved << ": ";
        show(arr, n);
    }
}

void run(const char* name, int src[], int n) {
    int a[10];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = shifts = 0;

    cout << name << ": ";
    show(src, n);

    insertionSort(a, n);
    cout << "  Comparisons: " << cmp << "  Shifts: " << shifts << "\n" << endl;
}

int main() {
    int mixed[] = {6, 2, 4, 5, 1};
    int sorted[] = {1, 2, 4, 5, 6};
    int rev[] = {6, 5, 4, 2, 1};
    int near[] = {1, 2, 4, 3, 5};

    run("Mixed", mixed, 5);
    run("Sorted", sorted, 5);
    run("Reverse", rev, 5);
    run("Nearly sorted", near, 5);

    // > AND NOT >= KEEPS EQUAL KEYS IN ORIGINAL ORDER
    return 0;
}
