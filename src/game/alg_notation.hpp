#ifndef ALG_NOTATION_H
#define ALG_NOTATION_H

#include <string>

#include "move.hpp"

class Board;

namespace Game
{
	Move MoveFromAlgNotation(Board &board, std::string algNotation);
}

#endif