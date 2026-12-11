#include "Contact.hpp"

Contact::Contact()
{
}

bool Contact::init(const std::string &first_name, 
	const std::string &last_name, const std::string &nickname, 
	const std::string &phone_number, const std::string &darkest_secret)
{
	if (is_valid_name(first_name) && is_valid_name(last_name) 
		&& !nickname.empty() && is_valid_number(phone_number)
		&& !darkest_secret.empty())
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
	return !input.empty();
}

bool Contact::is_valid_name(const std::string &name)
{
	if (name.empty())
		return false;
	for (std::string::size_type i = 0; i < name.size(); i++)
		if (name[i] >= '0' && name[i] <= '9')
			return false;
	return true;
}

bool Contact::is_valid_number(const std::string &phone_number)
{
	if (phone_number.empty())
		return false;
	for (std::string::size_type i = 0; i < phone_number.size(); i++)
		if (phone_number[i] < '0' || phone_number[i] > '9')
			return false;
	return true;
}
