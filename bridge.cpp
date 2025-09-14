#include <iostream>
using namespace std;

class Graph {
    int V; 
    vector<vector<int>> adj; 

public:
    Graph(int V) {
        this->V = V;
        adj.resize(V);
    }

    void addEdge(int u, int v) {
        if (u >= V || v >= V) {
            cout << "Invalid edge! Vertex out of range." << endl;
            return;
        }
        adj[u].push_back(v);
        adj[v].push_back(u); 
    }

    // Check Eulerian and return start vertex if traversable
    int checkEulerian() {
        vector<int> degree(V, 0);
        for (int i = 0; i < V; i++) {
            degree[i] = adj[i].size();
        }

        int odd = 0, start = 0;
        for (int i = 0; i < V; i++) {
            if (degree[i] % 2 != 0) {
                odd++;
                start = i;
            }
        }

        cout << "\nResult: ";
        if (odd == 0) {
            cout << "Graph has an Eulerian Circuit (traversable and returns to start)." << endl;
            return 0; // start from any vertex
        } else if (odd == 2) {
            cout << "Graph has an Eulerian Path (traversable, but does not return to start)." << endl;
            return start; // start from an odd-degree vertex
        } else {
            cout << "Graph is NOT Eulerian (not traversable through all edges exactly once)." << endl;
            return -1;
        }
    }

    // Remove edge u-v
    void removeEdge(int u, int v) {
        auto it = find(adj[u].begin(), adj[u].end(), v);
        if (it != adj[u].end()) adj[u].erase(it);

        it = find(adj[v].begin(), adj[v].end(), u);
        if (it != adj[v].end()) adj[v].erase(it);
    }

    // Hierholzer's Algorithm to find Eulerian path/circuit
    void printEulerianPath(int start) {
        if (start == -1) return;

        stack<int> currPath;
        vector<int> circuit;

        currPath.push(start);
        int currV = start;

        while (!currPath.empty()) {
            if (!adj[currV].empty()) {
                currPath.push(currV);
                int nextV = adj[currV].back();
                removeEdge(currV, nextV);
                currV = nextV;
            } else {
                circuit.push_back(currV);
                currV = currPath.top();
                currPath.pop();
            }
        }

        cout << "Eulerian Path/Circuit: ";
        for (int i = circuit.size() - 1; i >= 0; i--) {
            cout << circuit[i];
            if (i != 0) cout << " -> ";
        }
        cout << endl;
    }
};

int main() {
    int V, E;
    cout << "Enter number of vertices: ";
    cin >> V;

    Graph g(V);

    cout << "Enter number of edges: ";
    cin >> E;

    cout << "Enter edges (u v) where vertices range from 0 to " << V - 1 << ":\n";
    for (int i = 0; i < E; i++) {
        int u, v;
        cin >> u >> v;
        g.addEdge(u, v);
    }

    int start = g.checkEulerian();
    g.printEulerianPath(start);

    return 0;
}