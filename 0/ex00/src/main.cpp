#include "../inc/BitcoinExchange.hpp"


int main(int argc, char **argv)
{
	if (argc != 2)
		return 0;
	try
	{
			BitcoinExchange a;
			a.containerCreation();
			a.ReadFile(argv[1]);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
}
