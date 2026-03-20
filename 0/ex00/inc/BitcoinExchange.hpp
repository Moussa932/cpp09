#ifndef BITCOIN_EXCHANGE_HPP
#define BITCOIN_EXCHANGE_HPP

#include "string"
#include "map"
#include "iostream"
#include "fstream"
#include "ctime"
#include "cstring"
#include "cstdlib"
#include "stdexcept"
#include "exception"

class BitcoinExchange
{
	private :
		std::map<std::string,float> _container;
	
	public :
		BitcoinExchange();
		~BitcoinExchange();
		BitcoinExchange &operator=(const BitcoinExchange &src);
		BitcoinExchange(const BitcoinExchange &cpy);
	
		void containerCreation();

		bool CheckDate(const std::string date) const;
		float CheckVal(const std::string value, const std::string line) const;
	    		
		void ReadFile(const char *argv);
		void rateXval(float val, std::string date);
};
#endif
