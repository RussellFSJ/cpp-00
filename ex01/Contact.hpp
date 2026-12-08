#ifndef CONTACT_HPP
#define CONTACT_HPP

#include <string>

class Contact
{
public:
	bool init(const std::string& first_name, 
		const std::string& last_name, const std::string& nickname, 
		const std::string& phone_number, const std::string& darkest_secret);
	std::string get_first_name(void) const;
	std::string get_last_name(void) const;
	std::string get_nickname(void) const;
	std::string get_phone_number(void) const;
	std::string get_darkest_secret(void) const;

private:
	std::string first_name;
	std::string last_name;
	std::string nickname;
	std::string phone_number;
	std::string darkest_secret;
	bool is_valid_name(const std::string& name);
	bool is_valid_number(const std::string& phone_number);
};

#endif