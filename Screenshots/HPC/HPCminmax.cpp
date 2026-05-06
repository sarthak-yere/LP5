#include <iostream>
#include <omp.h>
using namespace std;

int main() {
    int arr[5] = {5, 2, 9, 1, 7};
    int n = 5;

    int min_val = arr[0], max_val = arr[0], sum = 0;

    double start, end;

    // 🔹 Sequential
    start = omp_get_wtime();

    for(int i = 0; i < n; i++) {
        if(arr[i] < min_val) min_val = arr[i];
        if(arr[i] > max_val) max_val = arr[i];
        sum += arr[i];
    }

    double avg = (double)sum / n;

    end = omp_get_wtime();

    cout << "Sequential:\n";
    cout << "Min: " << min_val << "\nMax: " << max_val 
         << "\nSum: " << sum << "\nAvg: " << avg << endl;
    cout << "Time: " << end - start << endl;


    // 🔹 Parallel
    min_val = arr[0];
    max_val = arr[0];
    sum = 0;

    start = omp_get_wtime();

    #pragma omp parallel for reduction(min:min_val) reduction(max:max_val) reduction(+:sum)
    for(int i = 0; i < n; i++) {
        if(arr[i] < min_val) min_val = arr[i];
        if(arr[i] > max_val) max_val = arr[i];
        sum += arr[i];
    }

    avg = (double)sum / n;

    end = omp_get_wtime();

    cout << "\nParallel:\n";
    cout << "Min: " << min_val << "\nMax: " << max_val 
         << "\nSum: " << sum << "\nAvg: " << avg << endl;
    cout << "Time: " << end - start << endl;

    return 0;
}