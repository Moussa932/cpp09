#include  "../inc/BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange(){}

BitcoinExchange::~BitcoinExchange(){}

BitcoinExchange &BitcoinExchange::operator=(const BitcoinExchange &src)
{
    if (this != &src)
	_container = src._container;
    return (*this);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange &cpy) { *this = cpy;}

void BitcoinExchange::containerCreation()
{
	std::ifstream file("data.csv");
	std::string s;
	std::string date;
	float rate;
	if (!file)
		throw std::runtime_error("error file opening csv");

	while (std::getline(file, s))
	{
		if (s != "date,exchange_rate")
		{
			date = s.substr(0,s.find(","));
			rate = atof(s.substr(s.find(",") + 1, s.size()).c_str());
			_container.insert(std::make_pair(date, rate));
		}	
	}
	
}

bool BitcoinExchange::CheckDate(const std::string date) const
{
	if (date.size() != 10)
		return (false);
	std::map<std::string,float>::const_iterator it = _container.begin();

	for (size_t i = 0; i < date.size(); i++)
	{
		if (i == 4 || i == 7)	
		{
			if (date[i] != '-')
				return (false);
		}	
		else if (!isdigit(date[i]))
				return (false);
	}	
	int years = atoi(date.substr(0,4).c_str());
	int month = atoi(date.substr(5,7).c_str());
	int days = atoi(date.substr(8,date.size()).c_str());
	if (years <= atoi(it->first.substr(0,4).c_str()))
	{
		if (month < atoi(it->first.substr(5, 7).c_str()))
			return false;
		if (days < atoi(it->first.substr(8, it->first.size()).c_str()))
			return false;
		if (years < atoi(it->first.substr(0,4).c_str()))
			return false;
	}
	std::tm t;	
	std::memset(&t, 0, sizeof(t));
	t.tm_year = years - 1900;
	t.tm_mon = month - 1;
	t.tm_mday = days;
	std::time_t tm = mktime(&t);
	if (tm == -1)	
		return (false);
	if (t.tm_year != years - 1900 || t.tm_mon != month -1 || t.tm_mday != days)
		return (false);
	return (true);
}

float BitcoinExchange::CheckVal(const std::string value, const std::string line) const
{
	char *p = NULL;
	float f = strtof(value.c_str(), &p);
	
	if (value[1] == '.' || p[0] != '\0')
	{
		std::cout <<"Error : bad input => " << line << std::endl;
		return (-1.0);
	}
	else if (f < 0 || f > 1000)
	{
		if (f < 0)
			std::cout << "Error : not a positive number.\n";
		else if (f > 1000)	
			std::cout << "Error : to large a number.\n";
		return (-1.0);
	}
	return (f);
}

void BitcoinExchange::rateXval(float val, std::string date)
{
    std::map<std::string, float>::iterator it = _container.lower_bound(date);
    if (it == _container.end() || it->first != date)
    {
	/*if (it == _container.end())
		std::cout << "Date not found\n";*/
	if (it != _container.begin())
		it--;
    }
	std::cout << date << " => " << val << " = " << val * it->second << std::endl; 
}

void BitcoinExchange::ReadFile(const char *argv) 
{
	std::ifstream filename(argv);
	size_t pos;
	std::string line;
	std::string date;
	std::string value;
	std::map<std::string, float>::iterator it;
	if (!filename)
		throw std::runtime_error("error file opening");
	while(getline(filename, line))
	{
		if (line.empty())
			continue;
		if (line != "date | value")
		{
			pos = line.find("|");
			if (pos == std::string::npos)
			{
				std::cout << "Error : bad input\n";
				continue;
			}
			date = line.substr(0, pos-1);
			value = line.substr(pos +1, line.size());
			if (!CheckDate(date))
			{
				std::cout << "Error : bad input => " << line << std::endl;
				continue;
			}
			if (CheckVal(value, line) == -1)
				continue;
			rateXval(atof(value.c_str()), date);
		}
	}
}
