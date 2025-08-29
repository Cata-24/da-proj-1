#pragma once

/**
 * @file interface.h
 * @brief file related to the interface of the program. Manages the manual IO stream
 * @version 0.1
 * @date 2025-03-27
 *
 * @copyright Copyright (c) 2025
 *
 */

#include <iostream>
#include <vector>
#include <utility>
#include "../Model/structs.h"
#include "../Model/vertex.h"

string getMode();
template <class T>
T getStart();
template <class T>
T getDestination();
bool isRestricted();
int getWalkingTime();
template <class T>
vector<T> getIgnoredVertex();
template <class T>
vector<pair<T,T>> getIgnoredEdge();
template <class T>
T includeVertex();
template <class T>
bool printResultRoute(vector<T> path, int time);

using namespace std;
/**
 * @brief Simple message send in the beginning of the program
 * 
 */
void showIntro() {
    cout << "Welcome to your GPS system!" << endl << endl;
}

/**
 * @brief Sends message via terminal and reads user input 
 * to know if the program is suposed to run again
 * 
 * @return true to signal the program the run again
 * @return false to signal the end of the program
 */
bool restart() {
    cout << "Do you want to restart the program (y/n)? ";
    string response;
    cin >> response;
    if (response == "y") {
        return true;
    } else if (response == "n") {
        return false;
    } else {
        cout << "Invalid response. Please try again." << endl;
        return restart();
    }
}

/**
 * @brief Reunites data that will be used by the program
 * 
 * @return gpsInfo<T>  data that will be used by the program
 */
template <class T>
gpsInfo<T> getGpsInfo() { // função principal que recolhe as informações da interface para o algoritmo
    gpsInfo<T> resultado;
    resultado.mode = getMode();
    resultado.source = getStart<int>();
    resultado.destination = getDestination<int>();
    if (resultado.mode != "a" && resultado.mode != "b") {
        resultado.maxWalkingTime = getWalkingTime();
    }
    else {
        resultado.maxWalkingTime = 0;
    }
    resultado.restricted = isRestricted();
    if (resultado.restricted) {
        resultado.ignoredVertex = getIgnoredVertex<T>();
        resultado.ignoredEdge = getIgnoredEdge<int>();

        if (resultado.mode != "c") {
            resultado.include = includeVertex<int>();
        } else {
            resultado.include = 0;
        }

    } else {
        resultado.ignoredVertex = {};
        resultado.ignoredEdge = {};
        resultado.include = 0;
    }
    return resultado;
}

/**
 * @brief Retrieves the mode that will be included in the gpsInfo struct
 * 
 * @return string is the mode used by gpsInfo
 */
string getMode() { // recolhe o modo utilizado pelo utilizador (ref no getGpsInfo)
    string mode;
    cout << "a. Driving" << endl;
    cout << "b. Walking" << endl;
    cout << "c. Both" << endl;
    cout << "Please enter the mode of transportation (a/b/c): ";
    cin >> mode;
    if (mode != "a" && mode != "b" && mode != "c") {
        cout << "Invalid mode. Please try again." << endl;
        return getMode();
    }
    return mode;
}

/**
 * @brief receives input that decides if the route will have restrictions or not
 * 
 * @return true if there will be restrictions
 * @return false if there won't be restrictions
 */
bool isRestricted() {
    string response;
    cout << "Are there any restricted areas in your route (y/n)? ";
    cin >> response;
    if (response == "y") {
        return true;
    }
    else if (response == "n") {
        return false;
    }
    else {
        cout << "Invalid response. Please try again." << endl;
        return isRestricted();
    }
}

/**
 * @brief receives input about the origin vertex for the program
 *  
 * @return T start is the origin used in the gpsInfo struct
 */
template <class T>
T getStart() {
    T start;
    cout << "Please enter the starting point as an id: ";
    cin >> start;
    return start;
}

/**
 * @brief receives input about the destination vertex for the program
 *  
 * @return T start is the destination used in the gpsInfo struct
 */
template <class T>
T getDestination() {
    T dest;
    cout << "Please enter the destination point as an id: ";
    cin >> dest;
    return dest;
}

/**
 * @brief receives the maxWalkingTime used by gpsInfo struct for the eco friendly algorithm
 * 
 * @return int time is the maxWalkingTime for the gpsInfo struct
 */
int getWalkingTime() {
    int time;
    cout << "Please enter the maximum walking time: ";
    cin >> time;
    if (typeid(time) != typeid(int)) {
        cout << "Invalid time. Please try again." << endl;
        return getWalkingTime();
    } else if (time < 0) {
        cout << "Invalid time. Please try again." << endl;
        return getWalkingTime();
    }
    return time;
}

/**
 * @brief receives user input about the vertexes that should be ignored during the program
 * 
 * @return vector<T> ignoredVertex is the vector included in gpsInfo struct
 */
template <class T>
vector<T> getIgnoredVertex() {
    vector<T> ignoredVertex;
    int vertex;
    cout << "Please enter the id of the vertex you want to ignore (0 to stop): ";
    cin >> vertex;
    while (vertex != 0) {
        ignoredVertex.push_back(vertex);
        cout << "Please enter the id of the vertex you want to ignore (0 to stop): ";
        cin >> vertex;
    }
    return ignoredVertex;
}

/**
 * @brief receives input about the edges that should be ignored during the program
 * 
 * @return vector<pair<T,T>>  ignoredEdge that will be included in the gpsInfo struct
 */
template <class T>
vector<pair<T,T>> getIgnoredEdge() {
    vector<pair<T,T>> ignoredEdge;
    int source, dest;
    cout << "Please enter the id of the source vertex and the destination vertex of the edge you want to ignore (0 0 to stop): ";
    cin >> source >> dest;
    while (source != 0 | dest != 0) {
        if (source > 0 && dest > 0) {
            ignoredEdge.push_back(make_pair(source, dest));
        } else {
            cout << "Invalid input. Please try again." << endl;
        }
        cout << "Please enter the id of the source vertex and the destination vertex of the edge you want to ignore (0 0 to stop): ";
        cin >> source >> dest;
    }
    return ignoredEdge;
}

/**
 * @brief receives input about a vertex that should be included in the path generated by the program
 * 
 * @return T include is the vertex included in gpsInfo struct
 */
template <class T>
T includeVertex() {
    T include;
    cout << "Vertex to be included in path (0 if none): ";
    cin >> include;
    if (include < 0) {
        cout << "Invalid input. Please try again." << endl;
        return includeVertex<T>();
    }
    return include;
}

/**
 * @brief main function that receives the results of the program, organizes them and prints them
 * 
 * @param info is the info received in the beginning of the program by the other methods in this file
 * @param result is the results received by the program after receiving a gpsInfo turns it to a finaldata
 */
template<class T>
void print_result(gpsInfo<T> info, finaldata<T> result) {
    if (info.mode == "a") {
        if (!info.restricted) {
            cout << "Best driving route: ";
            if (!printResultRoute(result.bestDrivingRoute.driving, result.bestDrivingRoute.drivingTime)) return;

            cout << "Alternative driving route: ";
            printResultRoute(result.alternativeDrivingRoute.driving, result.alternativeDrivingRoute.drivingTime);
        } else {
            cout << "Restricted driving route: ";
            printResultRoute(result.restrictedDrivingRoute.driving, result.restrictedDrivingRoute.drivingTime);
        }
    } else {
        if (result.ecoRoute.driving.empty() || result.ecoRoute.walking.empty()) {
            cout << "Message: No eco-friendly route found." << endl;
            cout << "AltDrivingRoute1: ";
            printResultRoute(result.altEco1.driving, result.altEco1.drivingTime);
            cout << "ParkingSpot1: " << result.altEco1.parkingId << endl;
            cout << "AltWalkingRoute1: ";
            printResultRoute(result.altEco1.walking, result.altEco1.walkingTime);
            cout << "TotalTime1: " << result.altEco1.totalTime << endl;
            cout << "AltDrivingRoute2: ";
            printResultRoute(result.altEco2.driving, result.altEco2.drivingTime);
            cout << "ParkingSpot2: " << result.altEco2.parkingId << endl;
            cout << "AltWalkingRoute2: ";
            printResultRoute(result.altEco2.walking, result.altEco2.walkingTime);
            cout << "TotalTime2: " << result.altEco2.totalTime << endl;
        } else {
            cout << "DrivingRoute: ";
            printResultRoute(result.ecoRoute.driving, result.ecoRoute.drivingTime);
            cout << "ParkingSpot: " << result.ecoRoute.parkingId << endl;
            cout << "WalkingRoute: ";
            printResultRoute(result.ecoRoute.walking, result.ecoRoute.walkingTime);
            cout << "TotalTime: " << result.ecoRoute.totalTime << endl;
        }
    }
}

/**
 * @brief It prints the contents in the vector, if the vector is empty it prints out "none"
 * 
 * @param path path of vertexes
 * @param time time associated to the path
 * @return true prints vector contents
 * @return false prints "none" & vector is empty
 */
template <class T>
bool printResultRoute(vector<T> path, int const time) {
    if (path.empty()) cout << "none";
    else {
        for (auto node : path) {
            cout << node << " ";
        }
        cout << "(" << time << ")" << endl;
        return true;
    }
    return false;
}
