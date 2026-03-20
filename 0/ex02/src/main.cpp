#include "../inc/PmergeMe.hpp"

int main(int argc, char **argv)
{
	if(argc != 1)
	{
		std::string s(argv[1]);
		PmergeMe a;
		a.CheckVal(argv);
		return 0;
	}
	std::cout << "error wrong nb of argument\n";
	return 0;
}
