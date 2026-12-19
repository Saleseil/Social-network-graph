#ifndef IDENTIFICATOR_H
#define IDENTIFICATOR_H
#include <string>

//  Represents a user.
class User {
public:
	
	//  Creates a user.
	User(std::string name, int index);
	
	//  Returns a name of user.
	std::string getName();
	
	//  Returns a user index.
	int getIndex();

	//  Sets a index for user.
	void setIndex(int index);

	//  Returns the next user.
	User* getNext();

	//  Sets the next user.
	void setNext(User* nextUser);

private:
	std::string name;
	int index;
	User* next;
};

//  Represents the social network graph.
class Graph {
public:
	
	//  Creates a network graph.
	Graph();
	
	//  Destroys a network graph.
	~Graph();

	//  Is this social network exists?
	bool isExist();

	//  Reading users and edges from a file.
	void readFromFile(std::string filename);

	//  Removes a user from a network graph.
	void removeUser(std::string username);

	//  Adds a user to the network graph.
 	void addUser(std::string username);

	//  Prints the all users and edges.
	void printGraph();

	//  Returns a number of users.
	int getNumUsers();

	//  Returns a number of edges.
	int getNumEdge();

	//  Removes an edge from a network graph.
	void removeEdge(std::string userone, std::string usertwo);

	//  Adds an edge to the network graph.
	void addEdge(std::string userone, std::string usertwo, double connection);

	//  Finds the most distance from one user to another user.
	void findMostDistance(std::string userone, std::string usertwo);

	//  Finds the greatest component in the network graph.
	void findMaxComponent();

	//  Likes a post.
	void likePost(std::string userone, std::string usertwo);

	//  Finds the most k-th influence user.
	void findMostUser(int k);

	//  Deletes a network graph from memory.
	void deleteGraphFromMemory();

protected:

	//  Creates a user to the netwotk graph.
	void createUser(std::string username, int index);

	//  Adds a users from a file.
	void addUsersFromFile(int numUsers, std::string line);

	//  Initializing all unnecessary represantations for a network graph.
	void initMatrix(int numUsers);
	
	//  Adds an edge from a file.
	void addEdgeFromFile(std::string line);

	//  Splita a string.
	std::string* split(std::string line, int n);

	//  Allocate the matrix for represantation of network graph.
	int** allocateMatrixGrapf(int vel);

	//  Allocate the matrix for represantation of network graph.
	double** allocateMatrixW(int vel);

	//  Deletes a certain matrix.
	void deallocateMatrixGrapf(int** matrix);

	//  Deletes a certain matrix.
	void deallocateMatrixW(double** matrix);

	//  Copies an informations from one matrix to another without specified row and column.
	int** intReplaces(int** m1, int** m2, int index, int n);

	//  Copies an informations from one matrix to another without specified row and column.
	double** doubleReplaces(double** m1, double** m2, int index, int n);

	//  Prints the most likely path recursively.
	void printMostDistance(int begin, int end, int* paths);

	//  Visits the graph from a current node.
	int DFS(int node, int* SP, int lenstack, int* visit, int** matrix);

	//  Updates the visited node.
	void updateVisit(int* visit, int index);

	//  Is this node already visited?
	bool isNodeVisit(int node, int* visit);

	//  Adds a component in a list of other components.
	void addComponent(int* component, int lencomponent);

	//  Creates a Floyd matrix.
	void createFloydMatrix(double** matrix);

	// Can a node of index 'i' reach the node of index 'j'? 
	bool isReach(int i, int j);

private:

	//  Represents a head of the list of users.
	User* head;

	//  Represents a tail of the list of users.
	User* tail;

	//  Represents a matrix represantation of network graph.
	int** matrixGrapf;

	//  Represents a transpon matrix represantation of network graph.
	int** transponMatrix;

	//  Represents a weighted matrix represantation of network graph.
	double** WGraph;

	//  Represents a matrix of paths created by Floyd algorithm.
	int** FloydPath;

	//  Represents a Floyd weighted matrix.
	double** FloydMatrix;

	//  Represents a number of users.
	int numUsers;

	//  Represents a number of edges.
	int numEdge;

	//  Represents the list of all components in a network graph.
	int** components;

	//  Represents a number of components.
	int lencomponents;


};

#endif
