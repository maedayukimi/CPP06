#include "Serializer.hpp"
#include <iostream>

int	main()
{
	Data	waka;
	Data	yuya;

	waka.name = "robotsamurai";
	waka.level = 436;
	waka.rank = "Emerald3";

	uintptr_t	add = Serializer::serialize(&waka);

	std::cout << add << std::endl;

	Data*	robosamu = Serializer::deserialize(add);

	std::cout << robosamu->name << std::endl;
	std::cout << robosamu->level << std::endl;
	std::cout << robosamu->rank << std::endl;

	if (&waka == robosamu)
		std::cout << "Serialized and Deserialized successful!\n";
	else
		std::cout << "Serialized and Deserialized failed.\n";
}
