#ifndef MENU_H
#define MENU_H
#include "../Network graph/Graph.h"

//  Represents a main menu that the user can interact with.
class Menu {
public:

	//  Creates the menu object.
	Menu(Graph* graph);

	//  Destroys the menu.
	~Menu();

	//  Shows the menu options.
	void run();
	
	//  Executes the selected option from menu.
	void execute(std::string input);

private:

	//  Represents input string from user.
	std::string input;

	//  Represents a graph that will be created.
	Graph* graph;
	
};

#endif 




