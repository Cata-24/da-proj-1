// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team
#ifndef EDGE_H
#define EDGE_H

#include "./vertex.h"
#include "./graph.h"

using namespace std;

template <class T>
class Vertex;

template <class T>
class Edge {
public:
    /**
     * @brief Constructs an edge between two vertices weights for driving and walking.
     *
     * @param orig Pointer to the initial vertex.
     * @param dest Pointer to the destination vertex.
     * @param driving Weight of the edge for driving.
     * @param walking Weight of the edge for walking.
     */
    Edge(Vertex<T> *orig, Vertex<T> *dest, int driving, int walking);


    /**
     * @brief Gets the destination vertex of the edge.
     * @return Pointer to the destination vertex.
     */
    Vertex<T> * getDest() const;


    /**
     * @brief Gets the weight for driving.
     * @return Driving weight.
     */
    int getDriving() const;


    /**
     * @brief Checks if the edge is selected.
     * @return True if selected, otherwise false.
     */
    bool isSelected() const;


    /**
     * @brief Gets the origin vertex of the edge.
     * @return Pointer to the origin vertex.
     */
    Vertex<T> * getOrig() const;


    /**
     * @brief Gets the reverse edge in a bidirectional graph.
     * @return Pointer to the reverse edge, or nullptr if not set.
     */
    Edge<T> *getReverse() const;


    /**
     * @brief Gets the weight for walking.
     * @return Walking weight.
     */
    int getWalking() const;


    /**
     * @brief Checks if the edge is going to be ignored.
     * @return True if it is ignored, false otherwise.
     */
    bool isIgnored() const;


    /**
     * @brief Sets if the edge should be ignored.
     * @param ignored True to ignore the edge, otherwise false.
     */
    void setIgnored(bool ignored);


    /**
     * @brief Sets the edge as selected or not.
     * @param selected True to select, otherwise false.
     */
    void setSelected(bool selected);


    /**
     * @brief Sets the reverse edge for bidirectional graphs.
     * @param reverse Pointer to the reverse edge.
     */
    void setReverse(Edge<T> *reverse);
protected:
    Vertex<T> *dest; // pointer to destination vertex
    int driving; // weight for driving
    int walking; // weight for walking

    // auxiliary fields
    bool selected = false;
    bool ignored = false;

    // used for bidirectional edges
    Vertex<T> *orig; //pointer to the original vertex
    Edge<T> *reverse = nullptr; //pointer to the reverse edge

};

template <class T>
Edge<T>::Edge(Vertex<T> *orig, Vertex<T> *dest, int driving, int walking): orig(orig), dest(dest), driving(driving), walking(walking) {}

template <class T>
Vertex<T> * Edge<T>::getDest() const {
    return this->dest;
}

template <class T>
int Edge<T>::getDriving() const {
    return this->driving;
}

template<class T>
int Edge<T>::getWalking() const {
    return this->walking;
}


template <class T>
Vertex<T> * Edge<T>::getOrig() const {
    return this->orig;
}

template <class T>
Edge<T> *Edge<T>::getReverse() const {
    return this->reverse;
}

template <class T>
bool Edge<T>::isSelected() const {
    return this->selected;
}


template <class T>
void Edge<T>::setSelected(bool selected) {
    this->selected = selected;
}

template <class T>
void Edge<T>::setReverse(Edge<T> *reverse) {
    this->reverse = reverse;
}

template<class T>
bool Edge<T>::isIgnored() const {
    return this->ignored;
}

template<class T>
void Edge<T>::setIgnored(bool ignored) {
    this->ignored = ignored;
}



#endif //EDGE_H
