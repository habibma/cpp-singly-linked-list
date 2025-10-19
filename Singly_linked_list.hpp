
/* 
	The class Node can make instances which are theorically members of a list; a reing in the chain we will make using List class.
	In this context, The linked list is the only code that uses the Node directly; Then, we keep its keeping members (components) public for simplicity.
	For now, I don't use template class and assume that each node stores an integer data.
*/

class Node
{
	public:
		Node(int val);
		int	value;
		Node* next;
};


/* ----------

	One of the core ideas of Object-Oriented Programming (OOP) is encapsulation — keeping data (head, tail) private, and blocking access through other functions are foreigners for the List class
*/
class List
{
	private:
		Node	*head; // a pointer to the first element of the list
		Node	*tail; // a pointer to the last element of the list
		int		list_size; // size keeper

	public:
		List();
		~List();
		void	push_front(int value);
		void	push_back(int value);
		int		at(int index) const; 
		void	insert_at(int index, int value);
		int		pop_front();
		int		pop_back();
		void	remove_at(int index);
		int		size() const;
};

// 	An empty list:
//	
// 	 Node*
// 	+------+
// 	| head |-->nullptr
// 	+------+
//	
// 	 Node*
// 	+------+
// 	| tail |-->nullptr
// 	+------+
//	
//	
// 	A list with two elements:
//	
// 	 Node*      Node         Node
// 	+------+   +-----+      +-----+
// 	| head |-->|value|  +-->|value|
// 	+------+   +-----+  |   +-----+
// 	           |next |--+   |next |-->nullptr
// 	           +-----+      +-----+
// 	                          ^
// 	+------+                  |
// 	| tail |------------------+
// 	+------+