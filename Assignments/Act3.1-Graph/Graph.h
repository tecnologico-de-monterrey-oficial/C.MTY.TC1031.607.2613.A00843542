#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include "Edge.h"

using namespace std;

template <typename T>
class Graph {
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;

    int findVertex(T vertex) {
        auto it = find(vertices.begin(), vertices.end(), vertex);

        if (it != vertices.end()) {
            return it - vertices.begin();
        }

        return -1;
    }

public:
    Graph() {}

    void addVertex(T vertex) {
        if (findVertex(vertex) == -1) {
            vertices.push_back(vertex);
            adjList.push_back(vector<Edge<T>>());
        } else {
            throw invalid_argument("El vertice ya existe");
        }
    }

    void addEdge(Edge<T> edge) {
        int sourceIndex = findVertex(edge.source);
        int targetIndex = findVertex(edge.target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw invalid_argument("La fuente o el destino no existen");
        }

        adjList[sourceIndex].push_back(edge);
    }

    void removeVertex(T vertex) {
        int index = findVertex(vertex);

        if (index == -1) {
            throw invalid_argument("El vertice no existe");
        }

        vertices.erase(vertices.begin() + index);
        adjList.erase(adjList.begin() + index);

        for (int i = 0; i < adjList.size(); i++) {
            for (int j = adjList[i].size() - 1; j >= 0; j--) {
                if (adjList[i][j].target == vertex) {
                    adjList[i].erase(adjList[i].begin() + j);
                }
            }
        }
    }

    void removeEdge(T source, T target) {
        int sourceIndex = findVertex(source);

        if (sourceIndex == -1 || findVertex(target) == -1) {
            throw invalid_argument("La fuente o el destino no existen");
        }

        for (int i = 0; i < adjList[sourceIndex].size(); i++) {
            if (adjList[sourceIndex][i].target == target) {
                adjList[sourceIndex].erase(
                    adjList[sourceIndex].begin() + i
                );
                return;
            }
        }
    }

    void print() {
        for (int i = 0; i < vertices.size(); i++) {
            cout << vertices[i] << ": ";

            for (int j = 0; j < adjList[i].size(); j++) {
                cout << adjList[i][j].target
                     << "-" << adjList[i][j].weight;

                if (j < adjList[i].size() - 1) {
                    cout << ", ";
                }
            }

            cout << endl;
        }
    }

    void BFS(T vertex) {
        vector<bool> status(vertices.size(), false);
        queue<int> q;

        int index = findVertex(vertex);

        if (index == -1) {
            cout << "El vertice no existe." << endl;
            return;
        }

        q.push(index);
        status[index] = true;

        while (!q.empty()) {
            index = q.front();
            q.pop();

            cout << vertices[index] << " ";

            for (auto neighbor : adjList[index]) {
                int neighborIndex = findVertex(neighbor.target);

                if (!status[neighborIndex]) {
                    q.push(neighborIndex);
                    status[neighborIndex] = true;
                }
            }
        }

        cout << endl;
    }

    void DFS(T vertex) {
        vector<bool> status(vertices.size(), false);
        stack<int> s;

        int index = findVertex(vertex);

        if (index == -1) {
            cout << "El vertice no existe." << endl;
            return;
        }

        s.push(index);

        while (!s.empty()) {
            index = s.top();
            s.pop();

            if (!status[index]) {
                status[index] = true;
                cout << vertices[index] << " ";

                for (int i = adjList[index].size() - 1; i >= 0; i--) {
                    int neighborIndex =
                        findVertex(adjList[index][i].target);

                    if (!status[neighborIndex]) {
                        s.push(neighborIndex);
                    }
                }
            }
        }

        cout << endl;
    }

    void dijkstra(T vertex) {
        int start = findVertex(vertex);

        if (start == -1) {
            cout << "El vertice no existe." << endl;
            return;
        }

        const int INF = numeric_limits<int>::max();

        vector<int> distance(vertices.size(), INF);
        vector<bool> visited(vertices.size(), false);

        distance[start] = 0;

        for (int count = 0; count < vertices.size(); count++) {

            int minDistance = INF;
            int current = -1;

            for (int i = 0; i < vertices.size(); i++) {
                if (!visited[i] && distance[i] < minDistance) {
                    minDistance = distance[i];
                    current = i;
                }
            }

            if (current == -1) {
                break;
            }

            visited[current] = true;

            for (auto edge : adjList[current]) {
                int neighbor = findVertex(edge.target);

                if (!visited[neighbor] &&
                    distance[current] != INF &&
                    distance[current] + edge.weight < distance[neighbor]) {

                    distance[neighbor] =
                        distance[current] + edge.weight;
                }
            }
        }

        cout << "Distancias desde " << vertex << ":" << endl;

        for (int i = 0; i < vertices.size(); i++) {
            cout << vertex << " -> " << vertices[i] << ": ";

            if (distance[i] == INF) {
                cout << "No hay camino";
            } else {
                cout << distance[i];
            }

            cout << endl;
        }
    }
};

#endif