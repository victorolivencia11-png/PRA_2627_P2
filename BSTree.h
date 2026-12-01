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
			
		}
};

#endif
