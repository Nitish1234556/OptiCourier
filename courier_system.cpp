#include "headers.h"


// ==========================================
// LOAD DELIVERIES
// ==========================================

void CourierSystem::loadDeliveries(
    const string& filename
) {

    ifstream infile(filename);


    if (!infile) {

        cout << "Error: Could not open "
             << filename << "\n";

        return;
    }


    int dest;

    string prio;


    while (infile >> dest >> prio) {

        deliveries.emplace_back(
            dest,
            prio
        );
    }


    // Sort by priority
    sort(
        deliveries.begin(),
        deliveries.end(),

        [](const Delivery& a,
           const Delivery& b) {

            return
                a.getPriorityValue() >
                b.getPriorityValue();
        }
    );
}



// ==========================================
// SHOW PENDING DELIVERIES
// ==========================================

void CourierSystem::showPendingDeliveries() const {

    cout
        << "\n========== PENDING DELIVERIES ==========\n";


    for (const Delivery& delivery : deliveries) {

        if (!delivery.isCompleted()) {

            cout
                << "Destination: "
                << delivery.getDestination()

                << " | Priority: "
                << delivery.getPriority()

                << " | Status: Pending\n";
        }
    }


    cout
        << "========================================\n";
}



// ==========================================
// OPTIMIZE ROUTE
// ==========================================

void CourierSystem::optimizeRoute(
    Graph& graph,
    int src
) {

    vector<int> finalRoute;

    finalRoute.push_back(src);



    // ======================================
    // PROCESS DELIVERIES BY PRIORITY
    // ======================================

    for (Delivery& delivery : deliveries) {

        if (delivery.isCompleted()) {
            continue;
        }


        vector<vector<int>> paths =
            graph.dijkstraAllPaths(
                src,
                delivery.getDestination()
            );


        if (paths.empty()) {

            cout
                << "No path to destination "
                << delivery.getDestination()
                << "\n";

            continue;
        }


        vector<int> bestPath;

        int maxScore = -1;



        // ==================================
        // CHOOSE BEST EQUAL-COST PATH
        // ==================================

        for (const vector<int>& path : paths) {

            unordered_set<int> pathNodes(
                path.begin(),
                path.end()
            );


            int score = 0;


            for (const Delivery& d : deliveries) {

                if (d.isCompleted()) {
                    continue;
                }


                if (
                    pathNodes.count(
                        d.getDestination()
                    )
                ) {

                    score +=
                        d.getPriorityValue()
                        * 10
                        + 1;
                }
            }


            if (score > maxScore) {

                maxScore = score;

                bestPath = path;
            }
        }



        // ==================================
        // MARK DELIVERIES COVERED BY PATH
        // ==================================

        for (Delivery& d : deliveries) {

            if (d.isCompleted()) {
                continue;
            }


            if (
                find(
                    bestPath.begin(),
                    bestPath.end(),
                    d.getDestination()
                )
                != bestPath.end()
            ) {

                d.markCompleted();
            }
        }



        // ==================================
        // ADD PATH TO FINAL ROUTE
        // ==================================

        if (
            !finalRoute.empty() &&
            bestPath.front()
            == finalRoute.back()
        ) {

            finalRoute.insert(
                finalRoute.end(),
                bestPath.begin() + 1,
                bestPath.end()
            );

        } else {

            finalRoute.insert(
                finalRoute.end(),
                bestPath.begin(),
                bestPath.end()
            );
        }



        src = delivery.getDestination();
    }



    // ======================================
    // COLLECT REMAINING LOWEST PRIORITY
    // DELIVERIES
    // ======================================

    vector<int> normalDestinations;


    for (const Delivery& d : deliveries) {

        if (
            d.getPriorityValue() == 0 &&
            !d.isCompleted()
        ) {

            normalDestinations.push_back(
                d.getDestination()
            );
        }
    }



    // ======================================
    // FIND BEST ORDER USING PERMUTATIONS
    // ======================================

    if (!normalDestinations.empty()) {

        vector<int> bestOrder;

        int minTotalWeight = INT_MAX;


        sort(
            normalDestinations.begin(),
            normalDestinations.end()
        );


        do {

            int totalWeight = 0;

            int tempSrc = src;

            bool valid = true;


            for (
                int dest :
                normalDestinations
            ) {

                vector<vector<int>> paths =
                    graph.dijkstraAllPaths(
                        tempSrc,
                        dest
                    );


                if (paths.empty()) {

                    valid = false;

                    break;
                }


                // Same logic as original project:
                // count number of edges
                totalWeight +=
                    paths[0].size() - 1;


                tempSrc = dest;
            }


            if (
                valid &&
                totalWeight < minTotalWeight
            ) {

                minTotalWeight =
                    totalWeight;

                bestOrder =
                    normalDestinations;
            }


        } while (

            next_permutation(
                normalDestinations.begin(),
                normalDestinations.end()
            )
        );



        // ==================================
        // ADD BEST NORMAL PRIORITY ROUTE
        // ==================================

        for (int dest : bestOrder) {

            vector<vector<int>> paths =
                graph.dijkstraAllPaths(
                    src,
                    dest
                );


            if (!paths.empty()) {

                vector<int> path =
                    paths[0];


                if (
                    finalRoute.back()
                    == path.front()
                ) {

                    finalRoute.insert(
                        finalRoute.end(),
                        path.begin() + 1,
                        path.end()
                    );

                } else {

                    finalRoute.insert(
                        finalRoute.end(),
                        path.begin(),
                        path.end()
                    );
                }


                // Mark matching delivery completed
                for (
                    Delivery& d :
                    deliveries
                ) {

                    if (
                        d.getDestination()
                        == dest
                    ) {

                        d.markCompleted();
                    }
                }


                src = dest;
            }
        }
    }



    // ======================================
    // PRINT FINAL ROUTE
    // ======================================

    cout
        << "\nFinal optimized delivery route:\n";


    for (int node : finalRoute) {

        cout
            << node
            << " -> ";
    }


    cout << "END\n";



    // ======================================
    // CALCULATE TOTAL ROUTE WEIGHT
    // ======================================

    int totalWeight = 0;


    for (
        size_t i = 0;
        i + 1 < finalRoute.size();
        ++i
    ) {

        int u = finalRoute[i];

        int v = finalRoute[i + 1];


        int weight =
            graph.getEdgeWeight(u, v);


        if (weight == -1) {

            cout
                << "Warning: No direct edge found from "
                << u
                << " to "
                << v
                << "\n";

        } else {

            totalWeight += weight;
        }
    }


    cout
        << "\nTotal weight of final route: "
        << totalWeight
        << "\n";
}



// ==========================================
// DELIVERY SUMMARY
// ==========================================

void CourierSystem::showDeliverySummary() const {

    int total = deliveries.size();

    int completed = 0;

    int pending = 0;

    int highCompleted = 0;

    int mediumCompleted = 0;

    int lowCompleted = 0;

    int normalCompleted = 0;



    for (const Delivery& d : deliveries) {

        if (d.isCompleted()) {

            completed++;


            if (
                d.getPriorityValue() == 3
            ) {

                highCompleted++;

            } else if (
                d.getPriorityValue() == 2
            ) {

                mediumCompleted++;

            } else if (
                d.getPriorityValue() == 1
            ) {

                lowCompleted++;

            } else {

                normalCompleted++;
            }

        } else {

            pending++;
        }
    }



    cout
        << "\n========== DELIVERY SUMMARY ==========\n";

    cout
        << "Total Deliveries: "
        << total << "\n";

    cout
        << "Completed Deliveries: "
        << completed << "\n";

    cout
        << "Pending Deliveries: "
        << pending << "\n\n";

    cout
        << "High Priority Completed: "
        << highCompleted << "\n";

    cout
        << "Medium Priority Completed: "
        << mediumCompleted << "\n";

    cout
        << "Low Priority Completed: "
        << lowCompleted << "\n";

    cout
        << "Normal Priority Completed: "
        << normalCompleted << "\n";

    cout
        << "======================================\n";
}