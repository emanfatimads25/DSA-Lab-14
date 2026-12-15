// Lab 14 - Task 2: Sort the columns of a 2D array based on the values of a given row
// Columns stay intact; only the order of the columns changes.
// Time: O(r*c + c^2) with insertion sort on column indices   Space: O(r*c)
#include <iostream>
using namespace std;

int main() {
    int rows, cols;
    cout << "Enter number of rows and columns: ";
    cin >> rows >> cols;
    if (rows <= 0 || cols <= 0) {
        cout << "Invalid dimensions." << endl;
        return 0;
    }

    // Allocate 2D array dynamically
    int** a = new int*[rows];
    for (int i = 0; i < rows; i++) a[i] = new int[cols];

    cout << "Enter the elements (row by row):" << endl;
    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            cin >> a[i][j];

    int key;
    cout << "Enter row index to sort by (0-based): ";
    cin >> key;
    if (key < 0 || key >= rows) {
        cout << "Row index out of range." << endl;
        return 0;
    }

    char order;
    cout << "Sorting order (A = ascending, D = descending): ";
    cin >> order;
    bool asc = (order == 'A' || order == 'a');

    // Sort an index array of columns by the values in row 'key'
    int* idx = new int[cols];
    for (int j = 0; j < cols; j++) idx[j] = j;

    // Insertion sort (stable)
    for (int i = 1; i < cols; i++) {
        int cur = idx[i];
        int j = i - 1;
        while (j >= 0 &&
               (asc ? a[key][idx[j]] > a[key][cur]
                    : a[key][idx[j]] < a[key][cur])) {
            idx[j + 1] = idx[j];
            j--;
        }
        idx[j + 1] = cur;
    }

    // Build the result by taking whole columns in the new order
    cout << "\nSorted array:" << endl;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << a[i][idx[j]] << "\t";
        cout << endl;
    }

    for (int i = 0; i < rows; i++) delete[] a[i];
    delete[] a;
    delete[] idx;
    return 0;
}