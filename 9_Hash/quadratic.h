/*
*  autor: Marco Hdz
*  fecha: Noviembre 2026
*  programa: quadratic.h
*/
#ifndef QUADRATIC_H
#define QUADRATIC_H

#include <string>
#include <sstream>

using namespace std;

template <class Key, class Value>
class Quadratic {
private:
    unsigned int (*func) (const Key);
    unsigned int size;
    unsigned int count;

    Key *keys;
    Key valIn;
    Value *values;

    long indOf(const Key) const;

public:
    Quadratic(unsigned int, Key, unsigned int (*f) (const Key));
    ~Quadratic();
    bool full();
    bool put(Key, Value);
    Value get(const Key);
    void clear();
    string toString() const;
};

template <class Key, class Value>
Quadratic<Key, Value>::Quadratic(unsigned int sze, Key init, unsigned int (*f) (const Key)) {
    size = sze;
    keys = new Key[size];
    valIn = init;

    for (unsigned int i = 0; i < size; i++) {keys[i] = init;}

    values = new Value[size];

    for (unsigned int i = 0; i < size; i++) {values[i] = 0;}

    func = f;
    count = 0;
}

template <class Key, class Value>
Quadratic<Key, Value>::~Quadratic() {
    delete [] keys;
    keys = 0;
    delete [] values;
    values  = 0;
    size = 0;
    func = 0;
    count = 0;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::full() {return (count > size);}

template <class Key, class Value>
long Quadratic<Key, Value>::indOf(const Key k) const {
    unsigned int i, start;
	unsigned int j = 0;

	start = i = func(k) % size;
	do {
		if (keys[i] == k) {
			return i;
		}
		j++;
		i = (start + j * j) % size;
	} while (j < size);
	return -1;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::put(Key k, Value v) {
    unsigned int i, start;
	unsigned int j = 0;
	long pos;

	if (full()) {
		return false;
	}
	pos = indOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}
	start = i = func(k) % size;
	do {
		if (keys[i] == valIn) {
			keys[i] = k;
			values[i] = v;
			count++;
			return true;
		}
		j++;
		i = (start + j * j) % size;
	} while (j < size);
	return false;
}

template <class Key, class Value>
Value Quadratic<Key, Value>::get(const Key k) {
	long pos;

	pos = indOf(k);
	if (pos != -1) {
		return values[pos];
	}
	return Value();
}

template <class Key, class Value>
std::string Quadratic<Key, Value>::toString() const {
	std::stringstream aux;
	for (int i = 0; i < size; i++){
			if (keys[i] != valIn){
				aux << "(" << i << " ";
			    aux << keys[i] << " : " << values[i] << ") ";
			}
	}
	return aux.str();
}

#endif