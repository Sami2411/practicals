#include<iostream>
#include<vector>
#include<omp.h>
using namespace std;

int main(){
    int n;
    cout<<"Enter Number of Elements: ";
    cin>>n;
    vector<int>arr(n);
    cout<<"\nEnter array Elememts: ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }

    int sum=0;

    int max_val=arr[0];
    int min_val=arr[0];

    #pragma omp parallel for reduction(+:sum) reduction(min:min_val) reduction(max:max_val)
    for(int i=0;i<n;i++){
        sum+=arr[i];
        if(arr[i]<min_val){
            min_val=arr[i];
        }
        if(arr[i]>max_val){
            max_val=arr[i];
        }
    }
    double average=(double)sum/n;
    cout<<"\nArray elements: ";
    for(int i=0;i<n;i++){
        cout<<arr[i]<<" ";

    }
    cout<<"\n\n----parallel Reduction results----";
    cout<<"\nSum of elements:"<<sum;
    cout<<"\nMinimum element: "<<max_val;
    cout<<"\nMaximum element: "<<min_val;
    cout<<"\n Average of elements: "<<average;

    return 0;

}
