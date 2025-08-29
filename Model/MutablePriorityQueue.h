// Original code by Gonçalo Leão
// Updated by DA 2024/2025 Team
#ifndef MUTABLE_H
#define MUTABLE_H

#include <vector>


/**
 * @class MutablePriorityQueue
 * @brief A mutable priority queue implemented as a binary heap.
 *
 * This class provides a priority queue that supports the following operations:
 * - insert
 * - extractMin
 * - decreaseKey
 * The elements in the priority queue must implement the following:
 * - An accessible field `int queueIndex`
 * - An operator< that defines the priority comparison.
 *
 * @tparam M The type of the elements stored in the priority queue.
 */
template <class M>
class MutablePriorityQueue {
    std::vector<M *> H;
    void heapifyUp(unsigned i);
    void heapifyDown(unsigned i);
    inline void set(unsigned i, M * x);
public:
    MutablePriorityQueue();
    void insert(M * x);
    M * extractMin();
    void decreaseKey(M * x);
    bool empty();
};

// Index calculations
#define parent(i) ((i) / 2)
#define leftChild(i) ((i) * 2)



/**
 * @brief Default constructor. Initializes an empty heap.
 */
template <class M>
MutablePriorityQueue<M>::MutablePriorityQueue() {
    H.push_back(nullptr);
    // indices will be used starting in 1
    // to facilitate parent/child calculations
}


/**
 * @brief Checks if the priority queue is empty.
 *
 * @return True if the queue is empty, otherwise false.
 * Complexity O(1).
 */
template <class M>
bool MutablePriorityQueue<M>::empty() {
    return H.size() == 1;
}


/**
 * @brief Extracts and removes the element with the minimum priority.
 *
 * The element with the minimum priority is removed, and the last element is moved to the root.
 * The heap property is restored by calling heapifyDown.
 *
 * @return The element with the minimum priority.
 * Complexity O(log n)
 */
template <class M>
M* MutablePriorityQueue<M>::extractMin() {
    auto x = H[1];
    H[1] = H.back();
    H.pop_back();
    if(H.size() > 1) heapifyDown(1);
    x->queueIndex = 0;
    return x;
}


/**
 * @brief Inserts a new element into the priority queue.
 *
 * The element is inserted at the end of the heap, and then heapifyUp is called to restore the heap property.
 *
 * @param x Pointer to the element to be inserted.
 * Complexity O(log n)
 */
template <class M>
void MutablePriorityQueue<M>::insert(M *x) {
    H.push_back(x);
    heapifyUp(H.size()-1);
}


/**
 * @brief Decreases the priority of an element in the heap.
 *
 * The priority of the element is decreased, and heapifyUp is called to restore the heap property.
 *
 * @param x Pointer to the element whose priorit going to be decreased.
 * Complexity O(log n)
 */
template <class M>
void MutablePriorityQueue<M>::decreaseKey(M *x) {
    heapifyUp(x->queueIndex);
}


/**
 * @brief Restores the heap property by moving an element up the heap.
 *
 * The element at index i is moved up to its correct position in the heap.
 *
 * @param i The index of the element that is going to move up.
 * Complexity O(log n)
 */
template <class M>
void MutablePriorityQueue<M>::heapifyUp(unsigned i) {
    auto x = H[i];
    while (i > 1 && *x < *H[parent(i)]) {
        set(i, H[parent(i)]);
        i = parent(i);
    }
    set(i, x);
}


/**
 * @brief Restores the heap property by moving an element down the heap.
 *
 * The element at index i is moved down to its correct position in the heap.
 *
 * @param i The index of the element that is going to move down.
 * Complexity O(log n)
 */
template <class M>
void MutablePriorityQueue<M>::heapifyDown(unsigned i) {
    auto x = H[i];
    while (true) {
        unsigned k = leftChild(i);
        if (k >= H.size())
            break;
        if (k+1 < H.size() && *H[k+1] < *H[k])
            ++k; // right child of i
        if ( ! (*H[k] < *x) )
            break;
        set(i, H[k]);
        i = k;
    }
    set(i, x);
}


/**
 * @brief Sets the element at index i in the heap.
 * @param i The index to set the element at.
 * @param x The element to place at index i.
 * Complexity O(1)
 */
template <class M>
void MutablePriorityQueue<M>::set(unsigned i, M * x) {
    H[i] = x;
    x->queueIndex = i;
}

#endif //MUTABLE_H
