#include "PhoneBook.hpp"

PhoneBook::PhoneBook()
{
	this->contact_count = 0;
	this->next_index = 0;
}

bool PhoneBook::add_contact(const std::string& first_name, 
		const std::string& last_name, const std::string& nickname,
		const std:: string& phone_number, const std::string& darkest_secret)
{
	Contact contact;

	if (contact.init(first_name, last_name, 
			nickname, phone_number, darkest_secret))
	{
		this->contacts[this->next_index] = contact;
		this->contact_count += this->contact_count == 8 ? 0 : 1;
		this->next_index += this->next_index == 7 ? -7 : 1;
		return true;
	}
	return false;
};

void PhoneBook::search_contact()
{

};