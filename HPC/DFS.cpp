#include<iostream>
#include<stack>
#include<vector>
#include<omp.h>
using namespace std;

void dfs(vector<int> graph[],int start,int n){
	bool visited[n] = {false};
	stack<int> st;
	st.push(start);
	while(!st.empty()){
		int top = st.top();
		st.pop();
		if(!visited[top]){
			visited[top] = true;
			cout<<top<<" ";
//			#pragma omp parallel for
			for(int i=graph[top].size()-1;i>=0;i--){
				int neigh = graph[top][i];
//				#pragma omp critical
//				{
					if(!visited[neigh]){
					st.push(neigh);
					}
//				}
			}
		}
	}
}
int main(){
	int n,e;
	cout<<"Enter no of vector : ";
	cin>>n;
	cout<<"Enter no of Edge : ";
	cin>>e;
	vector<int> graph[n];
	cout<<"enter element is (u,v) : ";
	for(int i=0;i<e;i++){
		int u,v;
		cin>>u>>v;
		graph[u].push_back(v);
		graph[v].push_back(u);
	}
	int start;
	cout<<"Enter start vertices : ";
	cin>>start;
	dfs(graph,start,n);
}
