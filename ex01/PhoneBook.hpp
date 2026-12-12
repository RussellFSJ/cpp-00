#ifndef PHONEBOOK_HPP
#define PHONEBOOK_HPP

#include <string>
#include "Contact.hpp"

class PhoneBook
{
public:
	PhoneBook();
	void run_command_loop();
private:
	bool handle_add();
	bool add_contact(const std::string &first_name, 
		const std::string &last_name, const std::string &nickname, 
		const std::string &phone_number, const std::string &darkest_secret);
	bool handle_search();
	bool search_contact();
	bool is_valid_index(const std::string &index);
	void display_table() const;
	static void display_column(const int &index, const Contact &contact);
	void display_contact(const std::string &index) const;
	static bool prompt_for_field(const std::string &field, std::string &input, 
		bool (*validator)(const std::string &), const std::string &err_msg);
	static std::string truncate(const std::string &info);
	Contact contacts[8];
	int contact_count;
	int next_index;
};

#endif
