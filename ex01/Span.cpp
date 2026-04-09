#include "Span.hpp"

#include <limits>
#include <numeric>

Span::Span(unsigned int n) : _capacity(n)
{
	_numbers.reserve(n);
}

Span::Span(const Span& other) : _capacity(other._capacity), _numbers(other._numbers)
{
}

Span& Span::operator=(const Span& other)
{
	if (this != &other)
	{
		_capacity = other._capacity;
		_numbers = other._numbers;
	}
	return *this;
}

Span::~Span()
{
}

void Span::addNumber(int value)
{
	if (_numbers.size() >= _capacity)
		throw SpanFullException();
	_numbers.push_back(value);
}

unsigned int Span::shortestSpan() const
{
	if (_numbers.size() < 2)
		throw SpanTooSmallException();

	std::vector<int> sorted(_numbers);
	std::sort(sorted.begin(), sorted.end());

	std::vector<unsigned int> diffs(sorted.size());
	std::adjacent_difference(sorted.begin(), sorted.end(), diffs.begin());
	std::vector<unsigned int>::const_iterator minIt = std::min_element(diffs.begin() + 1, diffs.end());
	return *minIt;
}

unsigned int Span::longestSpan() const
{
	if (_numbers.size() < 2)
		throw SpanTooSmallException();

	std::vector<int>::const_iterator minIt = std::min_element(_numbers.begin(), _numbers.end());
	std::vector<int>::const_iterator maxIt = std::max_element(_numbers.begin(), _numbers.end());
	long long result = static_cast<long long>(*maxIt) - static_cast<long long>(*minIt);

	if (result < 0)
		return 0;
	if (result > static_cast<long long>(std::numeric_limits<unsigned int>::max()))
		return std::numeric_limits<unsigned int>::max();
	return static_cast<unsigned int>(result);
}
