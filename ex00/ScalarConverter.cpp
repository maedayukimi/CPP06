#include "ScalarConverter.hpp"

ScalarConverter::ScalarConverter()
{
}

ScalarConverter::~ScalarConverter()
{
}

ScalarConverter::ScalarConverter(const ScalarConverter& other)
{
	(void)other;
}

ScalarConverter&	ScalarConverter::operator=(const ScalarConverter& other)
{
	(void)other;
	return (*this);
}

bool			ScalarConverter::pseudoCheck(const std::string& literal)
{
	std::string	pseudos[6];
	int		n;

	pseudos[0] = "-inff";
	pseudos[1] = "-inf";
	pseudos[2] = "+inff";
	pseudos[3] = "+inf";
	pseudos[4] = "nanf";
	pseudos[5] = "nan";

	n = 0;
	while (n < 6)
	{
		if (literal == pseudos[n])
			break ;
		n++;
	}
	switch (n)
	{
		case 0:
		case 1:
			std::cout << "char: impossible\n";
			std::cout << "int: impossible\n";
			std::cout << "float: -inff\n";
			std::cout << "double: -inf\n";
			return (1);
		case 2:
		case 3:
			std::cout << "char: impossible\n";
			std::cout << "int: impossible\n";
			std::cout << "float: +inff\n";
			std::cout << "double: +inf\n";
			return (1);
		case 4:
		case 5:
			std::cout << "char: impossible\n";
			std::cout << "int: impossible\n";
			std::cout << "float: nanf\n";
			std::cout << "double: nan\n";
			return (1);
		default:
			return (0);
	}
}

bool			ScalarConverter::validCheck(const std::string& literal, double& out)
{
	int	i = 0;
	bool	hasF = 0;
	int	dots = 0;

	if (literal[i] == '+' || literal[i] == '-')
		i++;

	while (literal[i])
	{
		if (literal[i] == '+' || literal[i] == '-')
			return (1);
		if (literal[i] == 'f')
		{
			if (literal[i + 1] != '\0')
				return (1);
			hasF = true;
		}
		if (literal[i] == '.')
			dots++;
		i++;
	}

	if (dots > 1)
		return (1);
	if (hasF && dots != 1)
		return (1);

	std::string target = literal;
	if (hasF)
		target.erase(target.size() - 1);

	char	*end;
	errno = 0;
	out = strtod(target.c_str(), &end);

	if (end == target.c_str() || *end != '\0')
		return (1);
	if (errno == ERANGE)
		return (1);
	return (0);
}

std::string	trimZero(std::string s)
{
	if (s.find('.') == std::string::npos)
		return (s + ".0");

	size_t last = s.find_last_not_of('0');
	s.erase(last + 1);
	
	if (s[s.size() - 1] == '.')
	s += "0";

	return (s);
}

void			ScalarConverter::convert(const std::string& literal)
{
	double	value = 0;

	if (pseudoCheck(literal))
		return ;

	if (literal.size() == 1 && !isdigit(static_cast<unsigned char>(literal[0])))
	{
		if (isprint(static_cast<unsigned char>(literal[0])))
			std::cout << "char: " << static_cast<char>(literal[0]) << std::endl;
		else
			std::cout << "char: Non displayable\n";
		std::cout << "int: " << static_cast<int>(literal[0]) << std::endl;

		std::ostringstream	ossF;
		ossF << static_cast<float>(literal[0]);
		std::string sF = trimZero(ossF.str());
		std::cout << "float: " << sF << "f" << std::endl;

		std::ostringstream	ossD;
		ossD << static_cast<double>(literal[0]);
		std::string sD = trimZero(ossD.str());
		std::cout << "double: " << sD << std::endl;
		return ;
	}

	if (ScalarConverter::validCheck(literal, value))
	{
		std::cout << "char: impossible\n";
		std::cout << "int: impossible\n";
		std::cout << "float: impossible\n";
		std::cout << "double: impossible\n";
		return ;
	}

	bool	intOverflow = (value < INT_MIN || value > INT_MAX);
	bool	floatOverflow = (value < -FLT_MAX || value > FLT_MAX);

	if (intOverflow)
		std::cout << "char: impossible\n";
	else
	{
		int i = static_cast<int>(value);

		if (i < -128 || i > 127)
			std::cout << "char: impossible\n";
		else
		{
			char c = static_cast<char>(i);

			if (isprint(static_cast<unsigned char>(c)))
				std::cout << "char: " << c << std::endl;
			else
				std::cout << "char: Non displayable\n";
		}
	}

	if (intOverflow)
		std::cout << "int: impossible\n";
	else
		std::cout << "int: " << static_cast<int>(value) << std::endl;

	if (floatOverflow)
		std::cout << "float: impossible\n";
	else
	{
		std::ostringstream	ossF;
		ossF << std::fixed << std::setprecision(6) << static_cast<float>(value);
		std::string sF = trimZero(ossF.str());
		std::cout << "float: " << sF << "f" << std::endl;
	}

	std::ostringstream	ossD;
	ossD << std::fixed << std::setprecision(6) << value;
	std::string sD = trimZero(ossD.str());
	std::cout << "double: " << sD << std::endl;
	return ;
}
