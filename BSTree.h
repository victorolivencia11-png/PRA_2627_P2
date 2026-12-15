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

    BSNode<T>* search(BSNode<T>* n, T e) const {
        if (n == nullptr) {
            throw std::runtime_error("No se encontro el elemento");
        }
        if (n->elem == e) {
            return n;
        }
        if (n->elem > e) {
            return search(n->left, e);
        }
        return search(n->right, e);
    }

    BSNode<T>* insert(BSNode<T>* n, T e) {
        if (n == nullptr) {
            return new BSNode<T>(e);
        }
        if (n->elem == e) {
            throw std::runtime_error("El elemento ya existe");
        }
        if (n->elem > e) {
            n->left = insert(n->left, e);
        } else {
            n->right = insert(n->right, e);
        }
        return n;
    }

    T max(BSNode<T>* n) const {
        if (n == nullptr) {
            throw std::out_of_range("max: nodo nulo (subarbol vacio)");
        }
        if (n->right == nullptr) {
            return n->elem;
        }
        return max(n->right);
    }

    BSNode<T>* remove_max(BSNode<T>* n) {
        if (n == nullptr) {
            throw std::out_of_range("remove_max: nodo nulo (subarbol vacio)");
        }
        if (n->right == nullptr) {
            BSNode<T>* left_child = n->left;
            delete n;
            return left_child;
        }
        n->right = remove_max(n->right);
        return n;
    }

    BSNode<T>* remove(BSNode<T>* n, T e) {
        if (n == nullptr) {
            throw std::runtime_error("No se encontro el elemento a eliminar");
        }
        if (n->elem < e) {
            n->right = remove(n->right, e);
        } else if (n->elem > e) {
            n->left = remove(n->left, e);
        } else {
            if (n->left != nullptr && n->right != nullptr) {
                n->elem = max(n->left);
                n->left = remove_max(n->left);
            } else {
                BSNode<T>* old = n;
                n = (n->left != nullptr) ? n->left : n->right;
                delete old;
            }
        }
        return n;
    }

    void delete_cascade(BSNode<T>* n) {
        if (n == nullptr) {
            return;
        }
        delete_cascade(n->left);
        delete_cascade(n->right);
        delete n;
    }

public:
    BSTree() : nelem(0), root(nullptr) {}

    int size() const {
        return nelem;
    }

    T search(T e) const {
        BSNode<T>* found = search(root, e);
        return found->elem;
    }

    T operator[](T e) const {
        return search(e);
    }

    void insert(T e) {
        root = insert(root, e);
        nelem++;
    }

    void print_inorder(std::ostream &out, const BSNode<T>* n) const {
        if (n != nullptr) {
            print_inorder(out, n->left);
            out << n->elem;
			out << " ";
            print_inorder(out, n->right);
        }
    }

    friend std::ostream& operator<<(std::ostream &out, const BSTree<T> &bst) {
        bst.print_inorder(out, bst.root);
        return out;
    }

    void remove(T e) {
        root = remove(root, e);
        nelem--;
    }

    ~BSTree() {
        delete_cascade(root);
        root = nullptr;
        nelem = 0;
    }
};

#endif