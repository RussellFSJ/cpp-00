#include "PhoneBook.hpp"
#include <iomanip>
#include <iostream>

PhoneBook::PhoneBook()
{
	contact_count = 0;
	next_index = 0;
}

void PhoneBook::run_command_loop()
{
	std::string input;

	while (true)
	{
		std::cout << "Enter ADD, SEARCH or EXIT: " << '\n';
		if (!std::getline(std::cin, input) || input == "EXIT")
			return ;
		if (input == "ADD" && !handle_add())
			return ;
		else if (input == "SEARCH" && !handle_search())
			return ;
	}
};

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
		std::cout << "Successfully added contact to phonebook." << '\n';
		return true;
	}
	std::cout << "Failed to add contact to phonebook." << '\n';
	return false;
};

bool PhoneBook::handle_search()
{
	if (!contact_count)
	{
		std::cout << "There are no contacts in the phonebook." << '\n';
		return true;
	}
	
	display_table();
	return search_contact();
}

bool PhoneBook::search_contact()
{
	std::string index;

	while (true)
	{
		std::cout << "Enter an index from the table: " << '\n';
		if (!std::getline(std::cin, index))
			return false;
		if (is_valid_index(index))
			break;
	}
	display_contact(index);
	return true;
};

bool PhoneBook::is_valid_index(const std::string &index)
{
	if (index.size() != 1 || index[0] < '0' ||
		 index[0] > '9' || index[0] - '0'  > contact_count - 1)
	{
		std::cout << "Invalid index." << '\n';
		return false;
	}
	return true;
}

void PhoneBook::display_table() const
{
	std::cout << std::right 
		<< std::setw(10) << "Index" << '|'
		<< std::setw(10) << "First Name" << '|'
		<< std::setw(10) << "Last Name" << '|'
		<< std::setw(10) << "Nickname" << '\n';
	for (int i = 0; i < contact_count; i++)
		display_column(i, contacts[i]);
}

void PhoneBook::display_column(const int &index, const Contact &contact)
{
	std::cout << std::right 
		<< std::setw(10) << index << '|'
		<< std::setw(10) << truncate(contact.get_first_name()) << '|'
		<< std::setw(10) << truncate(contact.get_last_name()) << '|'
		<< std::setw(10) << truncate(contact.get_nickname()) << '\n';
}

void PhoneBook::display_contact(const std::string &index) const
{
	Contact contact = contacts[index[0] - '0'];

	std::cout << "First Name: " << contact.get_first_name() << '\n';
	std::cout << "Last Name: " << contact.get_last_name() << '\n';
	std::cout << "Nickname: " << contact.get_nickname() << '\n';
	std::cout << "Phone Number: " << contact.get_phone_number() << '\n';
	std::cout << "Darkest Secret: " << contact.get_darkest_secret() << '\n';
}

bool PhoneBook::prompt_for_field(const std::string &field, std::string &input, 
		bool (*validator)(const std::string &), const std::string &err_msg)
{
	while (true)
	{
		std::cout << field << '\n';
		if (!std::getline(std::cin, input))
			return false;
		if (validator(input))
			break;
		std::cout << err_msg << '\n';
	}
	return true;
}

std::string PhoneBook::truncate(const std::string &info)
{
	if (info.length() <= 10)
		return info;

	std::string truncated_info;

	truncated_info = info.substr(0, 10);
	truncated_info[9] = '.';

	return truncated_info;
}
