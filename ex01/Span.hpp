#ifndef SPAN_HPP
#define SPAN_HPP

#include <algorithm>
#include <deque>
#include <exception>
#include <iterator>
#include <vector>

class Span
{
private:
	unsigned int _capacity;
	std::vector<int> _numbers;

public:
	Span(unsigned int n);
	Span(const Span& other);
	Span& operator=(const Span& other);
	~Span();

	void addNumber(int value);
	unsigned int shortestSpan() const;
	unsigned int longestSpan() const;

	template <typename InputIt>
	void addRange(InputIt first, InputIt last)
	{
		std::size_t rangeSize = static_cast<std::size_t>(std::distance(first, last));
		if (_numbers.size() + rangeSize > _capacity)
			throw SpanFullException();
		_numbers.insert(_numbers.end(), first, last);
	}

	class SpanTooSmallException : public std::exception
	{
	public:
		virtual const char* what() const throw()
		{
			return "span: at least two numbers are required";
		}
	};

	class SpanFullException : public std::exception
	{
	public:
		virtual const char* what() const throw()
		{
			return "span: container is already full";
		}
	};
};

#endif
