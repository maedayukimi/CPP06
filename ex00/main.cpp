#include "ScalarConverter.hpp"

int	main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cout << "ac error.\n";
		return (0);
	}
	ScalarConverter::convert(av[1]);
}
