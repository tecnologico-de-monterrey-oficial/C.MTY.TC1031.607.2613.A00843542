#ifndef Heap_h
#define Heap_h

#include <iostream>
#include <vector>
#include <stdexcept>

using namespace std;

template <typename T>
class Heap {
private:
    vector<T> heap;

    void swap(int a, int b) {
        T temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void shiftDown(int index) {
        int sizeHeap = heap.size();

        while (true) {
            int left = 2 * index + 1;
            int right = 2 * index + 2;
            int largest = index;

            if (left < sizeHeap && heap[left] > heap[largest]) {
                largest = left;
            }

            if (right < sizeHeap && heap[right] > heap[largest]) {
                largest = right;
            }

            if (largest == index) {
                break;
            }

            swap(index, largest);
            index = largest;
        }
    }

public:
    Heap() {}

    Heap(vector<T> list) {
        heap = list;

        for (int i = heap.size() / 2 - 1; i >= 0; i--) {
            shiftDown(i);
        }
    }

    void push(T data) {
        heap.push_back(data);

        int index = heap.size() - 1;

        while (index > 0) {
            int father = (index - 1) / 2;

            if (heap[index] > heap[father]) {
                swap(index, father);
                index = father;
            } else {
                break;
            }
        }
    }

    T pop() {
        if (heap.empty()) {
            throw out_of_range("Heap is empty");
        }

        T data = heap[0];

        heap[0] = heap.back();
        heap.pop_back();

        if (!heap.empty()) {
            shiftDown(0);
        }

        return data;
    }

    T top() {
        if (heap.empty()) {
            throw out_of_range("Heap is empty");
        }

        return heap[0];
    }

    bool empty() {
        return heap.empty();
    }

    int size() {
        return heap.size();
    }

    void print() {
        for (int i = 0; i < heap.size(); i++) {
            cout << heap[i] << " ";
        }
        cout << endl;
    }

    void printTree(int index, int space) {
        if (index >= heap.size()) {
            return;
        }

        space += 5;

        printTree(2 * index + 2, space);

        cout << endl;

        for (int i = 5; i < space; i++) {
            cout << " ";
        }

        cout << heap[index] << "\n";

        printTree(2 * index + 1, space);
    }
};

#endif