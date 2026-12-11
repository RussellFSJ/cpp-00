#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include <string>
#include "Contact.hpp"

class PhoneBook
{
public:
	PhoneBook();
	void run_command_loop();
	bool handle_add();
	bool handle_search();

	bool prompt_for_field(const std::string &field, std::string &input, 
		bool (*validator)(const std::string &), const std::string &err_msg);
	bool add_contact(const std::string &first_name, 
		const std::string &last_name, const std::string &nickname, 
		const std::string &phone_number, const std::string &darkest_secret);
	bool search_contact();

private:
	bool is_valid_index(const std::string &index);
	void display_table() const;
	void display_contact(const std::string &index) const;

	static std::string truncate(const std::string &info);
	static void display_column(const int &index, const Contact &contact);

	Contact contacts[8];
	int contact_count;
	int next_index;
};

#endif
