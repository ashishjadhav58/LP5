#include<iostream>
using namespace std;
#include<omp.h>

void combine(int arr[],int start,int mid,int end){
	int n1 = mid - start + 1;
	int n2 = end - mid;
	int* left = new int[n1];
	int* right = new int[n2];
	for(int i=0;i<n1;i++){
		left[i] = arr[start+i];
	}
	for(int i=0;i<n2;i++){
		right[i] = arr[mid+1+i];
	}
	int i=0;
	int j=0;
	while(i<n1 && j<n2){
		if(left[i]<=right[j]){
			arr[start] = left[i];
			i++;
			start++;
		}
		else{
			arr[start] = right[j];
			j++;
			start++;
		}
	}
	while(i<n1){
			arr[start] = left[i];
			i++;
			start++;
	}
	while(j<n2){
			arr[start] = right[j];
			j++;
			start++;
	}
	delete[] left;
	delete[] right;
}
void parallelmerge(int arr[],int start,int end){
	if(start>=end){
		return;
	}
	int mid = (start+end) / 2;
	
		#pragma omp task
		parallelmerge(arr,start,mid);
		
		#pragma omp task
		parallelmerge(arr,mid+1,end);
		
	#pragma omp taskwait
	combine(arr,start,mid,end);
}

void sequentialmerge(int arr[],int start,int end){
	if(start>=end){
		return;
	}
	int mid = (start+end) / 2;
	sequentialmerge(arr,start,mid);
	sequentialmerge(arr,mid+1,end);
	combine(arr,start,mid,end);
}
int main(){
	int n;
	cout<<" Enter Size : ";
	cin>>n;
	int* arr = new int[n];
	int* arr2 = new int[n];
	for(int i=0;i<n;i++){
		cout<<"Enter view " << i+1 << " : ";
		cin >> arr[i];
		arr2[i] = arr[i];
	}
	double start = omp_get_wtime();
	#pragma omp parallel
	{
		#pragma omp single
		{		
		parallelmerge(arr,0,n-1);
		}
	}
	double end =  omp_get_wtime();
	cout<<"Time Taken : "<<end-start<<" sec"<<endl;
	for(int i=0;i<n;i++){
		cout<<arr[i]<<" ";
	}
	
	cout<<"-------------------------------------------"<<endl;
	double start1 = omp_get_wtime();
	sequentialmerge(arr2,0,n-1);
	double end1 =  omp_get_wtime();
	cout<<"Time Taken : "<<end1-start1<<" sec"<<endl;
	for(int i=0;i<n;i++){
		cout<<arr2[i]<<" ";
	}
	delete[] arr;
	delete[] arr2;
    return 0;
}
