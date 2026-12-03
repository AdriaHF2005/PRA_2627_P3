#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "ListLinked.h"

// Diccionario implementado con una tabla hash con encadenamiento
template <typename V>
class HashTable: public Dict<V> {

    private:
        int n;                               // número de elementos almacenados
        int max;                             // número de cubetas de la tabla
        ListLinked<TableEntry<V>>* table;    // tabla de cubetas (array de listas)

        // Función hash: suma de los códigos ASCII de key módulo max
        int h(std::string key) {
            int suma = 0;
            for (int i = 0; i < (int)key.size(); i++) {
                suma += int(key.at(i));
            }
            return suma % max;
        }

    public:
        // Reserva memoria para size cubetas
        HashTable(int size) {
            table = new ListLinked<TableEntry<V>>[size];
            n = 0;
            max = size;
        }

        // Libera la memoria de la tabla
        ~HashTable() {
            delete[] table;
        }

        // Devuelve el número de cubetas
        int capacity() {
            return max;
        }

        // Devuelve el value correspondiente a key
        V operator[](std::string key) {
            return search(key);
        }

        // Imprime la tabla hash: entradas, capacidad y contenido de cada cubeta
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "Tabla hash: " << th.n << " entradas, capacidad " << th.max << "\n";
            for (int i = 0; i < th.max; i++) {
                out << "Cubeta " << i << ": " << th.table[i] << "\n";
            }
            return out;
        }

        void insert(std::string key, V value) override {
            int pos = h(key);
            // Si la key ya está en su cubeta, error
            if (table[pos].search(TableEntry<V>(key)) != -1) {
                throw std::runtime_error("La clave ya existe");
            }
            table[pos].append(TableEntry<V>(key, value));
            n++;
        }

        V search(std::string key) override {
            int pos = h(key);
            int i = table[pos].search(TableEntry<V>(key));
            if (i == -1) {
                throw std::runtime_error("La clave no existe");
            }
            return table[pos].get(i).value;
        }

        V remove(std::string key) override {
            int pos = h(key);
            int i = table[pos].search(TableEntry<V>(key));
            if (i == -1) {
                throw std::runtime_error("La clave no existe");
            }
            n--;
            return table[pos].remove(i).value;
        }

        int entries() override {
            return n;
        }
};

#endif 
