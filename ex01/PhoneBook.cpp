#include "PhoneBook.hpp"

PhoneBook::PhoneBook()
{
	contact_count = 0;
	next_index = 0;
}

bool PhoneBook::prompt_for_field(const std::string &field, std::string &input, 
		bool (*validator)(const std::string &), const std::string &err_msg)
{
	while (true)
	{
		std::cout << field;
		if (!std::getline(std::cin, input))
			return false;
		if (validator(input))
			break;
		std::cout << err_msg << std::endl;	
	}
	return true;
}

bool PhoneBook::handle_add()
{
	std::string first_name;
	std::string last_name;
	std::string nickname;
	std::string phone_number;
	std::string darkest_secret;

	if (prompt_for_field("First Name: ", first_name, 
			Contact::is_valid_name, "Non-empty first name, non-digits only.") &&
		prompt_for_field("Last Name: ", last_name, 
			Contact::is_valid_name, "Non-empty last name, non-digits only.") &&
		prompt_for_field("Nickname: ", nickname, 
			Contact::is_nonempty, "Non-empty nickname only.") &&
		prompt_for_field("Phone Number: ", phone_number,
			Contact::is_valid_number, "Non-empty phone number, digits only.") &&
		prompt_for_field("Darkest Secret: ", darkest_secret,
			Contact::is_nonempty, "Non-empty darkest secret only.")		
		)
	{
		add_contact(first_name, last_name, nickname, 
			phone_number, darkest_secret);
		return true;
	}
	return false;
}

bool PhoneBook::add_contact(const std::string &first_name, 
		const std::string &last_name, const std::string &nickname,
		const std:: string &phone_number, const std::string &darkest_secret)
{
	Contact contact;

	if (contact.init(first_name, last_name, 
			nickname, phone_number, darkest_secret))
	{
		contacts[next_index] = contact;
		contact_count += contact_count == 8 ? 0 : 1;
		next_index += next_index == 7 ? -7 : 1;
		std::cout << "Successfully added contact to phonebook." << std::endl;
		return true;
	}
	std::cout << "Failed to add contact to phonebook." << std::endl;
	return false;
};

bool PhoneBook::search_contact()
{
	if (!contact_count)
	{
		std::cout << "There are no contacts in the phonebook." << std::endl;
		return false;
	}
	
	display_table();

	std::string index;

	while (true)
	{
		if (!std::getline(std::cin, index))
			return ;
		if (is_valid_index(index))
			break;
	}
	display_contact();
};

bool PhoneBook::is_valid_index(const std::string &index)
{
	if (index.size() != 1 || index[0] < '0' ||
		 index[0] > '9' || index[0] - '0'  > contact_count - 1)
		return false;
	return true;
}

void PhoneBook::display_column(Contact &contact) const
{
	std::cout << std::right 
		<< std::setw(10) << contact.get_first_name() << '|'
		<< std::setw(10) << contact.get_last_name() << '|'
		<< std::setw(10) << contact.get_nickname() << '|'
		<< std::setw(10) << contact.get_phone_number() << '|';
}	

void PhoneBook::display_table() const
{
	std::cout << std::right << std::setw(10) << std::endl;
}