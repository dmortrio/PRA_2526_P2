#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T>
class BSTree {
    private:
        int nelem;        
        BSNode<T> *root;    

        //Metodos privados recursivos

        //Busca e en n
        BSNode<T>* search(BSNode<T>* n, T e) const {
            if (n == nullptr) {
                throw std::runtime_error("Element not found");
            }
            if (n->elem < e) {
                return search(n->right, e);
            } else if (n->elem > e) {
                return search(n->left, e);
            } else {
                return n; 
            }
        }

        // Insercion de e en n
        BSNode<T>* insert(BSNode<T>* n, T e) {
            if (n == nullptr) {
                return new BSNode<T>(e);
            }
            if (n->elem == e) {
                throw std::runtime_error("Duplicated element");
            }
            if (n->elem > e) {
                n->left = insert(n->left, e);
            } else {
                n->right = insert(n->right, e);
            }
            return n;
        }

        // Recorrido izq raiz der
        void print_inorder(std::ostream &out, BSNode<T>* n) const {
            if (n != nullptr) {
                print_inorder(out, n->left);
                out << n->elem << " ";
                print_inorder(out, n->right);
            }
        }

        // Eliminación recursiva
        BSNode<T>* remove(BSNode<T>* n, T e) {
            if (n == nullptr) {
                throw std::runtime_error("Element not found");
            }
            if (n->elem > e) {
                n->left = remove(n->left, e);
            } else if (n->elem < e) {
                n->right = remove(n->right, e);
            } else {
                // Elemento encontrado.
                if (n->left != nullptr && n->right != nullptr) {
                    //2 hijos
                    n->elem = max(n->left);
                    n->left = remove_max(n->left);
                } else {
                    // Hoja o un solo hijo
                    BSNode<T>* toDelete = n;
                    n = (n->left != nullptr) ? n->left : n->right;
                    delete toDelete;
                }
            }
            return n;
        }

        // Devuelve el valor máximo del subárbol
        T max(BSNode<T>* n) const {
            if (n == nullptr) {
                throw std::runtime_error("Empty subtree");
            }
            while (n->right != nullptr) {
                n = n->right;
            }
            return n->elem;
        }

        // Elimina el nodo con valor maximo del subarbol
        BSNode<T>* remove_max(BSNode<T>* n) {
            if (n->right == nullptr) {
                BSNode<T>* leftChild = n->left;
                delete n;
                return leftChild;
            }
            n->right = remove_max(n->right);
            return n;
        }

        // Borrado en cascada
        void delete_cascade(BSNode<T>* n) {
            if (n != nullptr) {
                delete_cascade(n->left);
                delete_cascade(n->right);
                delete n;
            }
        }

    public:
        //Metodos publicos

        // Constructor
        BSTree() {
            nelem = 0;
            root = nullptr;
        }

        // Tamaño
        int size() const {
            return nelem;
        }

        // Búsqueda
        T search(T e) const {
            return search(root, e)->elem;
        }

        // Operador []
        T operator[](T e) const {
            return search(e);
        }

        // Inserción
        void insert(T e) {
            root = insert(root, e);
            nelem++;
        }

        // Operador de salida << 
        friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
            bst.print_inorder(out, bst.root);
            return out;
        }

        // Eliminación
        void remove(T e) {
            root = remove(root, e);
            nelem--;
        }

        // Destructor
        ~BSTree() {
            delete_cascade(root);
        }
};

#endif
