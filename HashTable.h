#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include <string>
#include "Dict.h"
#include "TableEntry.h"

//Practica 1
#include "../PRA_2526_P1/ListLinked.h" 

template <typename V>
class HashTable : public Dict<V> {
    private:
        int n;   
        int max; // Tamaño de tabla
        ListLinked<TableEntry<V>>* table;

        //Suma ASSIC
        int h(std::string key) {
            int sum = 0;
            for (char c : key) {
                sum += static_cast<int>(c);
            }
            return sum % max;
        }

    public:
        // Constructor
        HashTable(int size) {
            n = 0;
            max = size;
            table = new ListLinked<TableEntry<V>>[max]; // Reservar memoria para los slots
        }

        // Destructor
        ~HashTable() {
            delete[] table;
        }

        // Devuelve capacidad total
        int capacity() {
            return max;
        }

        // Implementación de insert
        void insert(std::string key, V value) override {
            int index = h(key);
            
            //Comprobar si existe y busca por key
            TableEntry<V> entry(key, value);
            if (table[index].search(entry) != -1) {
                throw std::runtime_error("Key '" + key + "' already exists!");
            }

            table[index].prepend(entry); 
            n++;
        }

        // Implementación de search
        V search(std::string key) override {
            int index = h(key);
            TableEntry<V> target(key); //Entrada con key nada mas
            
            int pos = table[index].search(target);
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }

            return table[index].get(pos).value;
        }

        // Implementación de remove
        V remove(std::string key) override {
            int index = h(key);
            TableEntry<V> target(key);

            int pos = table[index].search(target);
            if (pos == -1) {
                throw std::runtime_error("Key '" + key + "' not found!");
            }

            V val = table[index].get(pos).value;
            table[index].remove(pos);
            n--;
            return val;
        }

        // Implementación de entry
        int entries() override {
            return n;
        }

        // Sobrecarga operador []
        V operator[](std::string key) {
            return search(key);
        }

        // Sobrecarga salida
        friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th) {
            out << "HashTable [entries: " << th.n << ", capacity: " << th.max << "]\n";
            out << "============\n\n";
            for (int i = 0; i < th.max; i++) {
                out << "== Cubeta " << i << " ==\n\n";
                out << "List => " << th.table[i] << "\n\n";
            }
            out << "============\n";
            return out;
        }
};

#endif
