#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

// Par key->value que se guarda en el diccionario
template <typename V>
class TableEntry {
    public:
        std::string key;  // clave del par
        V value;          // valor del par

        // Entrada con key y value
        TableEntry(std::string key, V value) {
            this->key = key;
            this->value = value;
        }

        // Entrada solo con key (sin value)
        TableEntry(std::string key) {
            this->key = key;
        }

        // Entrada con key "" y sin value
        TableEntry() {
            key = "";
        }

        // Dos entradas son iguales si tienen la misma key (sin mirar el value)
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        // Dos entradas son distintas si tienen distinta key (sin mirar el value)
        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key != te2.key;
        }

        // Imprime la entrada como ('key' => value)
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' => " << te.value << ")";
            return out;
        }
};

#endif 
