*This project has been created as part of the 42 curriculum by rfoo.*

# C++ Module 00

## Description

C++ Module 00 introduces C++98 through command-line input, stream output, and classes. Megaphone (`ex00`) prints its arguments in uppercase. PhoneBook (`ex01`) stores up to eight contacts, replaces the oldest when adding a ninth, and lets users search by index.

## Instructions

Use Make and a C++ compiler that supports `-std=c++98`. Run these commands from the repository root.

### ex00 · Megaphone

```sh
make -C ex00
./ex00/megaphone "Hello, world!"
```

### ex01 · PhoneBook

```sh
make -C ex01
./ex01/phonebook
```

Enter `ADD` to save a contact, `SEARCH` to list contacts and select one by index, or `EXIT` to quit.

## Resources

- [cppreference on `std::getline`](https://en.cppreference.com/cpp/string/basic_string/getline) for reading input and checking for EOF
- [cppreference on `std::setw`](https://en.cppreference.com/cpp/io/manip/setw) for formatting the search table

## Lessons learned

- Keep contact fields private and validate all inputs before changing them. Trailing `const` lets getters work with read-only contacts.
- Track the number of saved contacts separately from the next write slot. The count stays at eight while the write slot wraps around to replace the oldest entry.
- Distinguish an empty search from EOF. An empty search returns to the command prompt. EOF ends the loop.
- `std::setw(10)` sets a minimum width of 10 characters. A string of 12 characters will display all 12 characters. 
- Compiler-generated `.d` files tell Make which objects to rebuild when a header changes.
