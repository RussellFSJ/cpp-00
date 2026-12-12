#include "Contact.hpp"
#include <cctype>

Contact::Contact()
{
}

bool Contact::init(const std::string &first_name, 
	const std::string &last_name, const std::string &nickname, 
	const std::string &phone_number, const std::string &darkest_secret)
{
	if (is_valid_name(first_name) && is_valid_name(last_name) 
		&& is_nonempty(nickname) && is_valid_number(phone_number)
		&& is_nonempty(darkest_secret))
	{
		this->first_name = first_name;
		this->last_name = last_name;
		this->nickname = nickname;
		this->phone_number = phone_number;
		this->darkest_secret = darkest_secret;
		return true;
	}
	return false;
}

std::string Contact::get_first_name() const
{
	return this->first_name;
}

std::string Contact::get_last_name() const
{
	return this->last_name;
}

std::string Contact::get_nickname() const
{
	return this->nickname;
}

std::string Contact::get_phone_number() const
{
	return this->phone_number;
}

std::string Contact::get_darkest_secret() const
{
	return this->darkest_secret;
}

bool Contact::is_nonempty(const std::string &input)
{
	if (input.empty())
		return false;
	for (std::string::size_type i = 0; i < input.size(); i++)
		if (input[i] == '\t')
			return false;	
	return true;
}

bool Contact::is_valid_name(const std::string &name)
{
	if (name.empty())
		return false;
	for (std::string::size_type i = 0; i < name.size(); i++)
		if (!std::isalpha(static_cast<unsigned char>(name[i])))
			return false;
	return true;
}

bool Contact::is_valid_number(const std::string &phone_number)
{
	if (phone_number.empty())
		return false;
	for (std::string::size_type i = 0; i < phone_number.size(); i++)
		if (!std::isdigit(static_cast<unsigned char>(phone_number[i])))
			return false;
	return true;
}
