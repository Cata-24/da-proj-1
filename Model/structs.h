#ifndef STRUCTS_H
#define STRUCTS_H


/**
 * @struct gpsInfo
 * @brief Structure to store GPS and navigation-related information.
 *
 * This structure holds data about the transportation mode, source and destination points, and
 * configuration related to restrictions and walking times. It also maintains lists of
 * ignored vertices and edges.
 *
 * @tparam T Data type representing a source/destination point.
 */
template <class T>
struct gpsInfo {
    std::string mode;
    T source;
    T destination;
    bool restricted = false;
    int maxWalkingTime;
    vector<T> ignoredVertex;
    vector<pair<T,T>> ignoredEdge;
    T include = 0;
};



/**
 * @struct routeInfo
 * @brief Structure to store information about a specific route.
 *
 * This structure contains routes for walking and driving, along with the associated travel times,
 * and the parking associated with the route.
 *
 * @tparam T Data type representing a source/destination point (e.g., GPS coordinates or vertex identifiers).
 */
template <class T>
struct routeInfo {
    vector <T> walking;
    vector <T> driving;
    int walkingTime;
    int drivingTime;
    int totalTime;
    T parkingId;

    /**
     * @brief Overloaded assignment operator to copy data from another route.
     *
     * This method copies the data from the `temp` structure to the current structure.
     *
     * @param temp The other `routeInfo` structure to be copied.
     */
    void operator=(routeInfo<T> & temp);
};

template <class T>
void routeInfo<T>::operator=(routeInfo &temp) {
    this->walking = temp.walking;
    this->driving = temp.driving;
    this->walkingTime = temp.walkingTime;
    this->drivingTime = temp.drivingTime;
    this->totalTime = temp.totalTime;
    this->parkingId = temp.parkingId;
}


/**
 * @struct finaldata
 * @brief Structure to store output values.
 *
 * This structure contains various possible final routes for a journey, including driving routes,
 * alternative routes, restricted routes, and eco-friendly routes.
 *
 * @tparam T Data type representing a source/destination point.
 */
template <class T>
struct finaldata {
    routeInfo<T> bestDrivingRoute;
    routeInfo<T> alternativeDrivingRoute;
    routeInfo<T> restrictedDrivingRoute;
    routeInfo<T> ecoRoute, altEco1, altEco2;
};



#endif //STRUCTS_H
