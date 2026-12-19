#include "Network graph/Graph.h"
#include "Menu/Menu.h"
#include <iostream>

//  Entry point.
int main() {
	Menu* console = new Menu(new Graph());
	console->run();
	delete console;
	return 0;
}