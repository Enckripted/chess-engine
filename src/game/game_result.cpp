#include "game_result.hpp"

#include <iostream>

#include "../engine/move_generator.hpp"

GameResult GameResultEvaluator::EvaluateBoard(Board &board)
{

	auto moves = MoveGenerator::GenerateLegalMoves(board);

	// check for checkamte first
	if (moves.size() == 0 && board.CurrentlyInCheck(board.current_turn()))
		return board.current_turn() == PieceColor::Black ? GameResult::WinWhite : GameResult::WinBlack;

	// stalemate is just no legal moves but not in check
	if (moves.size() == 0)
		return GameResult::Draw;

	return GameResult::InProgress;
}

bool GameResultEvaluator::IsGameDraw(Board &board)
{
	// 50 halfmove rule
	if (board.halfmoves() >= 50)
		return true;

	// three-fold repetition rule

	// insufficent material draw
	bool otherPiecesOut = board.piece_count(PieceType::Pawn) == 0 && board.piece_count(PieceType::Rook) == 0 && board.piece_count(PieceType::Queen) == 0;
	if (!otherPiecesOut)
		return false;

	int bishopCount = board.piece_count(PieceType::Bishop);
	int knightCount = board.piece_count(PieceType::Knight);
	bool kingOnKing = bishopCount == 0 && knightCount == 0;
	bool kingOnBishop = bishopCount == 1 && knightCount == 0;
	bool kingOnKnight = bishopCount == 1 && knightCount == 0;
	// TODO: insufficient material when two bishops but both bishops are on the same sqaure
	if (kingOnKing || kingOnBishop || kingOnKnight)
		return true;

	return false;
}