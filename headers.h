#ifndef HEADERS_H
#define HEADERS_H

#include <bits/stdc++.h>
using namespace std;


// ==========================================
// DELIVERY CLASS
// ==========================================

class Delivery {
private:
    int destination;
    string priority;
    int priorityValue;
    bool completed;

public:
    Delivery(int dest, const string& prio);

    int getDestination() const;
    string getPriority() const;
    int getPriorityValue() const;
    bool isCompleted() const;

    void markCompleted();

    static int calculatePriorityValue(const string& priority);
};


// ==========================================
// GRAPH CLASS
// ==========================================

class Graph {
private:
    unordered_map<int, vector<pair<int, int>>> adjList;

    void reconstructPaths(
        int src,
        int node,
        unordered_map<int, vector<int>>& parents,
        vector<int>& path,
        vector<vector<int>>& allPaths
    );

public:
    void loadGraph(const string& filename);

    void printGraph() const;

    vector<vector<int>> dijkstraAllPaths(
        int src,
        int dest
    );

    int getEdgeWeight(int u, int v) const;
};


// ==========================================
// COURIER SYSTEM CLASS
// ==========================================

class CourierSystem {
private:
    vector<Delivery> deliveries;

public:
    void loadDeliveries(const string& filename);

    void showPendingDeliveries() const;

    void optimizeRoute(Graph& graph, int src);

    void showDeliverySummary() const;
};


#endif