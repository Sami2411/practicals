#include<iostream>
#include<vector>
#include<omp.h>

using namespace std;

///////////////////////////////////////////////////////////
// Bubble Sort Functions
///////////////////////////////////////////////////////////

void sequentialBubbleSort(vector<int>& arr, int n) {

    for(int i = 0; i < n - 1; i++) {

        for(int j = 0; j < n - i - 1; j++) {

            if(arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

void parallelBubbleSort(vector<int>& arr, int n) {

    for(int i = 0; i < n; i++) {

        // Even Phase
        if(i % 2 == 0) {

            #pragma omp parallel for
            for(int j = 0; j < n - 1; j += 2) {

                if(arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }

        // Odd Phase
        else {

            #pragma omp parallel for
            for(int j = 1; j < n - 1; j += 2) {

                if(arr[j] > arr[j + 1]) {
                    swap(arr[j], arr[j + 1]);
                }
            }
        }
    }
}

///////////////////////////////////////////////////////////
// Merge Sort Functions
///////////////////////////////////////////////////////////

void merge(vector<int>& arr, int low, int mid, int high) {

    vector<int> temp;

    int i = low;
    int j = mid + 1;

    while(i <= mid && j <= high) {

        if(arr[i] <= arr[j]) {
            temp.push_back(arr[i]);
            i++;
        }
        else {
            temp.push_back(arr[j]);
            j++;
        }
    }

    while(i <= mid) {
        temp.push_back(arr[i]);
        i++;
    }

    while(j <= high) {
        temp.push_back(arr[j]);
        j++;
    }

    for(int k = low; k <= high; k++) {
        arr[k] = temp[k - low];
    }
}

void sequentialMergeSort(vector<int>& arr, int low, int high) {

    if(low < high) {

        int mid = (low + high) / 2;

        sequentialMergeSort(arr, low, mid);
        sequentialMergeSort(arr, mid + 1, high);

        merge(arr, low, mid, high);
    }
}

void parallelMergeSort(vector<int>& arr, int low, int high) {

    if(low < high) {

        int mid = (low + high) / 2;

        #pragma omp parallel sections
        {

            #pragma omp section
            {
                parallelMergeSort(arr, low, mid);
            }

            #pragma omp section
            {
                parallelMergeSort(arr, mid + 1, high);
            }
        }

        merge(arr, low, mid, high);
    }
}

///////////////////////////////////////////////////////////
// Display Function
///////////////////////////////////////////////////////////

void display(vector<int>& arr) {

    for(int x : arr) {
        cout << x << " ";
    }

    cout << endl;
}

///////////////////////////////////////////////////////////
// Main Function
///////////////////////////////////////////////////////////

int main() {

    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> arr(n);

    cout << "Enter elements:\n";

    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    ///////////////////////////////////////////////////////
    // Bubble Sort
    ///////////////////////////////////////////////////////

    vector<int> seqBubble = arr;
    vector<int> parBubble = arr;

    double start1 = omp_get_wtime();

    sequentialBubbleSort(seqBubble, n);

    double end1 = omp_get_wtime();

    double start2 = omp_get_wtime();

    parallelBubbleSort(parBubble, n);

    double end2 = omp_get_wtime();

    cout << "\n===== Bubble Sort =====\n";

    cout << "\nSequential Bubble Sort:\n";
    display(seqBubble);

    cout << "Sequential Time: "
         << end1 - start1 << " seconds\n";

    cout << "\nParallel Bubble Sort:\n";
    display(parBubble);

    cout << "Parallel Time: "
         << end2 - start2 << " seconds\n";

    cout << "Speedup: "
         << (end1 - start1) / (end2 - start2) << endl;

    ///////////////////////////////////////////////////////
    // Merge Sort
    ///////////////////////////////////////////////////////

    vector<int> seqMerge = arr;
    vector<int> parMerge = arr;

    double start3 = omp_get_wtime();

    sequentialMergeSort(seqMerge, 0, n - 1);

    double end3 = omp_get_wtime();

    double start4 = omp_get_wtime();

    parallelMergeSort(parMerge, 0, n - 1);

    double end4 = omp_get_wtime();

    cout << "\n===== Merge Sort =====\n";

    cout << "\nSequential Merge Sort:\n";
    display(seqMerge);

    cout << "Sequential Time: "
         << end3 - start3 << " seconds\n";

    cout << "\nParallel Merge Sort:\n";
    display(parMerge);

    cout << "Parallel Time: "
         << end4 - start4 << " seconds\n";

    cout << "Speedup: "
         << (end3 - start3) / (end4 - start4) << endl;

    return 0;
}
