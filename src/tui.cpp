#include "tui.hpp"

#include <iostream>
#include <sstream>

#include "game/game_result.hpp"
#include "game/alg_notation.hpp"
#include "engine/search.hpp"

void TerminalUi::PrintGameState()
{
	std::cout << gameBoard.ToString() << std::endl;
	std::cout << std::endl;
	std::cout << (gameBoard.current_turn() == PieceColor::White ? "White to move" : "Black to move") << std::endl;
	if (gameBoard.CurrentlyInCheck(gameBoard.current_turn()))
		std::cout << "You are in check" << std::endl;
	std::cout << "\nEnter your move in algebraic notation:" << std::endl;
}

void TerminalUi::StartGame()
{
	gameBoard = Board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
	PlayTurn();
}

void TerminalUi::PrintEndScreen()
{
	switch (GameResultEvaluator::EvaluateBoard(gameBoard))
	{
	case GameResult::WinWhite:
		std::cout << "WHITE WINS" << std::endl;
		break;
	case GameResult::WinBlack:
		std::cout << "BLACK WINS" << std::endl;
		break;
	default:
		std::cout << "Stalemate: you're all losers";
	}
	std::cout << "Enter to close window" << std::endl;
	std::cin;
}

void TerminalUi::DoPlayerTurn()
{
	PrintGameState();

	std::string userInput;
	std::cin >> userInput;
	if (userInput == "exit")
		return;

	try
	{
		Move playerMove = Game::MoveFromAlgNotation(gameBoard, userInput);
		bool madeMove = gameBoard.MakeMove(playerMove);
		if (!madeMove)
			std::cout << "Move invalid, try again" << std::endl;
	}
	catch (std::invalid_argument e)
	{
		std::cout << "Move invalid, try again" << std::endl;
	}
}

void TerminalUi::DoComputerTurn()
{
	PrintGameState();
	Move computerMove = Engine::SearchForBestMove(gameBoard, 3);
	assert(gameBoard.MakeMove(computerMove)); // debug purposes onyl
}

void TerminalUi::PlayTurn()
{
	if (GameResultEvaluator::EvaluateBoard(gameBoard) != GameResult::InProgress)
	{
		PrintEndScreen();
		return;
	}

	if (gameBoard.current_turn() == playerColor)
		DoPlayerTurn();
	else
		DoComputerTurn();

	PlayTurn();
}