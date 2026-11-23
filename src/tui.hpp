#ifndef TUI_HPP
#define TUI_HPP

#include <string>

#include "game/board.hpp"

class TerminalUi
{
private:
	Board gameBoard = Board("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1");
	PieceColor playerColor = PieceColor::White;

	void DoPlayerTurn();
	void DoComputerTurn();

	void PrintGameState();
	void PlayTurn();
	void PrintEndScreen();

public:
	void StartGame();
};

#endif