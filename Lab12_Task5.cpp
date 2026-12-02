#include <iostream>

using namespace std;

int cmp;

// SILENT VERSIONS, ONLY COUNT DATA COMPARISONS
void bubble(int a[], int n, bool opt) {
    for (int p = 0; p < n - 1; p++) {
        bool sw = false;

        for (int j = 0; j < n - 1 - p; j++) {
            cmp++;
            if (a[j] > a[j + 1]) { swap(a[j], a[j + 1]); sw = true; }
        }
        if (opt && !sw) break;
    }
}

void selection(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int m = i;

        for (int j = i + 1; j < n; j++) {
            cmp++;
            if (a[j] < a[m]) m = j;
        }
        if (m != i) swap(a[i], a[m]);
    }
}

void insertion(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i], j = i - 1;

        while (j >= 0) {
            cmp++;
            if (a[j] > key) { a[j + 1] = a[j]; j--; }
            else break;
        }
        a[j + 1] = key;
    }
}

int partition(int a[], int low, int high) {
    int pv = a[high], i = low - 1;

    for (int j = low; j < high; j++) {
        cmp++;
        if (a[j] <= pv) swap(a[++i], a[j]);
    }
    swap(a[i + 1], a[high]);
    return i + 1;
}

void quick(int a[], int low, int high) {
    if (low >= high) return;

    int p = partition(a, low, high);
    quick(a, low, p - 1);
    quick(a, p + 1, high);
}

// CHECK ASCENDING ORDER
bool ok(int a[], int n) {
    for (int i = 1; i < n; i++) if (a[i - 1] > a[i]) return false;
    return true;
}

// RUN ONE ALGORITHM ON A FRESH COPY
int test(int algo, int src[], int n) {
    int* a = new int[n + 1];
    for (int i = 0; i < n; i++) a[i] = src[i];
    cmp = 0;

    if (algo == 0) bubble(a, n, false);
    else if (algo == 1) bubble(a, n, true);
    else if (algo == 2) selection(a, n);
    else if (algo == 3) insertion(a, n);
    else quick(a, 0, n - 1);

    int c = ok(a, n) ? cmp : -1;
    delete[] a;
    return c;
}

int main() {
    const char* names[] = {"Bubble", "BubOpt", "Select", "Insert", "Quick"};
    const char* tests[] = {"Mixed", "Sorted", "Reverse", "Rep/Neg", "Single", "Empty"};
    int d0[] = {6, 2, 4, 5, 1}, d1[] = {1, 2, 4, 5, 6}, d2[] = {6, 5, 4, 2, 1};
    int d3[] = {4, -1, 4, 2, -1}, d4[] = {7}, d5[] = {0};
    int* d[] = {d0, d1, d2, d3, d4, d5};
    int len[] = {5, 5, 5, 5, 1, 0};

    cout << "Comparisons (-1 means NOT sorted)\nTest\t";
    for (int a = 0; a < 5; a++) cout << names[a] << "\t";
    cout << endl;

    for (int t = 0; t < 6; t++) {
        cout << tests[t] << "\t";
        for (int a = 0; a < 5; a++) cout << test(a, d[t], len[t]) << "\t";
        cout << endl;
    }
    return 0;
}
