#include<iostream>
#include<omp.h>
#include<vector>
#include<queue>
using namespace std;
void seq_bfs(vector<vector<int>>&graph,int start,int n){
    vector<bool> visited(n,false);
    queue<int>q;
    visited[start]=true;
    q.push(start);
    cout<<"Sequential";
    while(!q.empty()){
        int node=q.front();
        q.pop();
        cout<<node<<' ';
        for (int i =0;i<graph[node].size();i++){
            int next=graph[node][i];
            if(!visited[next]){
                visited[next]=true;
                q.push(next);
            }
        }

    }

}
void bfs_parallel(vector<vector<int>>&graph,int start,int n){
    vector<bool> visited(n,false);
    queue<int>q;
    visited[start]=true;
    q.push(start);
    cout<<"Parallel BFS";
    while(!q.empty()){
        int node=q.front();
        q.pop();
        cout<<node<<' ';
        #pragma omp parallel for
        for(int i=0;i<graph[node].size();i++){
            int next=graph[node][i];
            if(!visited[next]){
                visited[next]=true;
                #pragma omp critical
                q.push(next);
            }
        }
    }

}
int main(){
    int n,e;
    cout<<"Enter the no. of vertices:";
    cin>>n;
    cout<<"enter the no of edges:";
    cin>>e;
    vector<vector<int>> graph(n);
    cout<<"Enter edges:";
    for(int i=0;i<e;i++){
        int u,v;
        cin>> u>>v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    int start;
    cout<<"Enter starting vertex:";
    cin>>start;
    double start_time,end;
    cout<<"Sequential BFS:";
    start_time=omp_get_wtime();
    seq_bfs(graph,start,n);
    end=omp_get_wtime();
    cout<<"\nTime"<<end-start_time<<endl;

    cout<<"Parallel BFS:";
    start_time=omp_get_wtime();
    bfs_parallel(graph,start,n);
    end=omp_get_wtime();
    cout<<"\nTime"<<end-start_time<<endl;

}