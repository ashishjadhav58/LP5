#include<iostream>
using namespace std;
#include<omp.h>

int main(){
	int n;
	cout<<" Enter Size : ";
	cin>>n;
	
	int* arr=new int[n];
	for(int i=0;i<n;i++){
		cout<<" Enter "<<i+1<<" : ";
		cin>>arr[i];
	}
	
	int min = arr[0];
	int max = arr[0];
	int sum = 0;
	#pragma omp parallel for reduction(min:min)
	for(int i=1;i<n;i++){
		if(min > arr[i]){
			min = arr[i];
		}
	}
	#pragma omp parallel for reduction(max:max)
	for(int i=1;i<n;i++){
		if(max < arr[i]){
			max = arr[i];
		}
	}
	#pragma omp parallel for reduction(+:sum)
	for(int i=0;i<n;i++){
		sum += arr[i];
	}
	cout<<"Min : "<<min<<endl;
	cout<<"Max : "<<max<<endl;
	cout<<"Sum : "<<sum<<endl;
	double avg = (double)sum / n;
	cout<<"AVG : "<<avg<<endl;
	delete[] arr;
	return 0;
}
