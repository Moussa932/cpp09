#ifndef PMERGEME_CLASS_HPP
#define PMERGEME_CLASS_HPP

#include "deque"
#include "sstream"
#include "iomanip"
#include "string"
#include "list"
#include "vector"
#include "iostream"
#include "time.h"
#include "set"
#include "climits"
#include "cstdlib"
#include "cstdio"
#include "algorithm"

class PmergeMe
{
	private :
		std::vector<int> _vec;
		std::deque<int> _deq;
		double _deq_time;
		double _vec_time;
	public :
		PmergeMe();
		~PmergeMe();
		PmergeMe &operator=(const PmergeMe & src);
		PmergeMe(const PmergeMe &cpy);

		void CheckVal(char **argv);
		bool Check_vec();
		bool Check_deq();
		void ford_johnson_vec(std::vector<int> &vec);
		void ford_johnson_deq(std::deque<int> &deq);

		void vec_execution();
		void deq_execution();
		void print_all(char **argv) const ;
};

#endif
