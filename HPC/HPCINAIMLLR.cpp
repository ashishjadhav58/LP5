#include<iostream>
#include<omp.h>

using namespace std;

int main()
{
    int n=1000;

    float x[n],w[n],y[n];

    float b=2.0;

    for(int i=0;i<n;i++)
    {
        x[i]=i;
        w[i]=0.5;
    }

    #pragma omp parallel for
    for(int i=0;i<n;i++)
    {
        y[i]=w[i]*x[i]+b;
    }

    cout<<"First 10 outputs:\n";

    for(int i=0;i<10;i++)
    {
        cout<<y[i]<<" ";
    }

    return 0;
}

vUsually faculty expects a simple parallel AI/ML task.

Best easy option:

Parallel K-Means Clustering

or

Parallel Linear Regression

Simplest practical-friendly option:

Parallel Vector Operations for ML

Example:

y = wx + b

This is the core operation used in:

Neural Networks
Linear Regression
Deep Learning

Simple OpenMP AI/ML Example:
