#include<iostream>
#include<cuda_runtime.h>

using namespace std;

__global__ void vectorAdd(int *A,int *B,int *C,int n)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i<n)
    {
        C[i]=A[i]+B[i];
    }
}

int main()
{
    int n=10;

    int size=n*sizeof(int);

    int A[n],B[n],C[n];

    for(int i=0;i<n;i++)
    {
        A[i]=i;
        B[i]=i*2;
    }

    int *d_A,*d_B,*d_C;

    cudaMalloc((void**)&d_A,size);
    cudaMalloc((void**)&d_B,size);
    cudaMalloc((void**)&d_C,size);

    cudaMemcpy(d_A,A,size,cudaMemcpyHostToDevice);
    cudaMemcpy(d_B,B,size,cudaMemcpyHostToDevice);

    vectorAdd<<<1,n>>>(d_A,d_B,d_C,n);

    cudaMemcpy(C,d_C,size,cudaMemcpyDeviceToHost);

    cout<<"Result:\n";

    for(int i=0;i<n;i++)
    {
        cout<<C[i]<<" ";
    }

    cudaFree(d_A);
    cudaFree(d_B);
    cudaFree(d_C);

    return 0;
}
