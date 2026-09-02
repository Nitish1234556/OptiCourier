#include "headers.h"


void Graph::loadGraph(const string& filename) {

    ifstream infile(filename);

    if (!infile) {
        cout << "Error: Could not open "
             << filename << "\n";
        return;
    }


    int nodes;
    int edges;

    infile >> nodes >> edges;


    for (int i = 0; i < edges; i++) {

        int u, v, w;

        infile >> u >> v >> w;

        adjList[u].push_back({v, w});


        // Ensure destination node exists
        if (!adjList.count(v)) {
            adjList[v] = {};
        }
    }
}


void Graph::printGraph() const {

    cout << "\n--- Graph (Adjacency List) ---\n";

    for (const auto& entry : adjList) {

        int node = entry.first;

        cout << "Node " << node << ": ";

        for (const auto& edge : entry.second) {

            cout << "("
                 << edge.first
                 << ", wt="
                 << edge.second
                 << ") ";
        }

        cout << "\n";
    }
}


int Graph::getEdgeWeight(
    int u,
    int v
) const {

    auto it = adjList.find(u);


    if (it == adjList.end()) {
        return -1;
    }


    for (const auto& edge : it->second) {

        if (edge.first == v) {
            return edge.second;
        }
    }


    return -1;
}