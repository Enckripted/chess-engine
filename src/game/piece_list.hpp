#ifndef PIECE_LIST_H
#define PIECE_LIST_H

#include "piece.hpp"
#include "space.hpp"

#include <vector>
#include <array>

// i mostly got the idea for this from https://github.com/SebLague/Chess-Coding-Adventure/blob/Chess-V2-UCI/Chess-Coding-Adventure/src/Core/Board/PieceList.cs
class PieceList
{
private:
	std::vector<Space> _spaces{};
	std::array<int, 64> _map{};

public:
	inline auto spaces() const
	{
		return _spaces;
	}
	inline auto size() const
	{
		return _spaces.size();
	}

	void AddPiece(Space space);
	bool RemovePieceAt(Space space);
	void MovePiece(Space start, Space end);
};

#endif