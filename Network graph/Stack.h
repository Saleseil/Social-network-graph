#ifndef STACK_H
#define STACK_H

//  Represents the integer stack.
class Stack {
public:

	typedef struct list {
		list(int el) : element(el), next(nullptr) {};
		int element;
		struct list* next;
	}Element;

	//  Creates the stack.
	Stack();

	//  Destroys the stack.
	~Stack();

	//  Returns the length of stack.
	int getLen();

	//  Push the number to the top of tha stack.
	void push(int el);

	//  Returns the top number from the stack.
	int top();

	//  Pop the number from the stack.
	int pop();

	//  Is this stack empty?
	bool isStackEmpty();

private:

	Element* first;

	int len;

};



#endif
