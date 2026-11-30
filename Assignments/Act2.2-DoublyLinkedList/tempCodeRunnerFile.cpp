#include <iostream>
using namespace std;

#include "DoublyLinkedList.h"

int main() {

    DoublyLinkedList<int> lista;

    lista.addFirst(10);
    lista.addFirst(20);
    lista.addLast(30);

    cout << lista.getData(0) << endl;
    cout << lista.getData(1) << endl;
    cout << lista.getData(2) << endl;

    lista.insert(1, 50);

    cout << "Despues de insert:" << endl;
    cout << lista.getData(0) << endl;
    cout << lista.getData(1) << endl;
    cout << lista.getData(2) << endl;
    cout << lista.getData(3) << endl;

    return 0;
}