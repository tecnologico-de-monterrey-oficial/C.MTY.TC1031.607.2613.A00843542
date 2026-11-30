
#ifndef Graph_h
#define Graph_h

#include <vector>
#include "Edge.h"

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
};






#endif /* Graph_h */