#include "easyfind.hpp"

#include <deque>
#include <iostream>
#include <list>
#include <vector>

template <typename T>
void printContainer(const T& container)
{
	typename T::const_iterator it = container.begin();
	typename T::const_iterator end = container.end();

	while (it != end)
	{
		std::cout << *it;
		++it;
		if (it != end)
			std::cout << " ";
	}
	std::cout << std::endl;
}

template <typename T>
void runTest(const char* label, T& container, int value)
{
	std::cout << label << " -> searching " << value << ": ";
	try
	{
		typename T::iterator it = easyfind(container, value);
		std::cout << "found " << *it << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}

int main()
{
	std::vector<int> v;
	v.push_back(10);
	v.push_back(20);
	v.push_back(30);
	v.push_back(40);

	std::list<int> l;
	l.push_back(-3);
	l.push_back(42);
	l.push_back(7);
	l.push_back(42);

	std::deque<int> d;
	d.push_back(0);
	d.push_back(1);
	d.push_back(2);
	d.push_back(3);
	d.push_back(4);

	std::cout << "Vector: ";
	printContainer(v);
	runTest("vector", v, 30);
	runTest("vector", v, 5);

	std::cout << "\nList: ";
	printContainer(l);
	runTest("list", l, 42);
	runTest("list", l, 1000);

	std::cout << "\nDeque: ";
	printContainer(d);
	runTest("deque", d, 0);
	runTest("deque", d, -1);

	return 0;
}
