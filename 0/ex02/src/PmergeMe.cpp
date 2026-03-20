#include "../inc/PmergeMe.hpp"

PmergeMe::PmergeMe(){}

PmergeMe::~PmergeMe(){}

PmergeMe &PmergeMe::operator=(const PmergeMe & src)
{
	if (this != &src)
	{
		_deq = src._deq;
		_vec = src._vec;
	}
	return (*this);
}

PmergeMe::PmergeMe(const PmergeMe &cpy){ *this = cpy; }

bool PmergeMe::Check_vec()
{
	std::vector<int>::iterator it1 = _vec.begin();
	std::vector<int>::iterator it2 = _vec.begin();
	bool sorted = true;
	
	while (it1 != _vec.end() - 1)
	{
		it2 = it1 + 1;
		if (sorted && *it1 > *it2)
			sorted = false;
		while (it2 != _vec.end())
		{
			
			if (*it1 == *it2)	
			{
				std::cout << "error same nbr\n";
				return (false);
			}
			it2++;
		}
		it1++;
	}
	if (sorted != false)	
	{
		std::cout << "erorr sequence already sorted\n";
		return (false);
	}
	return true;	
}

bool PmergeMe::Check_deq()
{
	std::deque<int>::iterator it1 = _deq.begin();
	std::deque<int>::iterator it2 = _deq.begin();
	std::deque<int>::iterator end = _deq.end();
	bool sorted = true;
	
	end--;

	while (it1 != end)
	{
		it2 = it1;
		it2++;
		if (sorted && *it1 > *it2)
			sorted = false;
		while (it2 != _deq.end())
		{
			
			if (*it1 == *it2)	
			{
				std::cout << "error same nbr\n";
				return (false);
			}
			it2++;
		}
		it1++;
	}
	if (sorted != false)	
	{
		std::cout << "erorr sequence already sorted\n";
		return (false);
	}
	return true;	
}

void PmergeMe::CheckVal(char **argv)
{
    int i = 0;
    long n;

    while (argv[++i])
    {
        std::stringstream ss(argv[i]);
        std::string token;

        while (ss >> token)
        {
            for (size_t j = 0; j < token.size(); j++)
            {
                if (!isdigit(token[j]))
                {
                    std::cout << "error: not a digit\n";
                    return;
                }
            }

            n = atol(token.c_str());
            if (n > INT_MAX || n < 0)
            {
                std::cout << "ERROR VALUE\n";
                return;
            }

            _vec.push_back(n);
            _deq.push_back(n);
        }
    }

    if (!Check_vec())
        return;
    if (!Check_deq())
        return;

    vec_execution();
    deq_execution();
    print_all(argv);
}

template<typename T>
static T jacobsthal_sequence(int n)
{
    T seq;

    seq.push_back(0);
    seq.push_back(1);

    while (seq.back() < n)
        seq.push_back(seq[seq.size()-1] + 2 * seq[seq.size()-2]);

    return seq;
}

template<typename T>
T ford_johnson_insert(T &big, T &small, bool &is_odd, int &end)
{

	T jac = jacobsthal_sequence<T>(small.size());
	std::vector<bool> inserted(small.size(), false);
	big.insert(big.begin(), small[0]);
	inserted[0] = true;

	for (size_t j = 1; j < jac.size(); j++)
	{
		int idx = jac[j] - 1;
		for (int k = idx; k >= 0; k--)
		{
			if (inserted[k])
				break;
			if (k < (int)small.size() && !inserted[k])
			{
				typename T::iterator pos = std::lower_bound(big.begin(), big.end(), small[k]);
				big.insert(pos, small[k]);
				inserted[k] = true;
			}
		}
	}	

	if (is_odd)
	{
		typename T::iterator pos = std::lower_bound(big.begin(), big.end(), end);
		big.insert(pos, end);
	}
	return big;
}

void PmergeMe::ford_johnson_vec(std::vector<int> &vec)
{
    if (vec.size() <= 1)
        return;

    std::vector<std::pair<int,int> > sorted_container;
    std::vector<std::pair<int,int> > container;
    std::vector<int> big;
    std::vector<int> small;
    bool is_odd = vec.size() % 2 != 0;
    int end = is_odd ? vec.back() : 0;

    for (size_t i = 0; i + 1 < vec.size(); i += 2)
    {
        if (vec[i] < vec[i + 1])
            container.push_back(std::make_pair(vec[i], vec[i + 1]));
        else
            container.push_back(std::make_pair(vec[i + 1], vec[i]));
    }
    for (size_t i = 0; i < container.size(); i++)
        big.push_back(container[i].second);

    ford_johnson_vec(big);

    for (size_t i = 0; i < big.size(); i++)
        for (size_t j = 0; j < container.size(); j++)
            if (container[j].second == big[i])
            {
                sorted_container.push_back(container[j]);
                container.erase(container.begin() + j);
                break;
            }

    for (size_t i = 0; i < sorted_container.size(); i++)
        small.push_back(sorted_container[i].first);

    vec = ford_johnson_insert<std::vector<int> >(big, small, is_odd, end);
}

void PmergeMe::ford_johnson_deq(std::deque<int> &deq)
{
    if (deq.size() <= 1)
        return;
    
    std::deque<std::pair<int,int> > container;
    std::deque<std::pair<int,int> > sorted_container;
    std::deque<int> big;
    std::deque<int> small;
    bool is_odd = deq.size() % 2 != 0;
    int end = is_odd ? deq.back() : 0;

    for (size_t i = 0; i + 1 < deq.size(); i += 2)
    {
        if (deq[i] < deq[i + 1])
            container.push_back(std::make_pair(deq[i], deq[i + 1]));
        else
            container.push_back(std::make_pair(deq[i + 1], deq[i]));
    }
    for (size_t i = 0; i < container.size(); i++)
        big.push_back(container[i].second);

    ford_johnson_deq(big);

    for (size_t i = 0; i < big.size(); i++)
        for (size_t j = 0; j < container.size(); j++)
            if (container[j].second == big[i])
            {
                sorted_container.push_back(container[j]);
                container.erase(container.begin() + j);
                break;
            }

    for (size_t i = 0; i < sorted_container.size(); i++)
        small.push_back(sorted_container[i].first);

    deq = ford_johnson_insert<std::deque<int> >(big, small, is_odd, end);
}

void PmergeMe::vec_execution()
{
    clock_t begin = clock();
    ford_johnson_vec(_vec);
    clock_t end = clock();
    _vec_time =  double(end - begin) / CLOCKS_PER_SEC;
}

void PmergeMe::deq_execution()
{
    clock_t begin = clock();
    ford_johnson_deq(_deq);
    clock_t end = clock();
    _deq_time =  double(end - begin) / CLOCKS_PER_SEC;
}


void PmergeMe::print_all(char **argv) const
{
    int i = 0;
    std::cout << "Before:   "; 
    while (argv[++i]) 
    {
	std::cout << argv[i];
	if (argv[i + 1])
	    std::cout << " ";

    }
    std::cout << std::endl;
    std::cout << "After:    ";
    for (size_t i = 0; i < _vec.size(); i++)
    {
	 std::cout << _vec[i];
	if (i + 1 != _vec.size())
	    std::cout << " ";
    }
    std::cout << std::endl;
    std::cout << "Time to process a range of    " << _vec.size() << " elememts with std::vector : "; 	printf("%.6fs", _vec_time);
    std::cout << std::endl;
    std::cout << "Time to process a range of    " << _deq.size() << " elememts with std::deque : "; 
    printf("%.6fs", _deq_time);

}
