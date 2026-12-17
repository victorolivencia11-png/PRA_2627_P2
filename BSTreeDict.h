#ifndef BSTREEDICT_H
#define BSTREEDICT_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "BSTree.h"
#include "TableEntry.h"

template <typename V>
class BSTreeDict: public Dict<V> {

    private:
        BSTree<TableEntry<V>>* tree;
    public:
        BSTreeDict(){
            tree = new BSTree<TableEntry<V>>();
        }

        ~BSTreeDict(){
            delete tree;    
        }

        V operator[](std::string key){
           return tree.search(key);
        }

        friend std::ostream& operator<<(std::ostream &out, const BSTreeDict<V> &bs){
            bs.print_inorder(out,bs.tree);
            return out;
        }

};

#endif