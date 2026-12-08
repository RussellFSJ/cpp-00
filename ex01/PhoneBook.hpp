#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include "Contact.hpp"

class PhoneBook
{
public:
	PhoneBook();
	bool add_contact(const std::string& first_name, 
		const std::string& last_name, const std::string& nickname,
		const std:: string& phone_number, const std::string& darkest_secret);
	void search_contact();
private:
	Contact contacts[8];
	int contact_count;
	int next_index;
	void display_table(Contact contacts[8]) const;
	void display_contact(Contact contact) const;
};

#endif