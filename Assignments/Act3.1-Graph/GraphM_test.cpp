#include <iostream>
#include <string>

using namespace std;

#include "Graph.h"
#include "GraphM.h"
#include "Edge.h"

int main() {

    Graph<string> graph;
    GraphM<string> graphM;

    int opcion;
    string source;
    string target;
    int weight;

    do {
        cout << "\n===== GRAFOS =====" << endl;
        cout << "1. Agregar vertice" << endl;
        cout << "2. Agregar arista" << endl;
        cout << "3. Eliminar vertice" << endl;
        cout << "4. Eliminar arista" << endl;
        cout << "5. Imprimir grafos" << endl;
        cout << "6. BFS" << endl;
        cout << "7. DFS" << endl;
        cout << "8. Dijkstra" << endl;
        cout << "9. Salir" << endl;
        cout << "Selecciona una opcion: ";

        cin >> opcion;

        switch (opcion) {

            case 1:
                cout << "Nombre del vertice: ";
                cin >> source;

                try {
                    graph.addVertex(source);
                    graphM.addVertex(source);

                    cout << "Vertice agregado." << endl;
                }
                catch (exception &e) {
                    cout << e.what() << endl;
                }

                break;

            case 2:
                cout << "Vertice origen: ";
                cin >> source;

                cout << "Vertice destino: ";
                cin >> target;

                cout << "Peso: ";
                cin >> weight;

                try {
                    Edge<string> edge(source, target, weight);

                    graph.addEdge(edge);
                    graphM.addEdge(source, target, weight);

                    cout << "Arista agregada." << endl;
                }
                catch (exception &e) {
                    cout << e.what() << endl;
                }

                break;

            case 3:
                cout << "Vertice a eliminar: ";
                cin >> source;

                try {
                    graph.removeVertex(source);
                    graphM.removeVertex(source);

                    cout << "Vertice eliminado." << endl;
                }
                catch (exception &e) {
                    cout << e.what() << endl;
                }

                break;

            case 4:
                cout << "Vertice origen: ";
                cin >> source;

                cout << "Vertice destino: ";
                cin >> target;

                try {
                    graph.removeEdge(source, target);
                    graphM.removeEdge(source, target);

                    cout << "Arista eliminada." << endl;
                }
                catch (exception &e) {
                    cout << e.what() << endl;
                }

                break;

            case 5:
                cout << "\nLISTA DE ADYACENCIA:" << endl;
                graph.print();

                cout << "\nMATRIZ DE ADYACENCIA:" << endl;
                graphM.print();

                break;

            case 6:
                cout << "Vertice inicial: ";
                cin >> source;

                cout << "BFS lista: ";
                graph.BFS(source);

                cout << "BFS matriz: ";
                graphM.BFS(source);

                break;

            case 7:
                cout << "Vertice inicial: ";
                cin >> source;

                cout << "DFS lista: ";
                graph.DFS(source);

                cout << "DFS matriz: ";
                graphM.DFS(source);

                break;

            case 8:
                cout << "Vertice inicial: ";
                cin >> source;

                cout << "\nDijkstra lista:" << endl;
                graph.dijkstra(source);

                cout << "\nDijkstra matriz:" << endl;
                graphM.dijkstra(source);

                break;

            case 9:
                cout << "Programa terminado." << endl;
                break;

            default:
                cout << "Opcion invalida." << endl;
        }

    } while (opcion != 9);

    return 0;
}