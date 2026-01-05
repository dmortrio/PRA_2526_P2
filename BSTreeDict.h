#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict : public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;

    public:
        // Constructor
        BSTreeDict() {
            tree = new BSTree<TableEntry<V>>();
        }

        // Destructor
        ~BSTreeDict() {
            delete tree;
        }

        // Método entries() 
        int entries() override {
            return tree->size();
        }

        // Método insert()
        void insert(std::string key, V value) override {
            TableEntry<V> entry(key, value);
            tree->insert(entry); //si existe lanza excpt
        }

        // Método search()
        V search(std::string key) override {
            TableEntry<V> target(key); // Entrada solo con la key
            return tree->search(target).value; 
        }

        // Método remove() 
        V remove(std::string key) override {
            TableEntry<V> target(key);
            V val = search(key);
            tree->remove(target);
            return val;
        }

        // Sobrecarga operador []
        V operator[](std::string key) {
            return search(key);
        }

        // Sobrecarga operador << para imprimir
        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &dict) {
            out << *(dict.tree);
            return out;
        }
};

#endif
