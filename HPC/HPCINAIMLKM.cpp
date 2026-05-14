#include<iostream>
#include<omp.h>
#include<cmath>

using namespace std;

int main()
{
    int points[] = {1,2,3,10,11,12};

    int n = 6;

    int k = 2;

    int centroid[2] = {1,10};

    int cluster[n];

    for(int iter=0; iter<5; iter++)
    {
        // Assign points to nearest centroid
        #pragma omp parallel for
        for(int i=0;i<n;i++)
        {
            int d1 = abs(points[i]-centroid[0]);
            int d2 = abs(points[i]-centroid[1]);

            if(d1<d2)
                cluster[i]=0;
            else
                cluster[i]=1;
        }

        int sum0=0,sum1=0;
        int count0=0,count1=0;

        // Calculate new centroids
        for(int i=0;i<n;i++)
        {
            if(cluster[i]==0)
            {
                sum0 += points[i];
                count0++;
            }
            else
            {
                sum1 += points[i];
                count1++;
            }
        }

        centroid[0]=sum0/count0;
        centroid[1]=sum1/count1;
    }

    cout<<"Final Clusters:\n";

    for(int i=0;i<n;i++)
    {
        cout<<"Point "<<points[i]
            <<" -> Cluster "
            <<cluster[i]<<endl;
    }

    cout<<"\nFinal Centroids:\n";

    for(int i=0;i<k;i++)
    {
        cout<<centroid[i]<<" ";
    }

    return 0;
}





K-Means is one of the most common HPC + AI/ML practicals because it naturally supports parallelism.

K-Means Clustering using OpenMP
Idea

We group data points into clusters.

Example:

Points:
1 2 3 10 11 12

K = 2

Clusters become:

Cluster1 -> 1 2 3
Cluster2 -> 10 11 12
Algorithm
Step 1

Choose initial centroids.

Example:

c1 = 1
c2 = 10
Step 2

Find nearest centroid for every point.

Distance:

|point - centroid|
Step 3

Update centroid using average.

Example:

(1+2+3)/3 = 2

Repeat until stable.

Dry Run

Points:

1 2 3 10 11 12

Initial centroids:

c1=1
c2=10
Iteration 1

Point 2

|2-1| = 1
|2-10| = 8

Cluster 0.

Point 11

|11-1| = 10
|11-10| = 1

Cluster 1.

Clusters:

Cluster0 -> 1 2 3
Cluster1 -> 10 11 12
Update centroids

Cluster0:

(1+2+3)/3 = 2

Cluster1:

(10+11+12)/3 = 11

New centroids:

2 11
Parallelism

This part runs in parallel:

#pragma omp parallel for
for(int i=0;i<n;i++)

Each thread independently computes nearest centroid for one point.

Example:

Thread1 -> point 1
Thread2 -> point 2
Thread3 -> point 3

Perfect for HPC because computations are independent.

Viva Explanation

If faculty asks:

Why is K-Means suitable for HPC?

Answer:

Because distance calculation for each point is independent. Multiple threads can simultaneously assign points to nearest centroids, making K-Means highly parallelizable using OpenMP or CUDA.

AI/ML Connection

K-Means is an:

Unsupervised Learning algorithm
Used in:
customer segmentation
image compression
recommendation systems
anomaly detection
