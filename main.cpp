#include "headers.h"


int main() {

    // Create graph object
    Graph graph;

    graph.loadGraph("map.txt");


    // Create courier system
    CourierSystem courierSystem;

    courierSystem.loadDeliveries(
        "delivery.txt"
    );


    // Show deliveries before optimization
    courierSystem.showPendingDeliveries();


    int src;

    cout
        << "\nEnter source node: ";

    cin >> src;


    // Generate optimized route
    courierSystem.optimizeRoute(
        graph,
        src
    );


    // Show final delivery statistics
    courierSystem.showDeliverySummary();


    return 0;
}