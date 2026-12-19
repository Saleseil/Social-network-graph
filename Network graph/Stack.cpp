#include "Stack.h"
#include <iostream>


Stack::Stack() : first(nullptr), len(0) {};

Stack::~Stack() {

	Element* p = nullptr;
	while (first) {
		p = first;
		first = first->next;
		delete p;
	}

}

int Stack::top() {
	if (!first) return -1;
	return first->element;
}

bool Stack::isStackEmpty() {
	return (!first) ? true : false;
}

int Stack::getLen() {
	return len;
}

int Stack::pop() {
	if (!first) {
		std::cout << "Prazan stack" << std::endl;
		return -1;
	}
	len--;
	Element* p = first;
	int num = first->element;
	first = first->next;
	delete p;
	return num;

}

void Stack::push(int number) {
	Element* tmp = new Element(number);
	len++;
	if (!first) {
		first = tmp;
		return;
	}
	tmp->next = first;
	first = tmp;
}
