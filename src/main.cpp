#include <cassert>
#include <iostream>
#include <vector>

#include "perft.hpp"
#include "uci.hpp"
#include "engine/evaluation.hpp"

int main(int argc, char *argv[])
{
	while (true)
	{
		std::string in;
		getline(std::cin, in);

		int pos = 0;
		std::vector<std::string> tokens;
		while (pos < in.size())
		{
			if (in[pos] == ' ')
			{
				pos++;
				continue;
			}

			int f = in.find(' ', pos);
			if (f == std::string::npos)
			{
				f = in.size();
			}
			tokens.push_back(in.substr(pos, f - pos));
			pos = f;
		}

		if (tokens.front() == "exit")
		{
			return 0;
		}
		Uci::ParseInput(tokens);
	}
}