#include "../inc/RPN.hpp"


RPN::RPN(){}

RPN::~RPN(){}

RPN &RPN::operator=(const RPN &src)
{
	if (this != &src)
		_container = src._container;
	return (*this);
}

RPN::RPN(const RPN &cpy){ *this = cpy; }

bool RPN::isoperator(const char c)
{
	if (c == '+' || c == '-' || c == '*' || c == '/')
		return (true);
	return (false);
}

double RPN::operation(const char c, const double a, const double b)
{

	if (c == '+')
		return (a + b);
	else if (c == '-')
		return (a - b);
	else if (c == '*')
		return (a * b);
	else if (c == '/')
	{
		if (b == 0)
			throw DivZero();
		return (a / b);
	}

	throw NoOperator();
	return 0;
}

bool RPN::check_error(const std::string s)
{
	if (s.empty())
	{
		std::cerr << "error empty\n";
		return false;
	}
	 if (isspace(s[0]) || isspace(s[s.size() - 1]))
	 {
		std::cerr << "error space\n";
		return false;
	 }
	
	int nbr_c = 0;
	int operator_c = 0;
	int digit_c = 0;
	int space_c = 0;
	int space_count = 0;
	for (size_t i = 0; i <= s.size() - 1; i++)
	{
		if(isspace(s[i]))
			space_count++;
		if (!isdigit(s[i]) && !isoperator(s[i]) && !isspace(s[i]) && s[i])
		{
			std::cerr << s[i]  << i << " ERROR SYNTAX\n";
			 return false;
		}
		else if (isdigit(s[i]))
		{
			nbr_c = 0;
			while (i + nbr_c  < s.size() && isdigit(s[i + nbr_c]))	
				nbr_c++;
			if (nbr_c > 1)
			{
				std::cout <<  nbr_c << " ERROR nbr greater than 10\n";
				return false;
			}
										       
			digit_c++;
		    i += nbr_c - 1;
		}
		else if(s[i] == '-' && i + 1 < s.size() && isdigit(s[i + 1]))
			continue;
		else if (isoperator(s[i]))
			operator_c++;	
		else if (isspace(s[i]))
		{
			space_c = 0;
			while (i + space_c < s.size() && isspace(s[i + space_c]))
				 space_c++;	
			if (space_c > 1)
			{
				std::cerr << "ERROR TO MUCH SPACE\n";
				return false;
			}
		    i+= space_c - 1;
		}
	}
	if (operator_c != digit_c - 1)
	{
		std::cerr <<" ERROR OPERATOR\n";
		return false;
	}
	if (space_count != digit_c + operator_c - 1)
	{
		std::cerr << "fdsasfs\n";
		return false;
	}

	exec(s);
	return (true);

}

void RPN::exec(std::string s)
{
	std::istringstream stream(s);
	std::string tmp;
	double result = 0;

	while (stream >> tmp)
	{
		if (isdigit(tmp[0]) || (tmp[0] == '-' && tmp.size() > 1 && isdigit(tmp[1])))
		{
			_container.push_back(atoi(tmp.c_str()));
		}	
		else if (isoperator(tmp[0]))
		{
			if (_container.size() >= 2)
			{
				_b = _container.back();
				_container.pop_back();
				_a = _container.back();
				_container.pop_back();
				result = operation(tmp[0], _a, _b);
				_container.push_back(result);
			}
			else
			{
				std::cout << "fsdsfdfsda\n";
				return;
			}
		}

	}
	std::cout << "final result : " << result << std::endl;
}
