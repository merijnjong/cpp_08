#include "Span.hpp"

#include <cstdlib>
#include <ctime>
#include <deque>
#include <iostream>

static void subjectExample()
{
	std::cout << "[subject example]" << std::endl;
	Span sp(5);
	sp.addNumber(6);
	sp.addNumber(3);
	sp.addNumber(17);
	sp.addNumber(9);
	sp.addNumber(11);
	std::cout << "shortest: " << sp.shortestSpan() << std::endl;
	std::cout << "longest : " << sp.longestSpan() << std::endl;
}

static void errorCases()
{
	std::cout << "\n[error cases]" << std::endl;
	try
	{
		Span tiny(1);
		tiny.addNumber(1);
		std::cout << tiny.shortestSpan() << std::endl;
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}

	try
	{
		Span full(2);
		full.addNumber(10);
		full.addNumber(20);
		full.addNumber(30);
	}
	catch (const std::exception& e)
	{
		std::cout << e.what() << std::endl;
	}
}

static void rangeTest()
{
	std::cout << "\n[range insertion with 10,000 numbers]" << std::endl;
	std::deque<int> values;
	for (int i = 0; i < 10000; ++i)
		values.push_back(std::rand());

	Span big(values.size());
	big.addRange(values.begin(), values.end());
	std::cout << "shortest: " << big.shortestSpan() << std::endl;
	std::cout << "longest : " << big.longestSpan() << std::endl;
}

int main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	subjectExample();
	errorCases();
	rangeTest();

	return 0;
}
