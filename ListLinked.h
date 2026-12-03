#ifndef LISTLINKED_H
#define LISTLINKED_H

#include <ostream>
#include <stdexcept>
#include "List.h"
#include "Node.h"

// Lista enlazada de nodos (Práctica 1)
template <typename T>
class ListLinked : public List<T> {

    private:
        Node<T>* first;  // primer nodo de la lista
        int n;           // número de elementos

    public:
        ListLinked() {
            first = nullptr;
            n = 0;
        }

        // Libera todos los nodos de la lista
        ~ListLinked() {
            while (first != nullptr) {
                Node<T>* aux = first->next;
                delete first;
                first = aux;
            }
        }

        // Inserta e en la posición pos (0 <= pos <= n)
        void insert(int pos, T e) override {
            if (pos < 0 || pos > n) {
                throw std::out_of_range("Posición no válida");
            }
            if (pos == 0) {
                first = new Node<T>(e, first);
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                prev->next = new Node<T>(e, prev->next);
            }
            n++;
        }

        void append(T e) override {
            insert(n, e);
        }

        void prepend(T e) override {
            insert(0, e);
        }

        // Elimina y devuelve el elemento de la posición pos (0 <= pos < n)
        T remove(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición no válida");
            }
            Node<T>* borrar;
            if (pos == 0) {
                borrar = first;
                first = first->next;
            } else {
                Node<T>* prev = first;
                for (int i = 0; i < pos - 1; i++) {
                    prev = prev->next;
                }
                borrar = prev->next;
                prev->next = borrar->next;
            }
            T dato = borrar->data;
            delete borrar;
            n--;
            return dato;
        }

        // Devuelve el elemento de la posición pos (0 <= pos < n)
        T get(int pos) override {
            if (pos < 0 || pos >= n) {
                throw std::out_of_range("Posición no válida");
            }
            Node<T>* aux = first;
            for (int i = 0; i < pos; i++) {
                aux = aux->next;
            }
            return aux->data;
        }

        // Devuelve la posición de e en la lista, o -1 si no está
        int search(T e) override {
            Node<T>* aux = first;
            int pos = 0;
            while (aux != nullptr) {
                if (aux->data == e) {
                    return pos;
                }
                aux = aux->next;
                pos++;
            }
            return -1;
        }

        bool empty() override {
            return n == 0;
        }

        int size() override {
            return n;
        }

        T operator[](int pos) {
            return get(pos);
        }

        friend std::ostream& operator<<(std::ostream &out, const ListLinked<T> &list) {
            out << "[";
            Node<T>* aux = list.first;
            while (aux != nullptr) {
                out << " " << aux->data;
                aux = aux->next;
            }
            out << " ]";
            return out;
        }
};

#endif 
