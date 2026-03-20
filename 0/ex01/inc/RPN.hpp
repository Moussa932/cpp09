#ifndef RPN_CLASS_HPP
#define RPN_CLASS_HPP

#include "iostream"
#include "string"
#include "stack"
#include "sstream"
#include "list"
#include "cstdlib"

class RPN
{
	private :
		std::list<int> _container;
		double _a;
		double _b;
	public :
		RPN();
		~RPN();
		RPN &operator=(const RPN &src);
		RPN(const RPN &cpy);
		bool isoperator(const char c);
		double operation(const char c, const double a, const double b);
		bool check_error(const std::string s);
		void exec(std::string s);
	class DivZero : public std::exception
	{
		public :
		virtual const char *what() const throw() {return "Error division by 0\n";}
	};
	class NoOperator : public std::exception
	{
		public :
			virtual const char *what() const throw() {return "No opperator found\n";}
	};
			
}
;

#endif
