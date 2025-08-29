// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team
#ifndef VERTEX_H
#define VERTEX_H

#include <vector>
#include "./graph.h"
#include "./edge.h"
#include "./MutablePriorityQueue.h"

using namespace std;


/**
 * @class Vertex
 * @brief A class representing a vertex in a graph.
 *
 * This class encapsulates the properties of a vertex, including its data, and more
 * auxiliary information like its visited status, degree, and incoming edges. It also provides methods
 * for adding/removing edges and setting various vertex properties.
 *
 * @tparam T The type of information stored in the vertex.
 */
template <class T>
class Vertex {
public:


    /**
     * @brief Constructor to initialize a vertex with given information.
     *
     * @param in The information to be stored in the vertex.
     */
    Vertex(T in);


    /**
     * @brief Comparison operator.
     *
     * Compares two vertices based on their distance values.
     *
     * @param vertex The other vertex to compare with.
     * @return True if the current vertex's distance is smaller than the provided vertex's distance.
     */
    bool operator<(Vertex<T> & vertex) const; // // required by MutablePriorityQueue

    T getInfo() const;
    std::vector<Edge<T> *> getAdj() const;
    bool isIgnored() const;
    double getDist() const;
    Edge<T> *getPath() const;


    void setIgnored(bool ignored);
    void setDist(double dist);
    void setPath(Edge<T> *path);
    Edge<T> * addEdge(Vertex<T> *dest, int driving, int walking);
    bool removeEdge(T in);
    void removeOutgoingEdges();

    void setParking(bool parking);
    bool getParking() const;
    void setCode(string code);
    string getCode() const;
    void setLocation(string location);
    string getLocation() const;

    friend class MutablePriorityQueue<Vertex>;
protected:
    T info;                // info node
    std::vector<Edge<T> *> adj;  // outgoing edges

    bool parking = false; // used by the available parking problem
    string location = ""; // location of the vertex
    string code = "";

    // auxiliary fields
    bool ignored = false; // used for restricted diving route
    bool visited = false; // used by DFS, BFS, Prim ...
    bool processing = false; // used by isDAG (in addition to the visited attribute)
    int low = -1, num = -1; // used by SCC Tarjan
    unsigned int indegree; // used by topsort
    double dist = 0;
    Edge<T> *path = nullptr;

    std::vector<Edge<T> *> incoming; // incoming edges

    int queueIndex = 0; 		// required by MutablePriorityQueue and UFDS

    void deleteEdge(Edge<T> *edge);
};

template <class T>
Vertex<T>::Vertex(T in) : info(in) {}


     /**
     * @brief Adds an outgoing edge from this vertex to a destination vertex.
     *
     * @param d The destination vertex.
     * @param driving The driving weight of the edge.
     * @param walking The walking weight of the edge.
     * @return A pointer to the newly created edge.
     */
template <class T>
Edge<T> * Vertex<T>::addEdge(Vertex<T> *d, int driving, int walking) {
    auto newEdge = new Edge<T>(this, d, driving, walking);
    adj.push_back(newEdge);
    d->incoming.push_back(newEdge);
    return newEdge;
}

template <class T>
T Vertex<T>::getInfo() const {
    return this->info;
}

template <class T>
void Vertex<T>::setCode(string code) {
    this->code = code;
}

template <class T>
void Vertex<T>::setLocation(string location) {
    this->location = location;
}

template <class T>
void Vertex<T>::setParking(bool parking) {
    this->parking = parking;
}

template <class T>
string Vertex<T>::getCode() const {
    return this->code;
}


    /**
     * @brief Removes an outgoing edge that goes to the destination vertex.
     *
     * @param in The information of the destination vertex.
     * @return True if the edge was successfully removed, otherwise false.
     */
template <class T>
bool Vertex<T>::removeEdge(T in) {
    bool removedEdge = false;
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        Vertex<T> *dest = edge->getDest();
        if (dest->getInfo() == in) {
            it = adj.erase(it);
            deleteEdge(edge);
            removedEdge = true; // allows for multiple edges to connect the same pair of vertices (multigraph)
        }
        else {
            it++;
        }
    }
    return removedEdge;
}

    /**
     * @brief Removes an outgoing edge.
     */
template <class T>
void Vertex<T>::removeOutgoingEdges() {
    auto it = adj.begin();
    while (it != adj.end()) {
        Edge<T> *edge = *it;
        it = adj.erase(it);
        deleteEdge(edge);
    }
}

template <class T>
bool Vertex<T>::operator<(Vertex<T> & vertex) const {
    return this->dist < vertex.dist;
}


template <class T>
std::vector<Edge<T>*> Vertex<T>::getAdj() const {
    return this->adj;
}


template <class T>
double Vertex<T>::getDist() const {
    return this->dist;
}

template <class T>
Edge<T> *Vertex<T>::getPath() const {
    return this->path;
}


template <class T>
void Vertex<T>::setDist(double dist) {
    this->dist = dist;
}

template <class T>
void Vertex<T>::setPath(Edge<T> *path) {
    this->path = path;
}


    /**
     * @brief Deletes the specified edge from the vertex's adjacency list and its incoming list in the destination vertex.
     *
     * @param edge The edge that is going to be deleted.
     */
template <class T>
void Vertex<T>::deleteEdge(Edge<T> *edge) {
    Vertex<T> *dest = edge->getDest();
    // Remove the corresponding edge from the incoming list
    auto it = dest->incoming.begin();
    while (it != dest->incoming.end()) {
        if ((*it)->getOrig()->getInfo() == info) {
            it = dest->incoming.erase(it);
        }
        else {
            it++;
        }
    }
    delete edge;
}

template <class T>
bool Vertex<T>::getParking() const {
    return this->parking;
}

template <class T>
string Vertex<T>::getLocation() const {
    return this->location;
}

template<class T>
bool Vertex<T>::isIgnored() const {
    return this->ignored;
}

template<class T>
void Vertex<T>::setIgnored(bool ignored) {
    this->ignored = ignored;
}



#endif //VERTEX_H
