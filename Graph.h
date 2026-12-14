#pragma once
#include "Node.h"

// An undirected, unweighted graph stored as adjacency lists.
// Vertices are numbered 0, 1, 2, ... in the order they are added.
// adj_[v] is the head of a chain of Node<int>. Each node holds one neighbor of v.
// Graph is not a template: vertices are always numbered with int.
//
// RULES (do not change):
//   - Keep every name and signature exactly as written.
//   - New neighbors go at the FRONT of a chain.
class Graph {
private:
    Node<int>** adj_;     // an array of capacity_ chain heads
    int capacity_;        // the most vertices this graph can hold
    int numVertices_;     // how many vertices have been added
    int numEdges_;        // how many friendships (each counted once)

public:
    // TODO 1: make the adjacency array. Every vertex starts with no neighbors.
    Graph(int capacity) : adj_(nullptr), capacity_(capacity), numVertices_(0), numEdges_(0) {
        adj_ = new Node<int>*[capacity_];

        for (int i = 0; i < capacity_; ++i) {
            adj_[i] = nullptr;
        }
    }

    // TODO 2: free every node, every int it holds, and the adjacency array.
    ~Graph() {
        for (int i = 0; i < numVertices_; ++i) {
            Node<int>* Vptr = adj_[i];
            while (Vptr != nullptr) {
                Node<int> *next = Vptr->next;
                delete Vptr->data;
                delete Vptr;
                Vptr = next;
            }
        }
        delete[] adj_;
        }

    // Adds a vertex and returns its number. Returns -1 if the graph is full. GIVEN.
    int addVertex() {
        if (numVertices_ == capacity_) {
            return -1;
        }
        numVertices_++;
        return numVertices_ - 1;
    }

    // TODO 3: is there an edge between a and b?
    bool hasEdge(int a, int b) const {
        if (a < numVertices_ && a > -1) {
            const Node<int>* Vptr = adj_[a];
            while (Vptr != nullptr) {
                //data is a pointer to an int, we gotta dereference it
                if (*(Vptr->data) == b) {
                    return true;
                }
                Vptr = Vptr->next;
            }
        }
        return false;
    }

    // TODO 4: add an undirected edge between a and b.
    //   - Return false (and add nothing) if a or b is not a vertex,
    //     if a == b, or if the edge already exists.
    //   - Otherwise put b at the FRONT of a's chain, put a at the FRONT of b's chain,
    //     count the edge once, and return true.
    bool addEdge(int a, int b) {
        //is a is a vertex
        if (!(a < numVertices_ && a > -1)) {
            return false;
        }
        // is b a vertex
        if (!(b < numVertices_ && b > -1)) {
            return false;
        }
        if (a == b) {
            return false;
        }
        if (hasEdge(a, b)) {
            return false;
        }

        //prep time
        int* bID = new int(b);
        int* aID = new int(a);
        Node<int>* bPtr = new Node<int>(bID);
        Node<int>* aPtr = new Node<int>(aID);

        //point to old head, then make it the new head
        bPtr->next = adj_[a];
        adj_[a] = bPtr;

        aPtr->next = adj_[b];
        adj_[b] = aPtr;

        ++numEdges_;
        return true;
    }

    // TODO 5: how many neighbors does v have?
    int degree(int v) const {
        if (v < 0 || v >= numVertices_) {
            return 0;
        }

        int neighborCount = 0;
        Node<int>* neighbor = adj_[v];
        while (neighbor != nullptr) {
            neighborCount++;
            neighbor = neighbor->next;
        }

        return neighborCount;
    }

    // The first node in v's chain. Walk it with ->next. GIVEN.
    Node<int>* neighbors(int v) const {
        return adj_[v];
    }

    int numVertices() const { return numVertices_; }
    int numEdges() const { return numEdges_; }
};
