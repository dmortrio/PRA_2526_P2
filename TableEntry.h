#ifndef TABLEENTRY_H
#define TABLEENTRY_H

#include <string>
#include <ostream>

template <typename V>
class TableEntry {
	    public:
        std::string key;
        V value;

        // Constructor con clave y valor
        TableEntry(std::string key, V value) : key(key), value(value) {}

        // Constructor con clave
        TableEntry(std::string key) : key(key) {}

        // Constructor por defecto
        TableEntry() : key("") {}

        // Sobrecarga operador == 
        friend bool operator==(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key == te2.key;
        }

        // Sobrecarga operador !=
        friend bool operator!=(const TableEntry<V> &te1, const TableEntry<V> &te2) {
            return te1.key != te2.key;
        }

        // Sobrecarga operador << 
        friend std::ostream& operator<<(std::ostream &out, const TableEntry<V> &te) {
            out << "('" << te.key << "' -> " << te.value << ")";
            return out;
        }
};

#endif
