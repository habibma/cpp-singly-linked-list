#include "Singly_linked_list.hpp"


// Node Constructor initializes value and next belong to the node
Node::Node(int val) : value(val), next(nullptr) {}


// Linst Constructor initializes head and tails to point to NULL
List::List() : head(nullptr), tail(nullptr), list_size(0) {}

/* 
	This Function will add a value to the front of the list in 3 steps:
		1- making new node in the memory;
		2- making the node first member of the list by:
		 2-1- getting the n'next to point the node that head pointer points to;
		 3-2- changing head behavior to points the n.
	There is case that we have to manage when the list is empty; the first members is the tail of the list
*/
void	List::push_front(int value)
{
	// First we make a new node we want to add
	Node *n = new Node(value);

	// Then, we manipualte our list
	n->next = head; // n's next whoul be a copy from head
	head = n; // current head, from now in, should points to the n.

	// hande the case when we add the first member
	if (!tail)
		tail = head; // taila points to exactly what head points to

	list_size++;
}

/*
	This function adds a new node with the value is passed, to the back of the list.
	For this purpose we have two options:
	- One would be to always search for the last element and add the new element to the list.
	- Another approach is to create a new pointer in the list that will always point to the last node.
	First is a lot of work just to add a single element, Then we use the second approach.
*/

void	List::push_back(int	value)
{
	Node *n = new Node(value);

	if (!head) // if the list is empty
	{
		head = n;
		tail = n;
	}
	else
	{
		tail->next = n;
		tail = n;
	}
	list_size++;
}

/* 
	This function traverse over the list and retuns thd indexth node.
	Using const here means the function doesn't change anything in the object
*/
int		List::at(int index) const
{
	int i = 0;
	Node	*it;

	it = head; // it is pointing to the first node in commence
	// we replace n with the next node in each loop [index] times.
	while (i < index)
	{
		it = it->next;
		i++;
	}
	// After this loop we have found the node we wanted
	return (it->value);
} 

/* 
	In this functions, we want to insert a node with the value is given as an arguement, into a specific position.
	For this purpose, we traverse over the list till we stop on the node will be the previous node of new node.
	But, we have to handle 2 cases specially;
		- when the intended position is the first position; 
		- when the intended position is the last position;
	In this two case we don't need to open a slot between two nodes.
*/
void	List::insert_at(int index, int value)
{
	if (index == 0)
		push_front(value);
	else if (index == list_size)
		push_back(value);
	else 
	{
		Node *n = new Node(value);
		// To find the node we want to add the new node after that
		int		i = 0;
		Node	*it = head;
		while (i < index)
		{
			it = it->next;
			i++;
		}
		n->next = it->next;
		it->next = n;
	}
	list_size++;
}

/* 
	This function removes the first node in the list and returns the value of poped out node.
	This is a good behavior of this function to return the value of removed node because
	sometimes we need to now waht was the node we removed and we can add it to another list if
	it would be necessary.
	But there is a case we have to handle; when the list is empty;
*/
int		List::pop_front()
{
	if (!head)
		return (-1);

	int	value = head->value;

	if (head == tail)
	{	
		delete head;
		head = nullptr;
		tail = nullptr;
	}
	else
	{
		Node	*tmp = head;
		head = head->next;
		delete tmp;
	}
	list_size--;
	return value;
}

/* 
	This function sends out the last node of the list.
	For this purpsose, we should make the node before the last, the last node, and there no option than traversing.
	Same case handling like the last function.
*/

int		List::pop_back()
{
	if (!tail) // empty list
		return (-1);

	int	value = tail->value;
	
	if (head == tail) // A list with one node
	{
		delete tail;
		head = nullptr;
		tail = nullptr;
	}
	else
	{
		Node	*it = head;
		while (it->next != tail)
			it = it->next;
		delete tail;
		tail = it;
	}
	list_size--;
	return value;
}

/* 
	In this method, we delete the node placed in the indexth [index] given as ans arguement
	Cases are same as instet_at().
*/

void	List::remove_at(int index)
{
	if (index == 0)
		pop_front();
	else if (index)
		pop_back();
	else
	{
		int	i = 0;
		Node *it = head;
		while (i < index)
		{
			it = it->next;
			i++;
		}
		Node *tmp = it->next; // get the one we want to delete
		it->next = it->next->next; // remove the node in between;
		delete tmp; // delete the one we got
		list_size--;		
	}
}

/* 
	for size we have two strategies
	1- traversing and counting nodes each time a user calls the size()
	2- tracking the sized each time we add or remove a node which size() can return it as a getter function
*/

int		List::size() const
{
	return list_size;
}


/* 
	The important thing that we shall not forget is implementation of the DECONSTRUCTOR.
	In the deconstructor method, we should delete all node of the list to avoid momory leak.
*/

List::~List()
{
	Node *it = head;
	while (it)
	{
		Node *tmp = it; // keppint current node by a temporary pointer
		it = it->next; // mpving on the next node;
		delete tmp; // deleting the pointer we kept;
	}
}
