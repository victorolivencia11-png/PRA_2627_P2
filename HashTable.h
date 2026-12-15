#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <ostream>
#include <stdexcept>
#include "Dict.h"
#include "TableEntry.h"
#include "../../practica1/pract1a/ListLinked.h"

template <typename V>
class HashTable: public Dict<V> {

    private:
		int n;
		int max;
		ListLinked<TableEntry<V>>* table;
		int h(std::string key){
			int s=0;
			for(int i=0; i<(int)key.size()-1;i++){
				s+=(int)key[i];
				s=s%max;
			}
			return s;
		}
	public:

	int entries() override{
		return n;
	}

	V remove(std::string key) override{
		int pos=h(key);
		int pos2=table[pos].search(TableEntry<V>(key));
		if(pos2==-1){
			throw std::out_of_range("No se encontro la clave");
		}
		V value=table[pos][pos2].value;
		table[pos].remove(pos2);
		n--;
		return value;
	}

	V search(std::string key) override{
		int pos=h(key);
		int pos2=table[pos].search(TableEntry<V>(key));
		if(pos2==-1){
			throw std::out_of_range("No se encontro la clave");
		}
		return table[pos][pos2].value;
	}

	void insert(std::string key, V value) override{
		int pos=h(key);
		if(table[pos].search(TableEntry<V>(key))!=-1){
			throw std::out_of_range("La clave ya existe");
		}
		table[pos].append(TableEntry<V>(key,value));
		n++;
	}


	
    HashTable(int size){
			table=new ListLinked<TableEntry<V>>[size];
			max=size;
			n=0;
		}

	~HashTable(){
		delete[] table;
	}

	int capacity(){
		return max;
	}

	V operator[](std::string key){
		return search(key);
	}

	friend std::ostream& operator<<(std::ostream &out, const HashTable<V> &th){
		
		out<<"HashTable: [entries: "<<th.n<<"], [capacity: "<<th.max<<"]"<<std::endl;
		for(int i=0;i<th.max;i++){
			out<<"Cubeta "<<i<<":    "<< std::endl <<"List:    "<<th.table[i]<<std::endl<<std::endl;
		}
		return out;
	}

};

#endif
