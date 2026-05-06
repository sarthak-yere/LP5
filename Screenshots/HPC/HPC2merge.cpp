# include<iostream>
#include<omp.h>
#include<cstdlib>
#include<ctime>
using namespace std;
void merge(int arr[],int l,int m , int r){
    int n1=m-l+1;
    int n2=r-m;

    int *L=new int[n1];
    int *R=new int[n2];

    for(int i=0;i<n1;i++){
        L[i]=arr[l+i];
    }
    for(int j=0;j<n2;j++){
        R[j]=arr[m+1+j];
    }
    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if (L[i]<=R[j]){
            arr[k++]=L[i++];   
        }
        else 
            arr[k++]=R[j++];
    }
    while(i<n1) arr[k++]=L[i++];
    while(j<n2) arr[k++]=R[j++];
    delete[] L;
    delete[] R;

}
// Sequential Merge sort 
void merge_sort_seq(int arr[],int l , int r){
    if(l<r){
        int m=(l+r)/2;
        merge_sort_seq(arr,l,m);
        merge_sort_seq(arr,m+1,r);
        merge(arr,l,m,r);
    }
}
//parallel merge sort
void merge_sort_parallel(int arr[],int l,int r){
    if (l<r){
        int m= (l+r)/2;
        #pragma omp parallel sections
        {
            #pragma omp section
            merge_sort_parallel(arr,l,m);
            #pragma omp section
            merge_sort_parallel(arr,m+1,r);
        }
        merge(arr,l,m,r);
    }
}
int main() {

    int choice, n;

    cout << "1. Manual Input\n";
    cout << "2. Random Input\n";
    cout << "Enter choice: ";
    cin >> choice;

    int *arr1, *arr2;

    // 🔹 Manual Input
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

    // 🔹 Random Input
    else {

        n = 100000;

        arr1 = new int[n];
        arr2 = new int[n];

        srand(time(0));

        for(int i = 0; i < n; i++) {

            arr1[i] = rand() % 10000;
            arr2[i] = arr1[i];
        }

        cout << "\nGenerated 100000 random elements\n";
    }

    double start, end;

    // 🔹 Sequential Merge Sort
    start = omp_get_wtime();

    merge_sort_seq(arr1, 0, n - 1);

    end = omp_get_wtime();

    cout << "\nSequential Time: " << end - start << endl;

    // 🔹 Parallel Merge Sort
    start = omp_get_wtime();

    merge_sort_parallel(arr2, 0, n - 1);

    end = omp_get_wtime();

    cout << "Parallel Time: " << end - start << endl;

    // 🔹 Print first 10 sorted elements
    cout << "\nFirst 10 sorted elements:\n";

    for(int i = 0; i < min(n, 10); i++) {
        cout << arr2[i] << " ";
    }

    cout << endl;

    delete[] arr1;
    delete[] arr2;

    return 0;
}