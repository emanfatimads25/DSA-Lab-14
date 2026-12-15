// Lab 14 - Task 1: Convert an array into a Min-Heap or Max-Heap (in-place)
// Method: Heapify-down starting from the last non-leaf node up to the root.
// Time: O(n)   Space: O(1) extra (in-place)
#include <iostream>
using namespace std;

// Returns true if value a should be above value b in the chosen heap
bool higherPriority(int a, int b, bool isMin) {
    return isMin ? (a < b) : (a > b);
}

// Push arr[i] down until the heap property holds for the subtree at i
void heapifyDown(int arr[], int n, int i, bool isMin) {
    while (true) {
        int best = i;
        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < n && higherPriority(arr[left], arr[best], isMin))
            best = left;
        if (right < n && higherPriority(arr[right], arr[best], isMin))
            best = right;

        if (best == i) break;           // heap property satisfied

        int temp = arr[i];
        arr[i] = arr[best];
        arr[best] = temp;
        i = best;                       // continue down the tree
    }
}

void buildHeap(int arr[], int n, bool isMin) {
    for (int i = n / 2 - 1; i >= 0; i--)    // last non-leaf node -> root
        heapifyDown(arr, n, i, isMin);
}

void printArray(const int arr[], int n) {
    for (int i = 0; i < n; i++) cout << arr[i] << " ";
    cout << endl;
}

int main() {
    int n;
    cout << "Enter number of elements: ";
    cin >> n;
    if (n <= 0) {
        cout << "Invalid size." << endl;
        return 0;
    }

    int* arr = new int[n];
    cout << "Enter " << n << " elements: ";
    for (int i = 0; i < n; i++) cin >> arr[i];

    int choice;
    cout << "Choose heap type (1 = Min-Heap, 2 = Max-Heap): ";
    cin >> choice;

    bool isMin = (choice == 1);

    cout << "Original array: ";
    printArray(arr, n);

    buildHeap(arr, n, isMin);

    cout << (isMin ? "Min-Heap: " : "Max-Heap: ");
    printArray(arr, n);

    delete[] arr;
    return 0;
}