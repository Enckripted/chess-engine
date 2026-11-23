#include <cassert>
#include <iostream>
#include <vector>

#include <argparse/argparse.hpp>

#include "perft.hpp"
#include "tui.hpp"
#include "engine/evaluation.hpp"

int main(int argc, char *argv[])
{
	Board board("kr6/8/8/8/8/8/8/6KB b - - 0 1");
	std::cout << Engine::EvalulateBoard(board) << std::endl;
	Board board2("kpp5/8/8/8/8/8/8/6KQ w - - 0 1");
	std::cout << Engine::EvalulateBoard(board2) << std::endl;

	argparse::ArgumentParser program("chess-engine");

	argparse::ArgumentParser perftCommand("perft");
	perftCommand.add_description("Runs the default performance test suite for move generation.");

	argparse::ArgumentParser graphicsCommand("tui");
	perftCommand.add_description("Runs the graphical mode of the engine. Defaults to human playing white.");

	program.add_subparser(perftCommand);
	program.add_subparser(graphicsCommand);

	try
	{
		program.parse_args(argc, argv);
	}
	catch (const std::exception &err)
	{
		std::cerr << err.what() << std::endl;
		std::cerr << program;
		std::exit(1);
	}

	if (program.is_subcommand_used("perft"))
	{
		RunPerftSuite();
	}
	else if (program.is_subcommand_used("tui"))
	{
		auto t = TerminalUi();
		t.StartGame();
	}
	return 0;
}