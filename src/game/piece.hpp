#ifndef PIECE_H
#define PIECE_H

#include <cctype>
#include <cstdint>

enum class PieceType
{
	None = 0,
	Pawn = 1,
	Knight = 2,
	Bishop = 3,
	Rook = 4,
	Queen = 5,
	King = 6,
};

enum class PieceColor
{
	White = 0,
	Black = 8,
	None = 16
};

class Piece
{
private:
	PieceType _type = PieceType::None;
	PieceColor _color = PieceColor::None;

public:
	constexpr Piece() {}
	constexpr Piece(PieceType type_, PieceColor color_) : _type(type_), _color(color_) {}

	static const Piece None;

	static const Piece WhitePawn;
	static const Piece WhiteKnight;
	static const Piece WhiteBishop;
	static const Piece WhiteRook;
	static const Piece WhiteQueen;
	static const Piece WhiteKing;

	static const Piece BlackPawn;
	static const Piece BlackKnight;
	static const Piece BlackBishop;
	static const Piece BlackRook;
	static const Piece BlackQueen;
	static const Piece BlackKing;

	constexpr PieceType type() const
	{
		return _type;
	}

	constexpr PieceColor color() const
	{
		return _color;
	}

	constexpr bool operator==(const Piece &other) const
	{
		return _type == other.type() && _color == other.color();
	}

	constexpr bool operator!=(const Piece &other) const
	{
		return !(*this == other);
	}

	static constexpr bool charIsUppercase(char c)
	{
		return c >= 'A' && c <= 'Z';
	}

	static constexpr Piece pieceFromChar(char c)
	{
		PieceColor color = charIsUppercase(c) ? PieceColor::White : PieceColor::Black;
		PieceType type = PieceType::None;

		switch (std::toupper(static_cast<unsigned char>(c)))
		{
		case 'K':
			type = PieceType::King;
			break;
		case 'Q':
			type = PieceType::Queen;
			break;
		case 'R':
			type = PieceType::Rook;
			break;
		case 'B':
			type = PieceType::Bishop;
			break;
		case 'N':
			type = PieceType::Knight;
			break;
		case 'P':
			type = PieceType::Pawn;
			break;
		}

		return Piece(type, color);
	}

	static constexpr char charFromPiece(Piece p)
	{
		char res = '.';

		switch (p.type())
		{
		case PieceType::King:
			res = 'K';
			break;
		case PieceType::Queen:
			res = 'Q';
			break;
		case PieceType::Rook:
			res = 'R';
			break;
		case PieceType::Bishop:
			res = 'B';
			break;
		case PieceType::Knight:
			res = 'N';
			break;
		case PieceType::Pawn:
			res = 'P';
			break;
		default:
			return '.';
		}

		if (p.color() == PieceColor::Black)
			res = static_cast<char>(std::tolower(static_cast<unsigned char>(res)));
		return res;
	}

	static constexpr int ind(Piece p)
	{
		return static_cast<int>(p.type()) + static_cast<int>(p.color());
	}
};

inline const Piece Piece::None = Piece(PieceType::None, PieceColor::None);

inline const Piece Piece::WhitePawn = Piece(PieceType::Pawn, PieceColor::White);
inline const Piece Piece::WhiteKnight = Piece(PieceType::Knight, PieceColor::White);
inline const Piece Piece::WhiteBishop = Piece(PieceType::Bishop, PieceColor::White);
inline const Piece Piece::WhiteRook = Piece(PieceType::Rook, PieceColor::White);
inline const Piece Piece::WhiteQueen = Piece(PieceType::Queen, PieceColor::White);
inline const Piece Piece::WhiteKing = Piece(PieceType::King, PieceColor::White);

inline const Piece Piece::BlackPawn = Piece(PieceType::Pawn, PieceColor::Black);
inline const Piece Piece::BlackKnight = Piece(PieceType::Knight, PieceColor::Black);
inline const Piece Piece::BlackBishop = Piece(PieceType::Bishop, PieceColor::Black);
inline const Piece Piece::BlackRook = Piece(PieceType::Rook, PieceColor::Black);
inline const Piece Piece::BlackQueen = Piece(PieceType::Queen, PieceColor::Black);
inline const Piece Piece::BlackKing = Piece(PieceType::King, PieceColor::Black);

#endif