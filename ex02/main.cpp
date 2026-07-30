#include "Base.hpp"
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
#include "Func.hpp"
#include <cstdlib>
#include <iostream>
#include <ctime>

int	main()
{
	std::srand(static_cast<unsigned int>(std::time(NULL)));

	Base*	a = generate();

	identify(a);
	identify(*a);
}
