#include "uci.hpp"

#include <algorithm>
#include <cassert>
#include <iostream>

#include "game/board.hpp"
#include "engine/search.hpp"
#include "perft.hpp"

// TODO: move the game logic away from here probably

namespace
{
	const std::string STARTPOS = "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
	Board gameBoard(STARTPOS);

	void CommandUci()
	{
		std::cout << "uciok" << std::endl;
	}

	void CommandIsReady()
	{
		std::cout << "readyok" << std::endl;
	}

	void CommandUciNewGame()
	{
		// from what i understand this command pretty much doesn't mean anything
		// considering it can just be overriding by a pos command and UCI is stateless by design
		return;
	}

	void CommandPosition(std::vector<std::string> tokens)
	{
		// load starting position in case of startpos
		// otherwise we should see the parameter fen
		if (tokens.back() == "startpos")
		{
			tokens.pop_back();
			gameBoard = Board(STARTPOS);
		}
		else if (tokens.back() == "fen")
		{
			tokens.pop_back();
			gameBoard = Board(tokens.back());
			tokens.pop_back();
		}

		// break early if no moves given
		if (tokens.size() == 0)
			return;
		// from here we should see moves and then all moves
		assert(tokens.back() == "moves");
		tokens.pop_back();

		while (tokens.size() > 0)
		{
			auto move = Move(tokens.back());
			assert(gameBoard.MakeMove(move));
			tokens.pop_back();
		}
	}

	void CommandGo(std::vector<std::string> tokens)
	{
		int depth = 4;
		while (tokens.size() > 0)
		{
			auto token = tokens.back();
			tokens.pop_back();

			if (token == "depth")
			{
				assert(tokens.size() > 0);
				depth = std::stoi(tokens.back());
				tokens.pop_back();
			}
		}

		// TODO: we must abort the search upon receiving the stop command
		Move bestMove = Engine::SearchForBestMove(gameBoard, depth);
		std::cout << "bestmove " << bestMove.ToString() << std::endl;
	}

	void CommandStop()
	{
		// noop for now that ill implement with iterative deepening
	}

	void CommandBench()
	{
		RunPerftSuite();
	}
}

namespace Uci
{
	void ParseInput(std::vector<std::string> tokens)
	{
		// spec says you have to ignore tokens that dont map to a command
		// so i guess we have to do it like this
		std::reverse(tokens.begin(), tokens.end());
		while (tokens.size() > 0)
		{
			auto token = tokens.back();
			tokens.pop_back();

			if (token == "uci")
				CommandUci();
			else if (token == "isready")
				CommandIsReady();
			else if (token == "ucinewgame")
				CommandUciNewGame();
			else if (token == "position")
				CommandPosition(tokens);
			else if (token == "go")
				CommandGo(tokens);
			else if (token == "bench")
				CommandBench();
		}
	}
}