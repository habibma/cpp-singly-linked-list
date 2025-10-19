#include <iostream>
#include "Singly_linked_list.hpp"

// To print the list and check what is in the list;
void	print_list(List &list)
{
	for (int i = 0; i < list.size(); i++)
	{
    	std::cout << "list[" << i << "] == " << list.at(i) << std::endl;
	}
	std::cout << std::endl;	
}

int main()
{
	List list;

	list.push_back(1);
	list.push_back(2);
	list.push_back(3);
	list.push_back(4);

	print_list(list);
	
	list.remove_at(2);
	
	print_list(list);
	
	list.insert_at(1, 6);

	print_list(list);

	return 0;
}