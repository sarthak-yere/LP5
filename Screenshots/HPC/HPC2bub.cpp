#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>
using namespace std;

// 🔹 Sequential Bubble Sort
void bubble_seq(int arr[], int n) {
    for(int i = 0; i < n; i++) {
        for(int j = 0; j < n - i - 1; j++) {
            if(arr[j] > arr[j+1]) {
                swap(arr[j], arr[j+1]);
            }
        }
    }
}

// 🔹 Parallel Bubble Sort (Odd-Even)
void bubble_parallel(int arr[], int n) {
    bool sorted = false;

    while(!sorted) {
        sorted = true;

        // Even phase
        #pragma omp parallel for
        for(int i = 0; i < n - 1; i += 2) {
            if(arr[i] > arr[i+1]) {
                swap(arr[i], arr[i+1]);
                sorted = false;
            }
        }

        // Odd phase
        #pragma omp parallel for
        for(int i = 1; i < n - 1; i += 2) {
            if(arr[i] > arr[i+1]) {
                swap(arr[i], arr[i+1]);
                sorted = false;
            }
        }
    }
}

int main() {
    int choice, n;

    cout << "1. Manual Input\n2. Random Input\nEnter choice: ";
    cin >> choice;

    int *arr1, *arr2;

    if(choice == 1) {
        cout << "Enter number of elements: ";
        cin >> n;

        arr1 = new int[n];
        arr2 = new int[n];

        cout << "Enter elements:\n";
        for(int i = 0; i < n; i++) {
            cin >> arr1[i];
            arr2[i] = arr1[i];
        }
    } 
    else {
        n = 100000;
        arr1 = new int[n];
        arr2 = new int[n];

        srand(time(0));
        for(int i = 0; i < n; i++) {
            arr1[i] = rand() % 10000;
            arr2[i] = arr1[i];
        }

        cout << "Generated 100000 random elements\n";
    }

    double start, end;

    // 🔹 Sequential
    start = omp_get_wtime();
    bubble_seq(arr1, n);
    end = omp_get_wtime();

    cout << "\nSequential Time: " << end - start << endl;

    // 🔹 Parallel
    start = omp_get_wtime();
    bubble_parallel(arr2, n);
    end = omp_get_wtime();

    cout << "Parallel Time: " << end - start << endl;

    // 🔹 Print only first 10 elements
    cout << "\nFirst 10 sorted elements:\n";
    for(int i = 0; i < min(n, 10); i++) {
        cout << arr2[i] << " ";
    }
    cout << endl;

    delete[] arr1;
    delete[] arr2;

    return 0;
}