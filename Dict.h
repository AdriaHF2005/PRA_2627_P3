#ifndef DICT_H
#define DICT_H

#include <string>

// Interfaz genérica del Diccionario (clase abstracta pura)
template <typename V>
class Dict {
    public:
        virtual ~Dict() {}

        // Inserta el par key->value. Lanza std::runtime_error si key ya existe
        virtual void insert(std::string key, V value) = 0;

        // Devuelve el value asociado a key. Lanza std::runtime_error si no existe
        virtual V search(std::string key) = 0;

        // Elimina el par key->value y devuelve el value. Lanza std::runtime_error si no existe
        virtual V remove(std::string key) = 0;

        // Devuelve el número de elementos del diccionario
        virtual int entries() = 0;
};

#endif 
