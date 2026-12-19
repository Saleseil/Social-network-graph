#include "Menu.h"
#include <iostream>

Menu::Menu(Graph* graph) : graph(graph) {}

Menu::~Menu() {
	delete graph;
}

void Menu::run() {

	while (true) {
		std::cout << "Options that you can choose are written below:" << std::endl;
		std::cout << std::endl;
		std::cout << "0) Create a social network graph with adding users and edges." << std::endl;
		std::cout << std::endl;
		std::cout << "1) Add a user in the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "2) Remove a user from the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "3) Add a weighted edge beetwen two users in the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "4) Remove a weighted edge from the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "5) Print all users and edges from the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "6) Print all users on the most likely path from one to another user." << std::endl;
		std::cout << std::endl;
		std::cout << "7) Print the greatest component from the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "8) Like a post." << std::endl;
		std::cout << std::endl;
		std::cout << "9) Determine the k-th most influential person in the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "10) Remove all users from the social network." << std::endl;
		std::cout << std::endl;
		std::cout << "11) Quit the application." << std::endl;
		std::cout << std::endl;
		std::cout << "Before you start, you have to insert users from a text file." << std::endl;
		std::cout << std::endl;
		std::cout << "With the serial number, enter which option from the menu you want to execute in the format '[SEQUENTIAL NUMBER])'"; 
		std::cin >> input;

		if (input.back() != ')') {
			std::cout << "Incorrect input format, try again!" << std::endl;
			continue;
		}

		input.pop_back();
		bool isDigit = true;
		for (int i = 0; i < input.length(); i++) {
			if (!std::isdigit(input[i])) {
				isDigit = false;
				break;
			}
		}
		if (!isDigit) {
			std::cout << "Incorrect input, try again! " << std::endl;
			continue;
		}
		int number = std::stoi(input);
		if (number > 11) {
			std::cout << "The option number must be beetwen 0 and 11, try again!" << std::endl;
			continue;
		}
		if (input == "11") break;
		if (input != "0") {
			if (!graph->isExist()) {
				std::cout << "The users don't exist in the social network." << std::endl;
				continue;
			}
		}
		execute(input);
	}
}

void Menu::execute(std::string input) {
	int n = std::stoi(input);
	std::string line;
	std::string firstUser;
	std::string secondUser;
	int number = 0;
	int len = graph->getNumUsers();
	switch (n)
	{
	case 0:
		if (graph->isExist()) {
			std::cout << "The social network already exists!" << std::endl;
			std::cout << std::endl;
			break;
		}
		while (true) {
			std::cout << "File name: ";
			std::cin >> line;
			graph->readFromFile(line);
			if (graph->isExist()) break;
		}
		break;
	case 1:
		std::cout << "Enter the user name who you want to insert: ";
		std::cin >> line;
		graph->addUser(line);
		break;
	case 2:
		std::cout << "Enter the user name who you want to remove: ";
		std::cin >> line;
		graph->removeUser(line);
		break;
	case 3:
		std::cout << "Enter a weight that you want to insert between two users in a format 'USER1 USER2 WEIGHT': " << std::endl;
		double edge;
		std::cin >> firstUser >> secondUser >> edge;
		graph->addEdge(firstUser, secondUser, edge);
		break;
	case 4:
		std::cout << "Write the two users between you want to remove the edge: ";
		std::cin >> firstUser >> secondUser;
		graph->removeEdge(firstUser, secondUser);
		break;
	case 5:
		std::cout << "Social network view: " << std::endl;
		graph->printGraph();
		break;
	case 6:
		std::cout << "Enter the two users in a format Navedite imena korisnika u formatu 'USER1 USER2': ";
		std::cin >> firstUser >> secondUser;
		graph->findMostDistance(firstUser, secondUser);
		break;
	case 7:
		graph->findMaxComponent();
		break;
	case 8:
		std::cout << "Enter the user you want to use to like the post: ";
		std::cin >> firstUser;
		std::cout << "Enter the user which post you want to like: ";
		std::cin >> secondUser;
		graph->likePost(firstUser, secondUser);
		break;
	case 9:
		std::cout << "Enter the serial number: ";
		std::cin >> number;
		if (number <= 0 || number > len) {
			std::cout << "Incorrect serial number!" << std::endl;
			return;
		}
		graph->findMostUser(number);
		break;
	case 10:
		graph->deleteGraphFromMemory();
		if (!graph->isExist()) std::cout << "The social network has been successfully removed!" << std::endl;
	}
}