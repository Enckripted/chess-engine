#ifndef BOARD_H
#define BOARD_H

#include <array>
#include <vector>
#include <string>

#include "piece.hpp"
#include "move.hpp"
#include "piece_list.hpp"

class Board
{
private:
	std::array<Piece, 64> _state{};
	std::array<bool, 4> _castling_rights{};
	PieceColor _current_turn = PieceColor::White;

	// if this is -1, then en passant cannot be done on this turn
	Space _passant_target = Space(-1, -1);

	int _halfmoves = 0;
	int _fullmove = 1;

	std::vector<Move> past_moves{};
	// FIXME: do zorbist hashing ASAP this is very bad
	std::vector<std::string> previous_pos{};

	std::array<PieceList, 16> _piece_lists{};

	inline PieceColor OppositeColor(PieceColor color)
	{
		return color == PieceColor::White ? PieceColor::Black : PieceColor::White;
	}
	inline int castle_rank(PieceColor color)
	{
		return color == PieceColor::White ? 0 : 7;
	}
	inline void ApplyCastlingChange(std::array<bool, 4> change, bool forward)
	{
		for (int i = 0; i < 4; i++)
			if (change[i])
				_castling_rights[i] = forward;
	}

	void UpdateMoveCastlingRights(Move &move);
	void MovePiece(Space const &start, Space const &end);
	Piece MovePieceAndCapture(Space const &start, Space const &end);
	void AddPieceAt(Piece piece, Space space);
	void RemovePieceAt(Space space);

public:
	inline auto state() const
	{
		return _state;
	};
	inline auto castling_rights() const
	{
		return _castling_rights;
	}
	inline auto current_turn() const
	{
		return _current_turn;
	}
	inline auto passant_target() const
	{
		return _passant_target;
	}
	inline auto halfmoves() const
	{
		return _halfmoves;
	}
	inline auto piece_list(Piece piece) const
	{
		assert(piece.type() != PieceType::None);
		return _piece_lists[Piece::ind(piece)];
	}
	inline auto piece_diff(PieceType type) const
	{
		return piece_list(Piece(type, PieceColor::White)).size() - piece_list(Piece(type, PieceColor::Black)).size();
	}
	inline auto piece_count(PieceType type) const
	{
		return piece_list(Piece(type, PieceColor::White)).size() + piece_list(Piece(type, PieceColor::Black)).size();
	}

	inline auto PieceAt(Space space) const
	{
		assert(space.is_valid());
		return _state[space.ind()];
	}

	inline bool IsSpaceEmpty(Space space)
	{
		return PieceAt(space).type() == PieceType::None;
	}

	Board(std::string fen);

	int material_diff();

	bool SquareThreatenedByCheck(Space space, PieceColor color);
	bool CurrentlyInCheck(PieceColor kingColor);

	bool HasThreefoldRepetition();

	bool IsBoardLegal();		 // check if the current turn's king will be in check
	bool IsMoveLegal(Move move); // check if making this move would make IsBoardLegal false
	void ApplyMove(Move move);	 // applies a move without regard to legality
	void UnapplyMove();			 // reverses the last move made
	bool MakeMove(Move move);	 // public facing move making, checks for illegal moves past just a future invalid board state
	void UnmakeMove();			 // public wrapper that reverses the last move made

	std::string ToString();
	std::string ToFen() const;
};

#endif