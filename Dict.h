#ifndef DICT_H
#define DICT_H

#include <string>
#include <stdexcept>

template <typename V> 
class Dict {
    public:
        // Destructor virtual
        virtual ~Dict() {}

        // Inserta key/value. Lanza expt
        virtual void insert(std::string key, V value) = 0;

        // Busca el valor de la key lanza expt 
        virtual V search(std::string key) = 0;

        //Elimina el key/value y lanza expt
        virtual V remove(std::string key) = 0;

        // Da el num de elementos del Dict
        virtual int entries() = 0;
};

#endif
