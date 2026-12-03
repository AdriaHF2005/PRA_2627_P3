#ifndef NODE_H
#define NODE_H

#include <ostream>

// Nodo de una lista enlazada (Práctica 1)
template <typename T>
class Node {
    public:
        T data;         // dato almacenado en el nodo
        Node<T>* next;  // puntero al siguiente nodo

        Node(T data, Node<T>* next = nullptr) {
            this->data = data;
            this->next = next;
        }

        friend std::ostream& operator<<(std::ostream &out, const Node<T> &node) {
            out << node.data;
            return out;
        }
};

#endif 
