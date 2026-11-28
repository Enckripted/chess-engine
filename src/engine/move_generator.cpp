#include "move_generator.hpp"

#include <iostream>

#include "../game/board.hpp"

void MoveGenerator::MoveInDir(Board &board, Space start, Space dir, PieceColor color, std::vector<Move> &out)
{
	Space cur = start;
	while (cur.is_valid())
	{
		cur += dir;
		if (!cur.is_valid())
			continue;

		// if its our piece we cant go further
		if (board.PieceAt(cur).color() == color)
			break;

		// if the color is not ours we can go there
		out.push_back(Move(start, cur));
		// but if its a capture we have to stop there
		if (!board.IsSpaceEmpty(cur))
			break;
	}
}

void MoveGenerator::ConvertToPromotionMoves(Move move, std::vector<Move> &out)
{
	for (auto promotionType : pawn_promotions)
		out.push_back(Move(move.start(), move.end(), promotionType));
}

void MoveGenerator::PawnMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	int dir = color == PieceColor::White ? 1 : -1;
	int initialPawnRank = color == PieceColor::White ? 1 : 6;
	int promotionPawnRank = color == PieceColor::White ? 7 : 0;

	Space forwardOne = start + Space(0, dir);
	Space forwardTwo = start + Space(0, dir * 2);
	Space leftDiagonal = forwardOne + Space(-1, 0);
	Space rightDiagonal = forwardOne + Space(1, 0);

	if (forwardOne.is_valid() && board.IsSpaceEmpty(forwardOne))
	{
		if (forwardOne.rank() == promotionPawnRank)
			ConvertToPromotionMoves(Move(start, forwardOne), out);
		else
			out.push_back(Move(start, forwardOne));
	}

	if (forwardTwo.is_valid() && start.rank() == initialPawnRank && board.IsSpaceEmpty(forwardOne) && board.IsSpaceEmpty(forwardTwo))
	{
		Move move = Move(start, forwardTwo);
		move.set_passant_target(forwardOne);
		out.push_back(move);
	}

	bool captureOnLeft = leftDiagonal.is_valid() && !board.IsSpaceEmpty(leftDiagonal) && board.PieceAt(leftDiagonal).color() != color;
	if (leftDiagonal.is_valid() && (board.passant_target() == leftDiagonal || captureOnLeft))
	{
		Move move = Move(start, leftDiagonal);
		if (leftDiagonal.rank() == promotionPawnRank)
		{
			ConvertToPromotionMoves(move, out);
		}
		else if (board.passant_target() == leftDiagonal && !captureOnLeft)
		{
			move.set_passant_flag();
			out.push_back(move);
		}
		else
		{
			out.push_back(move);
		}
	}

	bool captureOnRight = rightDiagonal.is_valid() && !board.IsSpaceEmpty(rightDiagonal) && board.PieceAt(rightDiagonal).color() != color;
	if (rightDiagonal.is_valid() && (board.passant_target() == rightDiagonal || captureOnRight))
	{
		Move move = Move(start, rightDiagonal);
		if (rightDiagonal.rank() == promotionPawnRank)
		{
			ConvertToPromotionMoves(move, out);
		}
		else if (board.passant_target() == rightDiagonal && !captureOnRight)
		{
			move.set_passant_flag();
			out.push_back(move);
		}
		else
		{
			out.push_back(move);
		}
	}
}

std::vector<Move> MoveGenerator::PawnMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	PawnMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::KnightMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	for (auto moveDir : knight_moves)
	{
		Space end = start + moveDir;
		if (end.is_valid() && board.PieceAt(end).color() != color)
			out.push_back(Move(start, end));
	}
}

std::vector<Move> MoveGenerator::KnightMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	KnightMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::KingMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	Piece king = board.PieceAt(start);

	for (auto moveDir : king_moves)
	{
		Space end = start + moveDir;
		if (end.is_valid() && board.PieceAt(end).color() != color)
			out.push_back(Move(start, end));
	}

	if (king.type() != PieceType::King || king.color() != color)
		return;

	int castleRank = color == PieceColor::White ? 0 : 7;
	int rightsIndex = color == PieceColor::White ? 0 : 2;
	auto castlingRights = board.castling_rights();

	bool queensideFree = board.IsSpaceEmpty(Space(1, castleRank)) && board.IsSpaceEmpty(Space(2, castleRank)) && board.IsSpaceEmpty(Space(3, castleRank));
	if (castlingRights[rightsIndex] && queensideFree)
	{
		Move castle(start, Space(2, castleRank));
		castle.set_castle_flag(CastleFlag::CastleQueenside);
		out.push_back(castle);
	}

	bool kingsideFree = board.IsSpaceEmpty(Space(5, castleRank)) && board.IsSpaceEmpty(Space(6, castleRank));
	if (castlingRights[rightsIndex + 1] && kingsideFree)
	{
		Move castle(start, Space(6, castleRank));
		castle.set_castle_flag(CastleFlag::CastleKingside);
		out.push_back(castle);
	}
}

std::vector<Move> MoveGenerator::KingMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	KingMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::RookMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	for (auto dir : rook_dirs)
		MoveInDir(board, start, dir, color, out);
}

std::vector<Move> MoveGenerator::RookMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	RookMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::BishopMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	for (auto dir : bishop_dirs)
		MoveInDir(board, start, dir, color, out);
}

std::vector<Move> MoveGenerator::BishopMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	BishopMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::QueenMovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	for (auto dir : rook_dirs)
		MoveInDir(board, start, dir, color, out);
	for (auto dir : bishop_dirs)
		MoveInDir(board, start, dir, color, out);
}

std::vector<Move> MoveGenerator::QueenMovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	QueenMovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::MovesFrom(Board &board, Space start, PieceColor color, std::vector<Move> &out)
{
	switch (board.PieceAt(start).type())
	{
	case PieceType::Pawn:
		PawnMovesFrom(board, start, color, out);
		break;
	case PieceType::Knight:
		KnightMovesFrom(board, start, color, out);
		break;
	case PieceType::Bishop:
		BishopMovesFrom(board, start, color, out);
		break;
	case PieceType::Rook:
		RookMovesFrom(board, start, color, out);
		break;
	case PieceType::Queen:
		QueenMovesFrom(board, start, color, out);
		break;
	case PieceType::King:
		KingMovesFrom(board, start, color, out);
		break;
	default:
		break;
	}
}

std::vector<Move> MoveGenerator::MovesFrom(Board &board, Space start, PieceColor color)
{
	std::vector<Move> moves;
	MovesFrom(board, start, color, moves);
	return moves;
}

void MoveGenerator::GenerateMovesOfType(Board &board, PieceType type, std::vector<Move> &out)
{
	auto pieceList = board.piece_list(Piece(type, board.current_turn()));
	for (auto space : pieceList.spaces())
	{
		MovesFrom(board, space, board.current_turn(), out);
	}
}

std::vector<Move> MoveGenerator::GenerateLegalMoves(Board &board)
{
	std::vector<Move> psuedoMoves;
	GenerateMovesOfType(board, PieceType::Pawn, psuedoMoves);
	GenerateMovesOfType(board, PieceType::Knight, psuedoMoves);
	GenerateMovesOfType(board, PieceType::Bishop, psuedoMoves);
	GenerateMovesOfType(board, PieceType::Rook, psuedoMoves);
	GenerateMovesOfType(board, PieceType::Queen, psuedoMoves);
	GenerateMovesOfType(board, PieceType::King, psuedoMoves);

	std::vector<Move> moves;
	moves.reserve(psuedoMoves.size());
	for (auto psuedoMove : psuedoMoves)
	{
		if (board.IsMoveLegal(psuedoMove))
			moves.push_back(psuedoMove);
	}
	return moves;
}