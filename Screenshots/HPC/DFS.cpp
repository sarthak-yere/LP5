#include <iostream>
#include <vector>
#include <omp.h>

using namespace std;

// 🔹 Sequential DFS
void dfs_seq(int node, vector<vector<int>>& graph,
             vector<bool>& visited) {

    visited[node] = true;

    cout << node << " ";

    for(int i = 0; i < graph[node].size(); i++) {

        int next = graph[node][i];

        if(!visited[next]) {
            dfs_seq(next, graph, visited);
        }
    }
}

// 🔹 Parallel DFS
void dfs_parallel(int node, vector<vector<int>>& graph,
                  vector<bool>& visited) {

    visited[node] = true;

    cout << node << " ";

    #pragma omp parallel for
    for(int i = 0; i < graph[node].size(); i++) {

        int next = graph[node][i];

        if(!visited[next]) {

            #pragma omp critical
            {
                if(!visited[next]) {
                    dfs_parallel(next, graph, visited);
                }
            }
        }
    }
}

int main() {

    int n, e;

    cout << "Enter number of vertices: ";
    cin >> n;

    cout << "Enter number of edges: ";
    cin >> e;

    vector<vector<int>> graph(n);

    cout << "Enter edges:\n";

    for(int i = 0; i < e; i++) {

        int u, v;

        cin >> u >> v;

        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int start;

    cout << "Enter starting vertex: ";
    cin >> start;

    vector<bool> visited1(n, false);
    vector<bool> visited2(n, false);

    double start_time, end_time;

    // 🔹 Sequential DFS
    cout << "\nSequential DFS: ";

    start_time = omp_get_wtime();

    dfs_seq(start, graph, visited1);

    end_time = omp_get_wtime();

    cout << "\nTime: " << end_time - start_time << endl;

    // 🔹 Parallel DFS
    cout << "\nParallel DFS: ";

    start_time = omp_get_wtime();

    dfs_parallel(start, graph, visited2);

    end_time = omp_get_wtime();

    cout << "\nTime: " << end_time - start_time << endl;

    return 0;
}