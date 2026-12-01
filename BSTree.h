#ifndef BSTREE_H
#define BSTREE_H

#include <ostream>
#include <stdexcept>
#include "BSNode.h"

template <typename T> 
class BSTree {
    private:
        //miembros privados
		int nelem;
		BSNode<T> *root;
		BSNode<T>* search(BSNode<T>* n,T e) const{
			if(n==nullptr){
				return std::runtime_error("No se encontro el elemento");
			}
			else if(n->elem==e){
				return n;
			}
			else if(n->elem>e){
				return search(n->left,e);
			}
			else{
				return search(n->right,e);
			}
		}

    public:
        // miembros públicos
		T search(T e) const{
			BSNode<T>* found = search(root, e);
		return found->elem;
		}

		T operator[](T e) const{
			return search(e);
		}

		void insert(T e){
			if(root==nullptr){
				root = new BSNode<T>(e);
			}
			else if(root->elem==e){
				return std::runtime_error("El elemento ya existe");
			}
			else if(root->elem>e){
				return insert(root->left,e);
			}
			else{
				return insert(root->right,e);
			}
		}

};

#endif
