#include "../inc/RPN.hpp"


int main(int argc, char **argv)
{
	if (argc != 2)
		return 0;
	try
	{
		RPN a;
		a.check_error(argv[1]);
	}
	catch (std::exception &e)
	{
		std::cout << e.what();
	}
}
