#include "headers.h"


void Graph::reconstructPaths(
    int src,
    int node,
    unordered_map<int, vector<int>>& parents,
    vector<int>& path,
    vector<vector<int>>& allPaths
) {

    path.push_back(node);


    if (node == src) {

        vector<int> onePath = path;

        reverse(
            onePath.begin(),
            onePath.end()
        );

        allPaths.push_back(onePath);

    } else {

        for (int parent : parents[node]) {

            reconstructPaths(
                src,
                parent,
                parents,
                path,
                allPaths
            );
        }
    }


    path.pop_back();
}



vector<vector<int>> Graph::dijkstraAllPaths(
    int src,
    int dest
) {

    unordered_map<int, int> dist;

    unordered_map<int, vector<int>> parents;


    priority_queue<
        pair<int, int>,
        vector<pair<int, int>>,
        greater<>
    > pq;


    // Collect all nodes
    unordered_set<int> allNodes;


    for (const auto& entry : adjList) {

        int u = entry.first;

        allNodes.insert(u);


        for (const auto& edge : entry.second) {

            int v = edge.first;

            allNodes.insert(v);
        }
    }


    // Initialize distances
    for (int node : allNodes) {

        dist[node] = INT_MAX;
    }


    // Source does not exist
    if (!dist.count(src)) {
        return {};
    }


    dist[src] = 0;

    pq.push({0, src});


    while (!pq.empty()) {

        auto top = pq.top();

        int currentDistance = top.first;

        int u = top.second;

        pq.pop();


        // Ignore outdated entries
        if (currentDistance > dist[u]) {
            continue;
        }


        for (const auto& edge : adjList[u]) {

            int v = edge.first;

            int w = edge.second;


            // Found shorter path
            if (dist[v] > dist[u] + w) {

                dist[v] = dist[u] + w;

                parents[v].clear();

                parents[v].push_back(u);

                pq.push({dist[v], v});
            }


            // Found another shortest path
            else if (
                dist[v] == dist[u] + w
            ) {

                parents[v].push_back(u);
            }
        }
    }


    if (
        !dist.count(dest) ||
        dist[dest] == INT_MAX
    ) {

        return {};
    }


    vector<vector<int>> allPaths;

    vector<int> path;


    reconstructPaths(
        src,
        dest,
        parents,
        path,
        allPaths
    );


    return allPaths;
}