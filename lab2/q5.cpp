#include <iostream>
#include <omp.h>
#include <algorithm>
#include<ctime>
#include <iomanip>  // for setting upto how much decimal places need to be shown in cout
using namespace std;


int choosePivot(int low, int high, int type) {  //for choosing the position of pivot
    if (type == 0)       
        return low;
    else if (type == 1)  
        return high;
    else                 
        return (low + high) / 2;
}


int partition(int arr[], int low, int high, int pivotIndex) {  //finding pivot position function
    int pivot = arr[pivotIndex];  
    swap(arr[low], arr[pivotIndex]);
    int i = low + 1, j = high;

    while (true) {
        while (i <= high && arr[i] <= pivot) i++;
        while (j >= low && arr[j] > pivot) j--;
        if (i < j) swap(arr[i], arr[j]);
        else break;
    }
    swap(arr[low], arr[j]);
    return j;
}


void quickSort_sequential(int arr[], int low, int high, int pivotType) {  //sequential quickSort
    if (low < high) {
        int pivotIndex = choosePivot(low, high, pivotType);
        int p = partition(arr, low, high, pivotIndex);

        quickSort_sequential(arr, low, p - 1, pivotType);
        quickSort_sequential(arr, p + 1, high, pivotType);
    }
}

void quickSort_task(int arr[], int low, int high, int pivotType) {   //parallel quickSort
    if (low < high) {
        int pivotIndex = choosePivot(low, high, pivotType);
        int p = partition(arr, low, high, pivotIndex);

        #pragma omp task shared(arr)                       //shows that this is an independant task and the arr variable is shared among other task
        quickSort_task(arr, low, p - 1, pivotType);

        #pragma omp task shared(arr)
        quickSort_task(arr, p + 1, high, pivotType);
    }
}

int main() {
    int n, pivotType;
    cout << "Enter number of elements: ";
    cin >> n;

    int *arr1 = new int[n];    //dynamic allocation of arr
    int *arr2 = new int[n];

    srand(time(0));
    for (int i = 0; i < n; i++) {
        arr1[i]=rand()%100;
        arr2[i] = arr1[i];  // copy for parallel version
    }

    cout << "Choose Pivot Type (0=First, 1=Last, 2=Middle): ";
    cin >> pivotType;

    
    double start_seq = omp_get_wtime();
    quickSort_sequential(arr1, 0, n - 1, pivotType);
    double end_seq = omp_get_wtime();

   
    double start_par = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single       //saying it starts as single then divides into task and subtasks in recursions
        quickSort_task(arr2, 0, n - 1, pivotType);
    }
    double end_par = omp_get_wtime();

    cout << fixed << setprecision(6);
    cout << "\nSorted Array : ";
    for (int i = 0; i < n; i++) cout << arr1[i] << " ";
    cout << "\nSequential Execution Time : " << (end_seq - start_seq) << " seconds" << endl;

    cout << "\nParallel Execution Time : " << (end_par - start_par) << " seconds" << endl;

    delete[] arr1;
    delete[] arr2;
    return 0;
}
