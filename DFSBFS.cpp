#include <iostream>
#include <queue>
#include <stack>
#include <vector>
using namespace std;

class Graph{
    int vertices;
    vector<vector<int>> adj;
    public:
    Graph(int n){
        vertices = n;
        adj.resize(vertices);
    }

    void addEdge(int u, int v){
        adj[u].push_back(v);
        adj[v].push_back(u);
    }

    void DFShelper(int node, vector<bool> &visited){
        visited[node] = true;
        cout << node << " ";
        for (int neighbours: adj[node]){
            if (!visited[neighbours]){
                DFShelper(neighbours, visited);
            }
        }
    }

    void DFSR(int start){
        vector<bool> visited(vertices, false);
        visited[start] = true;
        cout << "DFS Recursive:- ";
        DFShelper(start, visited);
        cout << endl;
    }

    void DFSI(int start){
        vector<bool> visited(vertices, false);
        stack<int> s;
        visited[start] = true;
        cout << "DFS Iterative:- ";
        s.push(start);
        while (!s.empty()){
            int top = s.top();
            s.pop();
            cout << top << " ";
            for (int n: adj[top]){
                if (!visited[n]){
                    visited[n] = true;
                    s.push(n);
                }
            }
        }
        cout << endl;
    }

    void BFShelper(queue<int> &q, vector<bool> &visited){
        if (q.empty()) return;
        int front = q.front();
        q.pop();
        cout << front << " ";
        for (int n: adj[front]){
            if (!visited[n]){
                visited[n] = true;
                q.push(n);
            }
        }
        BFShelper(q, visited);
    }

    void BFSR(int start){
        vector<bool> visited(vertices, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS Recursive:- ";
        BFShelper(q, visited);
        cout << endl;
    }

    void BFSI(int start){
        vector<bool> visited(vertices, false);
        queue<int> q;
        visited[start] = true;
        q.push(start);
        cout << "BFS Iterative:- ";
        while (!q.empty()){
            int front = q.front();
            q.pop();
            cout << front << " ";
            for (int n : adj[front]){
                if (!visited[n]){
                    visited[n] = true;
                    q.push(n);
                }
            }
        }
        cout << endl;
    }
};

int main(){
    int vertices, edges;
    cout << "Enter number of vertices: ";
    cin >> vertices;

    Graph g(vertices);

    cout << "Enter number of edges: ";
    cin >> edges;

    cout << "Enter edges (u v):" << endl;
    for (int i = 0; i < edges; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    int start;
    cout << "Enter starting vertex: ";
    cin >> start;

    g.DFSR(start);
    g.DFSI(start);
    g.BFSI(start);
    g.BFSR(start);

    return 0;
}