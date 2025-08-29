#ifndef FUNCTIONS_H
#define FUNCTIONS_H

/**
 * @file functions.h
 * @brief file related to the functions used to solve the routing problem
 * @version 0.1
 * @date 2025-03-27
 *
 * @copyright Copyright (c) 2025
 *
 */

#include "./Model/graph.h"
#include "./Model/vertex.h"
#include "./Model/edge.h"
#include "./Model/MutablePriorityQueue.h"
#include <vector>
#include "Model/structs.h"


template <class T>
class functions {
public:

    /**
    * @brief Uses edge relaxation to update the shortest path to a vertex.
    *
    * This function is used in Dijkstra to checks if the current known distance to the destination vertex can be improved by taking the current edge from the origin vertex.
    * If so, it updates the distance and the path to the destination.
    *
    * @param edge The edge that is relaxed.
    * @param mode The mode of transportation.
    * @return True if the relaxation ocurred, and the vertex distance was updated, false otherwise.
    *
    * Complexity O(1) because this envolves basic arithmetic and condition checking.
    */

    bool relax(Edge<T> *edge, string mode);

    /**
    * @brief Solves the routing problem by determining the best path between the source and destination.
    *
    * This function checks the mode of transportation and calculates the optimal route based on the input data.
    * If the mode is "c" (eco-friendly mode), it calls the `eco_friendly` function to determine the best eco-friendly route.
    * If the mode is not restricted, it runs Dijkstra's algorithm to find the shortest path for driving, stores the best route,
    * then computes an alternative route, and stores the results. If restrictions are applied, it calls the `ignoreRestrict` function
    * to calculate a path while ignoring specific restricted nodes and edges.
    *
    * @param g pointer to the object in the graph.
    * @param info the gps information containing the routing preferences.
    *
    * Complexity O((V + E) log V) because it calls eco_friendly(), alternative(), ignoreRestrict() or in the worst case dijkstra().
    */

    void solve(Graph<T> * g, gpsInfo<T> info);

   /**
    * @brief Dijkstra's shortest path algorithm.
    *
    * @param g Pointer to the object in the graph.
    * @param origin The starting point.
    * @param destination The ending point.
    * @param mode The mode of transportation.
    *
    * Complexity O((V+E)logV)
    */

    void dijkstra(Graph<T> * g, const T &origin, const T &destination, string mode);

    /**
     * @brief Finds an alternative route by temporarily ignoring edges.
     *
     * Firstly this function goes through the edges in the best route and marks them as "ignored".
     * Then it reruns the Dijkstra's algorithm to find a new shortest path while avoidinging the previously traversed edges.
     *
     * @param g Pointer to the object in the graph.
     * @param origin The starting point.
     * @param destination The ending point.
     * @param mode The mode of transportation.
     * @param best Vector that contains the best-known path.
     *
     * Complexity O(n log n) since it needs to modify the edges and then rerun Dijkstra.
     */

    void alternative(Graph<T>* g, const T &origin, const T &destination, string mode, vector<T> best);

    /**
     * @brief Computes the shortest possible route ignoring restricted nodes and/or segments.
     *
     * This function handles restricted routes by first marking specific vertices and edges as "ignored" based on user input.
     * Then it checks if there is no point that the user wants to include and runs Dijkstra’s algorithm.
     * If there is a point that the user specified that they want to include, it runs two Dijkstra’s algorithm: the first one
     * from the origin to the point we want to include, and the second one from the "include" point to the destination.
     * Finally it merges them to create the shortest possible path acording to the restrictions
     *
     * @param g Pointer to the object in the graph.
     * @param info The GPS info containing restricted nodes and edges.
     *
     * Complexity O((V + E) log V), it marks teh ignored elements and executes the Dijkstra.
     */

    void ignoreRestrict(Graph<T> *g, gpsInfo<T> info);

    /**
     * @brief Retrives the path vector from Dijkstra's results.
     *
     * @param g Pointer to the object in the graph.
     * @param dest The ending point.
     * @param time Reference that stores the total travel time.
     * @param mode The mode of transportation.
     *
     * @return vector<T> The vector that contains the shortest path possible.
     *
     * Complexity O(V) because it only needs go through all the vertices to trace back the shortest path.
     */

    vector<T> getResVector(Graph<T> *g, T dest, int &time, string mode);

    /**
     * @brief Computes the best eco-friendly-route, that is, that envolves driving and walking and thats in consideration the
     * maximum  time the user intends to walk.
     *
     * First it checks if either the origin or destination are a parking node or if they are adjacent nodes, which isn't allowed.
     * Then it checks to see if there any parking nodes and, for each of them, it calculates the driving route to the parking node,
     * followed by the walking route to the destination, ensuring that the total walking time doesn't exceed the maximum walking time limit.
     * Finally it compares the driving and walking times of different routes, selecting the one with the shortest total time.
     * If there isn't any route that meet the time limit it goes to the best alternative routes that have been previously saved.
     *
     * @param g Pointer to the object in the graph.
     * @param origin The starting point.
     * @param destination The ending point.
     * @param maxWalkingTime The maximum time that the user wants to walk.
     *
     * Complexity O(P * (V + E) log V) since it runs the Dijkstra algorithm for each parking node (P).
     */

    void eco_friendly(Graph<T> *g, const T &origin, const T &destination, int maxWalkingTime);

    /**
     * @brief Compares two two potential eco-friendly routes (a and temp) based on total travel time and walking time.
     *
     * The function checks if the total travel time of the temp route is smaller, and consequently better than the a route.
     * If they are the same, it checks to see which route has a longer walking time.
     * If a has no walking time, it is automatically replaced by temp. If temp is found to be better,
     * it swaps the values of a and temp.
     *
     * @param a The first route option.
     * @param temp The second route option.
     * @param maxWalkTime The maximum time the user wants to walk, walktime should be the closest to it.
     * @return True if the temp option is better than the a option in terms of walking and total times, false otherwise.
     *
     * Complexity O(1) because it is simple comparisons.
     */

    bool compareEco(routeInfo<T> &a, routeInfo<T> &temp, int maxWalkTime);

    /**
     * @brief Checks if a given path starts at the specified origin.
     *
     * The function checks if the first element of the path matches the origin.
     *
     * @param path The path that is going to be checked.
     * @param origin The starting point.
     *
     * @return True if the path starts at the origin, false otherwise.
     *
     * Complexity O(1) since it only checks the first element of the path vector.
     */

    bool checkPath(vector<T> path, T origin);

    //Stores the final computed results.
    finaldata<T> finalResult;
};

template <class T>
void functions<T>::solve(Graph<T> * g, gpsInfo<T> info) {
    // Ignores edges and vertexes that are restricted.
    for (auto v : info.ignoredVertex) {
        auto vertex = g->findVertex(v);
        vertex->setIgnored(true);
    }

    for (auto e : info.ignoredEdge) {
        auto v1 = g->findVertex(e.first);
        auto v2 = g->findVertex(e.second);
        for (auto edge : v1->getAdj()) {
            if (edge->getDest() == v2) {
                edge->setIgnored(true);
            }
        }
    }


    // If the mode is 'c', calculates the eco-friendly route.
    if (info.mode == "c") {
        eco_friendly(g, info.source, info.destination, info.maxWalkingTime);
        return;
    }
    // If there are no restrictions, uses Dijkstra's algorithm.
    if (!info.restricted) {
        dijkstra(g, info.source, info.destination, info.mode);


        // the best driving route and its total time.
        int time = 0;
        vector<T> path = getResVector(g, info.destination, time, info.mode);


        // Check if the path is valid (starts from the source), otherwise reset it.
        if (!checkPath(path, info.source)) {
            path = {};
        }
        finalResult.bestDrivingRoute.driving = path;
        finalResult.bestDrivingRoute.drivingTime = time;

        // alternative route ignoring edges from the best route.
        alternative(g, info.source, info.destination, info.mode, path);


        // the best alternative route and its totyal time.
        int time1 = 0;
        vector<T> alter = getResVector(g, info.destination, time1, info.mode);

        // Check if the path is valid (starts from the source), otherwise reset it.
        if (!checkPath(alter, info.source)) {
            alter = {};
        }
        finalResult.alternativeDrivingRoute.driving = alter;
        finalResult.alternativeDrivingRoute.drivingTime = time1;

    } else {
        // if there are restricted call IgnoreRestrict().
        ignoreRestrict(g, info);
    }
}

template <class T>
bool functions<T>::relax(Edge<T> *edge, string mode) {
    auto orig = edge->getOrig();
    auto dest = edge->getDest();
    int weight;
    if (mode == "a") {weight = edge->getDriving();}
    else {weight = edge->getWalking();}

    // If a shorter path is found, update the destination's distance and set the edge as part of the path.
    if (orig->getDist() + weight < dest->getDist()) {
        dest->setDist(orig->getDist() + weight);
        dest->setPath(edge);
        return true;
    }
    return false;
}

template <class T>
void functions<T>::dijkstra(Graph<T> * g, const T &origin, const T &destination, string mode) {
    MutablePriorityQueue<Vertex<T>> q;

    // Initialize all vertices with infinite distance and no path.
    for(auto v : g->getVertexSet()) {
        v->setDist(INF);
        v->setPath(nullptr);
    }

    // change the starting vertex to 0.
    auto s = g->findVertex(origin);
    s->setDist(0);


    q.insert(s); // Insert the origin vertex into the priority queue.

    // Execute Dijkstra's algorithm until we reach destination.
    while( ! q.empty() ) {
        auto v = q.extractMin();

        // Stop if we reached destination.
        if (v->getInfo() == destination) break;

        for(auto e : v->getAdj()) {
            if ((e->getDriving() == 0 && mode == "a") || e->isIgnored() || e->getDest()->isIgnored()) continue;
            auto oldDist = e->getDest()->getDist();

            // Relax the edge and update the destination's distance and path.
            if (relax(e, mode)) {
                if (oldDist == INF) {
                    q.insert(e->getDest());
                }
                else {
                    q.decreaseKey(e->getDest());
                }
            }
        }
    }
}


template <class T>
void functions<T>::alternative(Graph<T>* g, const T &orig, const T &dest, string mode, vector<T> best) {

    // Mark each edge in the best route as ignored
    for (int i = 0; i < best.size() - 1; i++) {
        auto v1 = g->findVertex(best[i]);
        auto v2 = g->findVertex(best[i + 1]);
        for (auto e : v1->getAdj()) {
            if (e->getDest() == v2) {
                e->setIgnored(true);
            }
        }
    }
    // Run Dijkstra again to find the alternative route.
    dijkstra(g, orig, dest, mode);

}

template <class T>
void functions<T>::ignoreRestrict(Graph<T> *g, gpsInfo<T> info) {
    vector<T> first;
    int time = 0;
    if (info.include == 0) {
        // Run Dijkstra from the source to the destination.
        dijkstra(g, info.source, info.destination, info.mode);
        first = getResVector(g, info.destination, time, info.mode);
        if (!checkPath(first, info.source)) {
            first = {};
        }
    }
    else {
        // If there's an include node, split the route into two parts
        dijkstra(g, info.source, info.include, info.mode);
        first = getResVector(g, info.include, time, info.mode);
        dijkstra(g, info.include, info.destination, info.mode);
        vector<T> second = getResVector(g, info.destination, time, info.mode);
        first.pop_back(); // Remove the duplicate 'include' node from the first part.

        if (!checkPath(first, info.source) || !checkPath(second, info.include)) {
            first = {};
            second = {};
        }

        // Concatenate the first and second paths.
        first.insert(first.end(), second.begin(), second.end());
    }

    finalResult.restrictedDrivingRoute.driving = first;
    finalResult.restrictedDrivingRoute.drivingTime = time;
}

template <class T>
vector<T> functions<T>::getResVector(Graph<T> *g, T dest, int &time, string mode) {
    Vertex<T> *temp1 = g->findVertex(dest);

    vector<T> alter;

    // Traverse the path from destination to origin by following the predecessors.
    while (temp1 != nullptr) {
        alter.push_back(temp1->getInfo());
        // Add the corresponding time to the total time.
        if (mode == "a") time += temp1->getPath() ? temp1->getPath()->getDriving() : 0;
        else time += temp1->getPath() ? temp1->getPath()->getWalking() : 0;
        temp1 = temp1->getPath() ? temp1->getPath()->getOrig() : nullptr;
    }

    // Reverse the path to get it from origin to destination.
    reverse(alter.begin(), alter.end());
    return alter;
}

template <class T>
void functions<T>::eco_friendly(Graph<T> *g, const T &origin, const T &destination, int maxWalkingTime) {
    routeInfo<T> result, alt1, alt2, temp;
    alt2.totalTime = alt1.totalTime = result.totalTime = numeric_limits<int>::max();
    alt2.walkingTime = alt1.walkingTime = result.walkingTime = 0;
    vector<T> parking;

    // Check if origin or destination are parking nodes.
    if (g->findVertex(origin)->getParking() || g->findVertex(destination)->getParking()) {
        cerr << "Error: Origin and destination cannot be parking nodes." << endl;
        return;
    }

    // Check if origin and destination are adjacent nodes.
    for (auto i : g->findVertex(origin)->getAdj()) {
        if (i->getDest() == g->findVertex(destination)) {
            cerr << "Error: Origin and destination cannot be adjacent nodes." << endl;
            return;
        }
    }

    // Find all the parking nodes in the graph and add them to the vector.
    for (auto v : g->getVertexSet()) {
        if (v->getParking()) {
            parking.push_back(v->getInfo());
        }
    }
    if (parking.empty()) {
        cerr << "Error: No parking nodes available in the graph." << endl;
        return;
    }

    // Calculate for each parking node the driving and walking time.
    for (auto p : parking) {
        temp.parkingId = p;
        temp.drivingTime = 0, temp.walkingTime = 0;

        // Calculate the driving route from origin to parking.
        dijkstra(g, origin, p, "a");
        temp.driving = getResVector(g, p,temp.drivingTime, "a");

        if (temp.driving.empty()) continue;

        // Calculate the walking route from parking to destination.
        dijkstra(g, p, destination, "b");
        temp.walking = getResVector(g, destination,temp.walkingTime, "b");

        temp.totalTime = temp.drivingTime + temp.walkingTime;

        // If walking time exceeds the maximum limit then look for alternatives.
        if (temp.walkingTime > maxWalkingTime) {
            if (!temp.walking.empty()) {
                if (compareEco(alt1, temp, maxWalkingTime)) {
                    temp = alt2;
                } else {
                    compareEco(alt2, temp, maxWalkingTime);
                }
            }
            continue;
        }

        compareEco(result, temp, maxWalkingTime);
    }

    finalResult.ecoRoute = result;
    finalResult.altEco1 = alt1;
    finalResult.altEco2 = alt2;
}

template<class T>
bool functions<T>::compareEco(routeInfo<T> &a, routeInfo<T> &temp, int maxWalkTime) {
    if (temp.totalTime < a.totalTime ||
        (temp.totalTime == a.totalTime &&
            ((temp.walkingTime > a.walkingTime && temp.walkingTime < maxWalkTime) ||
                (temp.walkingTime < a.walkingTime && temp.walkingTime > maxWalkTime))) ||
                    a.walkingTime == 0) {
        routeInfo<T> b;
        b = a;
        a = temp;
        temp = b;
        return true;
    }
    return false;
}

template<class T>
bool functions<T>::checkPath(vector<T> path, T origin) {
    if (*path.begin() != origin) {
        return false;
    }
    return true;
}


#endif //FUNCTIONS_H
