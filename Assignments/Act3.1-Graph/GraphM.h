#ifndef GraphM_h
#define GraphM_h

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include <stdexcept>

using namespace std;

template <typename T>
class GraphM {
private:
    vector<vector<int>> matrix;
    vector<T> vertices;

    int findVertex(T vertex) {
        for (int i = 0; i < vertices.size(); i++) {
            if (vertices[i] == vertex) {
                return i;
            }
        }

        return -1;
    }

public:
    GraphM() {}

    void addVertex(T vertex) {
        if (findVertex(vertex) != -1) {
            throw invalid_argument("El vertice ya existe");
        }

        vertices.push_back(vertex);

        for (int i = 0; i < matrix.size(); i++) {
            matrix[i].push_back(0);
        }

        matrix.push_back(vector<int>(vertices.size(), 0));
    }

    void addEdge(T source, T target, int weight) {
        int sourceIndex = findVertex(source);
        int targetIndex = findVertex(target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw invalid_argument("La fuente o el destino no existen");
        }

        matrix[sourceIndex][targetIndex] = weight;
    }

    void removeVertex(T vertex) {
        int index = findVertex(vertex);

        if (index == -1) {
            throw invalid_argument("El vertice no existe");
        }

        vertices.erase(vertices.begin() + index);

        matrix.erase(matrix.begin() + index);

        for (int i = 0; i < matrix.size(); i++) {
            matrix[i].erase(matrix[i].begin() + index);
        }
    }

    void removeEdge(T source, T target) {
        int sourceIndex = findVertex(source);
        int targetIndex = findVertex(target);

        if (sourceIndex == -1 || targetIndex == -1) {
            throw invalid_argument("La fuente o el destino no existen");
        }

        matrix[sourceIndex][targetIndex] = 0;
    }

    void print() {
        cout << "\t";

        for (int i = 0; i < vertices.size(); i++) {
            cout << vertices[i] << "\t";
        }

        cout << endl;

        for (int i = 0; i < vertices.size(); i++) {
            cout << vertices[i] << "\t";

            for (int j = 0; j < vertices.size(); j++) {
                cout << matrix[i][j] << "\t";
            }

            cout << endl;
        }
    }

    void BFS(T vertex) {
        int start = findVertex(vertex);

        if (start == -1) {
            cout << "El vertice no existe." << endl;
            return;
        }

        vector<bool> visited(vertices.size(), false);
        queue<int> q;

        q.push(start);
        visited[start] = true;

        while (!q.empty()) {
            int current = q.front();
            q.pop();

            cout << vertices[current] << " ";

            for (int i = 0; i < vertices.size(); i++) {
                if (matrix[current][i] != 0 && !visited[i]) {
                    q.push(i);
                    visited[i] = true;
                }
            }
        }

        cout << endl;
    }

    void DFS(T vertex) {
        int start = findVertex(vertex);

        if (start == -1) {
            cout << "El vertice no existe." << endl;
            return;
        }

        vector<bool> visited(vertices.size(), false);
        stack<int> s;

        s.push(start);

        while (!s.empty()) {
            int current = s.top();
            s.pop();

            if (!visited[current]) {
                visited[current] = true;

                cout << vertices[current] << " ";

                for (int i = vertices.size() - 1; i >= 0; i--) {
                    if (matrix[current][i] != 0 && !visited[i]) {
                        s.push(i);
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

            for (int i = 0; i < vertices.size(); i++) {

                if (matrix[current][i] != 0 &&
                    !visited[i] &&
                    distance[current] != INF &&
                    distance[current] + matrix[current][i] < distance[i]) {

                    distance[i] =
                        distance[current] + matrix[current][i];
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