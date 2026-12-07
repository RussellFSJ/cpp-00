#include <cctype>
#include <iostream>

int main(int argc, char **argv)
{
	if (argc < 2)
	{
		std::cout << "\n" << std::endl;
		return 0;
	}
	for (int i = 1; i < argc; i++)
	{
		for (int j = 0; argv[i][j]; j++)
			std::cout << std::toupper(argv[i][j]);
	}
	return 0;
}

