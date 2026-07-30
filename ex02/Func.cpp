#include "Func.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include <iostream>
#include <exception>
#include <cstdlib>

Base*	generate(void)
{
	int	r = std::rand() % 3;

	if (r == 0)
		return (new A());
	else if (r == 1)
		return (new B());
	else
		return (new C());
}

void	identify(Base* p)
{
	if (dynamic_cast<A*>(p))
		std::cout << "A\n";
	else if (dynamic_cast<B*>(p))
		std::cout << "B\n";
	else if (dynamic_cast<C*>(p))
		std::cout << "C\n";
	else
		std::cout <<"Error\n";
}

void	identify(Base& p)
{
	try
	{
		A& a = dynamic_cast<A&>(p);
		(void)a;
		std::cout << "A\n";
		return ;
	}
	catch (std::exception& e)
	{
	}

	try
	{
		B& b = dynamic_cast<B&>(p);
		(void)b;
		std::cout << "B\n";
		return ;
	}
	catch (std::exception& e)
	{
	}

	try
	{
		C& c = dynamic_cast<C&>(p);
		(void)c;
		std::cout << "C\n";
		return ;
	}
	catch (std::exception& e)
	{
	}
	std::cout << "Error\n";
}
