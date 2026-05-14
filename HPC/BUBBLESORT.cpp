#include<iostream>
using namespace std;
#include<omp.h>

void bubblesortparallel(int arr[],int n){
	for(int i=0;i<n-1;i++){
		#pragma omp parallel for
		for(int j=0;j<n-1;j+=2){
			if(arr[j] > arr[j+1]){
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
		#pragma omp parallel for
		for(int j=1;j<n-1;j+=2){
			if(arr[j] > arr[j+1]){
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}
void bubblesort(int arr[],int n){
	for(int i=0;i<n-1;i++){
		for(int j=0;j<n-1;j++){
			if(arr[j] > arr[j+1]){
				int temp = arr[j];
				arr[j] = arr[j+1];
				arr[j+1] = temp;
			}
		}
	}
}
int main(){
	int n;
	cout<<"Size of Array : ";
	cin>>n;
	int* arr=new int[n];
	int* arr2=new int[n];
	for(int i=0;i<n;i++){
		cout<<"Enter "<<i+1<<" value : ";
		cin>>arr[i];
		arr2[i] = arr[i];
	}
	double start = omp_get_wtime();
	bubblesortparallel(arr,n);
	double end = omp_get_wtime();
	
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	cout<<endl;
	cout<<"time taken by parallel"<<end-start<<endl;
	cout<<endl;
	double start1 = omp_get_wtime();
	bubblesort(arr2,n);
	double end1 = omp_get_wtime();
	
	for(int i=0;i<n;i++){
		cout<<arr2[i]<" ";
	}
	cout<<"time taken by sequence"<<end1-start1<<endl;

	
}
