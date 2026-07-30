#ifndef SCALARCONVERTER_HPP
#define SCALARCONVERTER_HPP

#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cerrno>
#include <cstdlib>
#include <climits>
#include <cctype>
#include <limits>
#include <cfloat>

class ScalarConverter
{
	private:
		ScalarConverter();
		~ScalarConverter();
		ScalarConverter(const ScalarConverter& other);
		ScalarConverter&	operator=(const ScalarConverter& other);

	public:
		static bool		pseudoCheck(const std::string& literal);
		static bool		validCheck(const std::string& literal, double& out);
		static void		convert(const std::string& literal);
};

#endif
