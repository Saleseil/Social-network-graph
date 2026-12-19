#include "Graph.h"
#include "Stack.h"
#include <fstream>
#include <iostream>


User::User(std::string name, int index) : name(name), index(index), next(nullptr) {}

std::string User::getName() {
	return this->name;
}

int User::getIndex() { return index; }

void User::setIndex(int index) { this->index = index; }

void User::setNext(User* next) { this->next = next; }

User* User::getNext() { return this->next; }

Graph::Graph() : components(nullptr), FloydMatrix(nullptr), FloydPath(nullptr), lencomponents(0), numUsers(0), numEdge(0), tail(nullptr), head(nullptr), matrixGrapf(nullptr), transponMatrix(nullptr), WGraph(nullptr) {}

bool Graph::isExist() {
	return head == nullptr ? false : true;
}

int** Graph::allocateMatrixGrapf(int vel) {
	int** p;
	p = new int * [vel];
	for (int i = 0; i < vel; i++) {
		p[i] = new int[vel];
	}
	return p;
}

double** Graph::allocateMatrixW(int vel) {
	double** p;
	p = new double * [vel];
	for (int i = 0; i < vel; i++) {
		p[i] = new double[vel];
	}
	return p;
}

void Graph::deallocateMatrixGrapf(int** matrix) {
	if (matrix == matrixGrapf) matrixGrapf = nullptr;
	if (!matrix) return;
	for (int i = 0; i < numUsers; i++) {
		delete[] matrix[i];
	}
	delete[] matrix;
}

void Graph::deallocateMatrixW(double** matrix) {
	if (matrix == WGraph) WGraph = nullptr;
	if (!matrix) return;
	for (int i = 0; i < numUsers; i++) {
		delete[] matrix[i];
	}
	delete[] matrix;
}

Graph::~Graph() {
	deleteGraphFromMemory();
}

int Graph::getNumUsers() {
	return numUsers;
}

int Graph::getNumEdge() {
	return numEdge;
}

bool Graph::isReach(int i, int j) {
	int* d = new int[numUsers]();
	int* visit = new int[numUsers]();
	for (int l = 0; l < numUsers; l++) {
		d[l] = matrixGrapf[i][l];
	}
	d[i] = 1;
	visit[i] = 1;
	int curr = 0;
	int check = 0;
	for (int k = 0; k < numUsers-1; k++) {
		curr = -1;
		for (int l = 0; l < numUsers; l++) {
			if (!visit[l] && d[l]) {
				visit[l] = 1;
				curr = l;
				break;
			}
		}
		if (curr == j) break;
		if (curr != -1) {
			for (int l = 0; l < numUsers; l++) {
				d[l] = d[l] | matrixGrapf[curr][l];
			}
		}
	}
	check = d[j];
	delete[] d;
	delete[] visit;
	return check ? true : false;
}

void Graph::addEdgeFromFile(std::string line) {
	std::string* names = split(line, 3);
	std::string firstUser = names[0];
	std::string secondUser = names[1];
	double n = std::stof(names[2]);
	delete[] names;
	int p = 0;
	int q = 0;
	User* user = head;
	while (user != nullptr) {
		if (firstUser == user->getName()) {
			p = user->getIndex();
		}
		if (secondUser == user->getName()) {
			q = user->getIndex();
		}
		if (p != 0 && q != 0) {
			break;
		}
		user = user->getNext();
	}
	matrixGrapf[p][q] = 1;
	WGraph[p][q] = n;
}

void Graph::initMatrix(int numUsers) {
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			matrixGrapf[i][j] = 0;
			WGraph[i][j] = -1.0;
		}
	}
}

std::string* Graph::split(std::string line, int n) {
	std::string* p = new std::string[n];
	std::string* users = p;
	int strlen = line.length();
	int beginstr = 0;
	int lenstr = 0;
	for (int i = 0; i < strlen+1; i++) {
		if (line[i] == ' ' || line[i] == '\0') {
			std::string podstr = line.substr(beginstr, lenstr);
			*p = podstr;
			p++;
			lenstr = 0;
			beginstr = i + 1;
		}
		else {
			lenstr++;
		}
	}
	return users;
}


void Graph::createUser(std::string username, int index) {
	User* curr = new User(username, index);
	if (!head) {
		head = curr;
		tail = curr;
		return;
	}
	tail->setNext(curr);
	tail = curr;
}

void Graph::addUsersFromFile(int numUsers, std::string line) {
	std::string* Users = split(line, numUsers);
	for (int i = 0; i < numUsers; i++) {
		createUser(Users[i], i);
	}
	delete[] Users;
}

void Graph::readFromFile(std::string filename) {
	int incrementer = 0;
	std::ifstream FILE(filename);
	if (!FILE.is_open()) {
		std::cout << "Error reading from file, try again!" << std::endl;
		std::cout << std::endl;
		return;
	}
	std::string line;
	while (std::getline(FILE, line)) {
		if (incrementer == 0) {
			this->numUsers = std::stoi(line);
			matrixGrapf = allocateMatrixGrapf(numUsers);
			WGraph = allocateMatrixW(numUsers);
			initMatrix(numUsers);
			incrementer++;
			continue;
		}
		if (incrementer == 1) {
			this->numEdge = std::stoi(line);
			incrementer++;
			continue;
		}
		if (incrementer == 2) {
			this->addUsersFromFile(numUsers, line);
			incrementer++;
			continue;
		}
		addEdgeFromFile(line);
	}
	FILE.close();
	std::cout << "The socal network has been successfully created!" << std::endl;
}

void Graph::printGraph() {
	if (!head) {
		return;
	}
	std::cout << "Users: ";
	User* p = head;
	User* first = nullptr;
	User* second = nullptr;
	while (p != nullptr) {
		std::cout << p->getName() << " ";
		p = p->getNext();
	}
	std::cout << std::endl;
	
	for (int i = 0; i < numUsers; i++)
	{
		for (int j = 0; j < numUsers; j++) {
			if (matrixGrapf[i][j] == 1) {
				p = head;
				while (p != nullptr) {
					if (i == p->getIndex()) {
						first = p;
					}
					if (j == p->getIndex()) {
						second = p;
					}
					p = p->getNext();
				}
				if (!first || !second) {
					std::cout << "Error with print graph!" << std::endl;
					return;
				}
				std::cout << first->getName() << " -> " << second->getName() << ": " << WGraph[i][j] << std::endl;
				std::cout << "-----------------------------------------------" << std::endl;
			}
 		}
	}
}

void Graph::addUser(std::string username) {
	User* curr = head;
	while (curr != nullptr) {
		if (username == curr->getName()) {
			std::cout << "The user already exists!" << std::endl;
			return;
		}
		curr = curr->getNext();
	}
	createUser(username, numUsers);
	int** m1 = allocateMatrixGrapf(numUsers + 1);
	double** w1 = allocateMatrixW(numUsers + 1);
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			m1[i][j] = matrixGrapf[i][j];
			w1[i][j] = WGraph[i][j];
		}
	}
	for (int i = 0; i < numUsers; i++) {
		m1[i][numUsers] = 0;
		w1[i][numUsers] = -1.0;
	}
	for (int j = 0; j < numUsers + 1; j++) {
		m1[numUsers][j] = 0;
		w1[numUsers][j] = -1.0;
	}
	int** p = matrixGrapf;
	double** q = WGraph;
	deallocateMatrixGrapf(p);
	deallocateMatrixW(q);
	matrixGrapf = m1;
	WGraph = w1;
	numUsers++;
	std::cout << "The user has been successfully added to the network." << std::endl;
}

void Graph::addEdge(std::string userone, std::string usertwo, double connection) {
	if (connection > 1 || connection < 0) {
		std::cout << "Incorrect edge!" << std::endl;
		return;
	}
	int row = -1;
	int col = -1;
	User* curr = head;
	while (curr != nullptr) {
		if (userone == curr->getName()) {
			row = curr->getIndex();
		}
		if (usertwo == curr->getName()) {
			col = curr->getIndex();
		}
		if (row != -1 && col != -1) {
			break;
		}
		curr = curr->getNext();
	}
	if (row == -1) {
		std::cout << "User " << userone << " doesn't exists!" << std::endl;
		return;
	}
	if (col == -1) {
		std::cout << "User " << usertwo << " doesn't exists!" << std::endl;
		return;
	}
	if (matrixGrapf[row][col] == 1) {
		std::cout << "This edge between " << userone << " and " << usertwo << " already exists!" << std::endl;
		return;
	}
	matrixGrapf[row][col] = 1;
	WGraph[row][col] = connection;
	numEdge++;
	std::cout << "The edge has been successfully added to the network!" << std::endl;
}

void Graph::removeEdge(std::string userone, std::string usertwo) {
	int row = -1;
	int col = -1;
	User* curr = head;
	while (curr != nullptr) {
		if (userone == curr->getName()) {
			row = curr->getIndex();
		}
		if (usertwo == curr->getName()) {
			col = curr->getIndex();
		}
		if (row != -1 && col != -1) {
			break;
		}
		curr = curr->getNext();
	}
	if (row == -1) {
		std::cout << "User " << userone << " doesn't exists!" << std::endl;
		return;
	}
	if (col == -1) {
		std::cout << "User " << usertwo << " doesn't exists!" << std::endl;
		return;
	}
	if (matrixGrapf[row][col] == 0) {
		std::cout << "Incorrect edge between " << userone << " and " << usertwo << "." << std::endl;
		return;
	}
	matrixGrapf[row][col] = 0;
	WGraph[row][col] = -1.0;
	numEdge--;
	std::cout << "The edge has been successfully removed!" << std::endl;
}

void Graph::removeUser(std::string username) {
	int n = 0;
	int index = 0;
	User* p = head;
	User* q = nullptr;
	while (p != nullptr) {
		if (username == p->getName()) {
			if (!q) {
				head = p->getNext();
				delete p;
				break;
			}
			if (p->getNext() == nullptr) {
				tail = q;
			}
			q->setNext(p->getNext());
			delete p;
			break;
		}
		q = p;
		p = p->getNext();
		index++;
	}
	
	if (!p) {
		std::cout << "The user doesn't exists!" << std::endl;
		return;
	}
	p = head;
	while (p != nullptr) {
		if (n >= index) {
			p->setIndex(p->getIndex()-1);
		}
		n++;
		p = p->getNext();
	}
	int** m1 = allocateMatrixGrapf(numUsers - 1);
	double** w1 = allocateMatrixW(numUsers - 1);
	m1 = intReplaces(m1, matrixGrapf, index, numUsers);
	w1 = doubleReplaces(w1, WGraph, index, numUsers);
	int** m2 = matrixGrapf;
	double** w2 = WGraph;
	deallocateMatrixW(w2);
	deallocateMatrixGrapf(m2);
	matrixGrapf = m1;
	WGraph = w1;
	numUsers--;

	numEdge = 0;
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			if (matrixGrapf[i][j] == 1) numEdge++;
		}
	}
	std::cout << "The user has been successfully removed from the network!" << std::endl;
}

int** Graph::intReplaces(int** m1, int** m2, int index, int n) {
	int p = 0;
	int q = 0;
	for (int i = 0; i < n; i++) {
		if (i == index) continue;
		q = 0;
		for (int j = 0; j < n; j++) {
			if (j == index) continue;
			m1[p][q] = m2[i][j];
			q++;
		}
		p++;
	}
	return m1;
}

double** Graph::doubleReplaces(double** m1, double** m2, int index, int n) {
	int p = 0;
	int q = 0;
	for (int i = 0; i < n; i++) {
		if (i == index) continue;
		q = 0;
		for (int j = 0; j < n; j++) {
			if (j == index) continue;
			m1[p][q] = m2[i][j];
			q++;
		}
		p++;
	}
	return m1;
}

void Graph::createFloydMatrix(double** matrix) {
	FloydMatrix = allocateMatrixW(numUsers);
	FloydPath = allocateMatrixGrapf(numUsers);
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			if (i == j) {
				FloydMatrix[i][j] = -2.0;
				continue;
			}
			FloydMatrix[i][j] = matrix[i][j];
		}
	}
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			if (i == j || matrix[i][j] == -1.0) {
				FloydPath[i][j] = -1;
			}
			if (i != j && matrix[i][j] != -1.0) {
				FloydPath[i][j] = i;
			}
		}
	}
	
	for (int k = 0; k < numUsers; k++) {
		for (int i = 0; i < numUsers; i++) {
			for (int j = 0; j < numUsers; j++) {
				if (FloydMatrix[i][j] != -2.0 && FloydMatrix[i][k] != -1.0 && FloydMatrix[k][j] != -1.0) {
					if (FloydMatrix[i][j] < FloydMatrix[i][k] * FloydMatrix[k][j]) {
						FloydMatrix[i][j] = FloydMatrix[i][k] * FloydMatrix[k][j];
						FloydPath[i][j] = FloydPath[k][j];
					}
				}
			}
		}
	}
}

void Graph::findMostDistance(std::string userone, std::string usertwo) {
	int *paths = nullptr;
	int i = -1;
	int j = -1;
	User* begin = nullptr;
	User* end = nullptr;
	User* curr = head;
	while (curr != nullptr) {
		if (userone == curr->getName()) {
			i = curr->getIndex();
			begin = curr;
		}
		if (usertwo == curr->getName()) {
			j = curr->getIndex();
			end = curr;
		}
		curr = curr->getNext();
		if (i != -1 && j != -1) break;
	}
	if (!begin) {
		std::cout << "The user " << userone << " doesn't exists!" << std::endl;
		return;
	}
	if (!end) {
		std::cout << "The user " << usertwo << " doesn't exists!" << std::endl;
		return;
	}

	createFloydMatrix(WGraph);
	paths = FloydPath[i];
	if (!paths) {
		deallocateMatrixGrapf(FloydPath);
		deallocateMatrixW(FloydMatrix);
		return;
	}

	printMostDistance(i, j, paths);

	deallocateMatrixGrapf(FloydPath);
	deallocateMatrixW(FloydMatrix);

}
void Graph::printMostDistance(int begin, int end, int* paths) {
	Stack* S = new Stack();
	int vel = 0;
	int pom = end;
	S->push(end);
	
	while (true) {
		if (pom == begin) break;
		int col = paths[pom];
		if (col == -1) {
			std::cout << "There is no path between these nodes!" << std::endl;
			delete S;
			return;
		}
		S->push(col);
		pom = col;
		
	}
	while(!S->isStackEmpty()) {
		vel = S->pop();
		User* p = head;
		if (S->isStackEmpty()) {
			while (p != nullptr) {
				if (p->getIndex() == vel) {
					std::cout << p->getName() << std::endl;
				}
				p = p->getNext();
			}
		}
		else {
			while (p != nullptr) {
				if (p->getIndex() == vel) {
					std::cout << p->getName() << " - " << WGraph[vel][S->top()] << " -> ";
					break;
				}
				p = p->getNext();
			}
		}
	}
	delete S;
}
void Graph::updateVisit(int* visit, int index) {
	visit[index] = 1;
}
bool Graph::isNodeVisit(int node, int* visit) {
	return visit[node] == 1 ? true : false;
}


void Graph::findMaxComponent() {
	int lenstack = 0;
	int* stack = new int[numUsers+1]();
	int* visit = new int[numUsers]();

	User* p = head;
	while (p != nullptr) {
		if (!isNodeVisit(p->getIndex(), visit)) {
			lenstack = DFS(p->getIndex(), stack, lenstack, visit, matrixGrapf);
		}
		p = p->getNext();
	}

	transponMatrix = allocateMatrixGrapf(numUsers);
	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			transponMatrix[i][j] = matrixGrapf[j][i];
		}
	}

	for (int i = 0; i < numUsers; i++) {
		visit[i] = 0;
	}
	components = new int * [numUsers]();
	int lencomponent = 0;
	lencomponents = 0;
	int node = 0;
	int j = lenstack-1;
	while (j>0) {
		lencomponent = 0;
		node = stack[j];
		j--;
		if (!isNodeVisit(node, visit)) {
			int* component = new int[numUsers]();
			lencomponent = DFS(node, component, lencomponent, visit, transponMatrix);
			for (int i = lencomponent; i < numUsers; i++) component[i]--;
			addComponent(component, lencomponent);
		}
	}
	int max = -1;
	int index = 0;
	int curr = 0;
	
	for (int i = 0; i < lencomponents; i++) {
		curr = 0;
		for (int j = 0; j < numUsers; j++) {
			if (components[i][j] == -1) {
				break;
			}
			curr++;
		}
		index = max > curr ? index : i;
		max = max > curr ? max : curr;
	}

	for (int i = 0; i < max; i++) {
		p = head;
		while (p != nullptr) {
			if (p->getIndex() == components[index][i]) {
				std::cout << p->getName() << " ";
			}
			p = p->getNext();
		}
	}
	std::cout << std::endl;

	lencomponents = 0;
	deallocateMatrixGrapf(transponMatrix);
	deallocateMatrixGrapf(components);
	delete[] visit;
	delete[] stack;
}

int Graph::DFS(int start, int* SP, int lenstack, int* visit, int** matrix) {
	Stack* S_nodes = new Stack(); 
	Stack* S_phase = new Stack();   

	S_nodes->push(start);
	S_phase->push(0);

	while (!S_nodes->isStackEmpty()) {
		int node = S_nodes->pop();
		int phase = S_phase->pop();

		if (phase == 0) {
			if (!isNodeVisit(node, visit)) {
				updateVisit(visit, node);

				S_nodes->push(node);
				S_phase->push(1);

				for (int i = numUsers - 1; i >= 0; i--) {
					if (matrix[node][i] == 1 && !isNodeVisit(i, visit)) {
						S_nodes->push(i);
						S_phase->push(0);
					}
				}
			}
		}
		else {
			if (lenstack < numUsers) {
				SP[lenstack] = node;
				lenstack++;
			}
		}
	}
	delete S_nodes;
	delete S_phase;
	return lenstack;
}


void Graph::addComponent(int* component, int lencomponent){
	components[lencomponents] = component;
	lencomponents++;
}

void Graph::likePost(std::string userone, std::string usertwo) {
	int i = -1;
	int j = -1;
	User* p = head;
	while (p != nullptr) {
		if (userone == p->getName()) {
			i = p->getIndex();
		}
		if (usertwo == p->getName()) {
			j = p->getIndex();
		}
		p = p->getNext();
	}
	if (i == -1) {
		std::cout << "The user " << userone << " doesn't exists!" << std::endl;
		return;
	}
	if (j == -1) {
		std::cout << "The user " << usertwo << " doesn't exists!" << std::endl;
		return;
	}

	if (!isReach(i,j)) {
		std::cout << "The post from user " << usertwo << " isn't reachable to the person " << userone << std::endl;
		return;
	}

	if (!matrixGrapf[i][j]) {
		WGraph[i][j] = 0.1;
		matrixGrapf[i][j] = 1;
	}
	else if (WGraph[i][j] + 0.1 > 1.0) WGraph[i][j] = 1.0;
	else WGraph[i][j] += 0.1;
	std::cout << "Liking post has successfully completed!" << std::endl;
}
void Graph::findMostUser(int k) {

	User* p = head;
	createFloydMatrix(WGraph);
	int user = 0;
	double* arr = new double[numUsers]();
	int* indexes = new int[numUsers]();
	double value = 0;

	for (int i = 0; i < numUsers; i++) {
		for (int j = 0; j < numUsers; j++) {
			if (FloydMatrix[j][i] == -1.0) {
				arr[i] = -1.0;
				break;
			}
			if (i != j) arr[i] += FloydMatrix[j][i];
		}
	}

	for (int i = 0; i < numUsers; i++) {
		indexes[i] = i;
	}
	
	deallocateMatrixW(FloydMatrix);
	deallocateMatrixGrapf(FloydPath);
	double tmp = 0;
	int in = 0;

	for (int i = 0; i < numUsers; i++) {
		for (int j = i+1; j < numUsers; j++) {
			if (arr[j] > arr[i]) {
				tmp = arr[i];
				arr[i] = arr[j];
				arr[j] = tmp;
				in = indexes[i];
				indexes[i] = indexes[j];
				indexes[j] = in;
			}
		}
	}
	user = indexes[k - 1];
	value = arr[k - 1];
	delete[] arr;
	delete[] indexes;
	if (value == -1.0) {
		std::cout << k << "-th person has no influence in the network." << std::endl;
		return;
	}
	while (p != nullptr) {
		if (user == p->getIndex()) {
			std::cout << p->getName() << std::endl;
			break;
		}
		p = p->getNext();
	}
}

void Graph::deleteGraphFromMemory() {
	User* p = head;
	while (head != nullptr) {
		p = head;
		head = head->getNext();
		delete p;
	}
	head = nullptr;
	deallocateMatrixGrapf(matrixGrapf);
	deallocateMatrixW(WGraph);
}