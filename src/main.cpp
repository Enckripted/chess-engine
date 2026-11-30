#include <cassert>
#include <iostream>
#include <vector>

#include <argparse/argparse.hpp>

#include "perft.hpp"
#include "tui.hpp"
#include "uci.hpp"
#include "engine/evaluation.hpp"

void perft_suite()
{
	RunPerftSuite();
}

void perft_pos(std::string fen, int depth)
{
	assert(depth > -1);

	Board board(fen);
	PerftDivide(fen, depth);
}

void tui()
{
	auto t = TerminalUi();
	t.StartGame();
}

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
	/*
	argparse::ArgumentParser program("chess-engine");

	argparse::ArgumentParser perftCommand("perft");

	argparse::ArgumentParser perftSuiteCommand("suite");
	perftSuiteCommand.add_description("Runs the default performance test suite for move generation and verifies.");
	perftCommand.add_subparser(perftSuiteCommand);

	argparse::ArgumentParser perftPosCommand("pos");
	perftPosCommand.add_description("Show all possible moves from a position alongside their node count. Must specify depth.");
	perftPosCommand.add_argument("fen").help("Position FEN notation.");
	perftPosCommand.add_argument("depth")
		.help("Depth to search to when given a FEN string.")
		.scan<'i', int>();
	perftCommand.add_subparser(perftPosCommand);

	argparse::ArgumentParser graphicsCommand("tui");
	perftCommand.add_description("Runs the graphical mode of the engine. Defaults to human playing white.");

	program.add_subparser(perftCommand);
	program.add_subparser(graphicsCommand);

	program.parse_args(argc, argv);

	try
	{
		if (program.is_subcommand_used("perft"))
		{
			if (perftCommand.is_subcommand_used("suite"))
				perft_suite();
			else if (perftCommand.is_subcommand_used("pos"))
			{
				std::string fen = perftPosCommand.get("fen");
				int depth = perftPosCommand.get<int>("depth");
				perft_pos(fen, depth);
			}
		}
		else if (program.is_subcommand_used("tui"))
		{
			tui();
		}
		return 0;
	}
	catch (const std::exception &err)
	{
		std::cerr << err.what() << std::endl;
		std::cerr << program;
		std::exit(1);
	}*/
}