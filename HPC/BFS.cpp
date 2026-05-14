#include<iostream>
#include<omp.h>
using namespace std;
#include<vector>
#include<queue>

void bfs(vector<int> graph[],int start, int size){
	bool visited[size] = {false};
	queue<int> q;
	q.push(start);
	visited[start]=true;
	while(!q.empty()){
		int top = q.front();
		q.pop();
		cout<<top<<" ";
		#pragma omp parallel for
		for(int i=0;i<graph[top].size();i++){
			int neigh = graph[top][i];
			#pragma omp critical
			{			
			if(!visited[neigh]){
				visited[neigh] = true;
				q.push(neigh);
			}
		}
		}
	}
}
int main(){
	int n,e;
	cout<<"enter vertics : ";
	cin>>n;
	vector<int> graph[n];
	cout<<"enter edge : ";
	cin>>e;
	for(int i=0;i<e;i++){
		int v,u;
		cin>>u>>v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}
	int start;
	cout<<"enter start : ";
	cin>>start;
    cout<<"BFS: ";
	bfs(graph,start,n);
}
