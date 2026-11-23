#include "alg_notation.hpp"

#include <stdexcept>

#include "board.hpp"
#include "../engine/move_generator.hpp"

namespace
{
	std::string TrimAlgNotation(std::string notation)
	{
		while (!notation.empty() && (notation.back() == '!' || notation.back() == '?'))
			notation.pop_back();
		if (!notation.empty() && (notation.back() == '+' || notation.back() == '#'))
			notation.pop_back();
		while (!notation.empty() && (notation.back() == '!' || notation.back() == '?'))
			notation.pop_back();
		return notation;
	}
}

Move Game::MoveFromAlgNotation(Board &board, std::string algNotation)
{
	std::string notation = TrimAlgNotation(algNotation);
	if (notation.size() < 2)
		throw std::invalid_argument("invalid algebraic move: " + algNotation);

	std::vector<Move> legalMoves = MoveGenerator::GenerateLegalMoves(board);

	if (notation == "O-O" || notation == "0-0" || notation == "O-O-O" || notation == "0-0-0")
	{
		bool kingside = notation.size() == 3;
		Move foundMove;
		int matches = 0;
		for (Move move : legalMoves)
		{
			if (move.castling_flag() == (kingside ? CastleFlag::CastleKingside : CastleFlag::CastleQueenside))
			{
				foundMove = move;
				matches++;
			}
		}
		if (matches == 1)
			return foundMove;
		throw std::invalid_argument("invalid algebraic move: " + algNotation);
	}

	PieceType movingType = PieceType::Pawn;
	std::size_t prefixStart = 0;
	switch (notation[0])
	{
	case 'K':
		movingType = PieceType::King;
		prefixStart = 1;
		break;
	case 'Q':
		movingType = PieceType::Queen;
		prefixStart = 1;
		break;
	case 'R':
		movingType = PieceType::Rook;
		prefixStart = 1;
		break;
	case 'B':
		movingType = PieceType::Bishop;
		prefixStart = 1;
		break;
	case 'N':
		movingType = PieceType::Knight;
		prefixStart = 1;
		break;
	}

	PieceType promotionType = PieceType::None;
	std::size_t promotionPos = notation.find('=');
	if (promotionPos != std::string::npos)
	{
		if (promotionPos + 2 != notation.size() || notation.find('=', promotionPos + 1) != std::string::npos)
			throw std::invalid_argument("invalid algebraic move: " + algNotation);
		switch (notation[promotionPos + 1])
		{
		case 'Q':
			promotionType = PieceType::Queen;
			break;
		case 'R':
			promotionType = PieceType::Rook;
			break;
		case 'B':
			promotionType = PieceType::Bishop;
			break;
		case 'N':
			promotionType = PieceType::Knight;
			break;
		default:
			throw std::invalid_argument("invalid algebraic move: " + algNotation);
		}
		notation.erase(promotionPos);
	}

	if (notation.size() < prefixStart + 2)
		throw std::invalid_argument("invalid algebraic move: " + algNotation);

	Space destination(notation.substr(notation.size() - 2));
	std::string prefix = notation.substr(prefixStart, notation.size() - prefixStart - 2);
	bool isCapture = !prefix.empty() && prefix.back() == 'x';
	if (isCapture)
		prefix.pop_back();
	if (prefix.find('x') != std::string::npos)
		throw std::invalid_argument("invalid algebraic move: " + algNotation);

	bool hasFileDisambiguation = false;
	bool hasRankDisambiguation = false;
	int sourceFile = -1;
	int sourceRank = -1;
	if (movingType == PieceType::Pawn)
	{
		if (isCapture)
		{
			if (prefix.size() != 1 || prefix[0] < 'a' || prefix[0] > 'h')
				throw std::invalid_argument("invalid algebraic move: " + algNotation);
			hasFileDisambiguation = true;
			sourceFile = prefix[0] - 'a';
		}
		else if (!prefix.empty())
		{
			throw std::invalid_argument("invalid algebraic move: " + algNotation);
		}
	}
	else
	{
		if (prefix.size() > 2)
			throw std::invalid_argument("invalid algebraic move: " + algNotation);
		for (char c : prefix)
		{
			if (c >= 'a' && c <= 'h' && !hasFileDisambiguation)
			{
				hasFileDisambiguation = true;
				sourceFile = c - 'a';
			}
			else if (c >= '1' && c <= '8' && !hasRankDisambiguation)
			{
				hasRankDisambiguation = true;
				sourceRank = c - '1';
			}
			else
			{
				throw std::invalid_argument("invalid algebraic move: " + algNotation);
			}
		}
		if (prefix.size() == 2 && (!hasFileDisambiguation || !hasRankDisambiguation))
			throw std::invalid_argument("invalid algebraic move: " + algNotation);
	}

	Move foundMove;
	int matches = 0;
	for (Move move : legalMoves)
	{
		Piece movingPiece = board.PieceOnSpace(move.start());
		if (movingPiece.type() != movingType || move.end() != destination)
			continue;
		if (move.promotion_flag() != promotionType)
			continue;
		if (hasFileDisambiguation && move.start().file() != sourceFile)
			continue;
		if (hasRankDisambiguation && move.start().rank() != sourceRank)
			continue;

		bool moveIsCapture = !board.IsSpaceEmpty(move.end()) || move.flag() == MoveFlag::Passant;
		if (moveIsCapture != isCapture)
			continue;

		foundMove = move;
		matches++;
	}

	if (matches == 1)
		return foundMove;
	if (matches > 1)
		throw std::invalid_argument("ambiguous algebraic move: " + algNotation);
	throw std::invalid_argument("invalid algebraic move: " + algNotation);
}