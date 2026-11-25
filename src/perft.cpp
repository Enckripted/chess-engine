#include "perft.hpp"

#include <cassert>
#include <iostream>
#include <chrono>

#include "game/board.hpp"
#include "engine/move_generator.hpp"

long long perft(Board &board, int depth)
{
	if (depth == 0)
		return 1;

	auto moves = MoveGenerator::GenerateLegalMoves(board);
	long long ans = 0;
	for (auto move : moves)
	{
		// std::cout << depth << " " << move.ToString() << std::endl;
		board.ApplyMove(move);
		ans += perft(board, depth - 1);
		board.UnmakeMove();
	}
	// std::cout << board.ToString() << std::endl;
	return ans;
}

void PerftDivide(std::string fen, int depth)
{
	std::cout << "Running perft divided at depth " << depth << " with FEN " << fen << std::endl;

	Board board(fen);
	std::vector<Move> moves = MoveGenerator::GenerateLegalMoves(board);
	for (auto move : moves)
	{
		board.ApplyMove(move);

		long long res = perft(board, depth);
		std::cout << move.ToString() << ": " << res << std::endl;

		board.UnapplyMove();
	}
	std::cout << board.ToString() << std::endl;
}

bool RunPerftTest(std::string fen, int depth, std::vector<long long> expected)
{
	assert(depth <= expected.size());

	Board board(fen);
	bool success = true;

	std::cout << "Running perft at depth " << depth << " with FEN " << fen << std::endl;

	for (int i = 0; i < depth; i++)
	{
		auto start = std::chrono::high_resolution_clock::now();
		long long res = perft(board, i + 1);
		auto end = std::chrono::high_resolution_clock::now();

		auto timeMs = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
		success = res == expected[i] && success;

		std::cout << "Depth " << i + 1 << ": " << (res == expected[i] ? "OK" : "FAILED");
		std::cout << " - Nodes: " << res << "/Expected: " << expected[i];
		std::cout << " - Time: " << timeMs;
		std::cout << std::endl;
	}

	std::cout << "OVERALL: " << (success ? "OK" : "FAILED") << "\n"
			  << std::endl;
	return success;
}

bool temp = false;
void RunPerftSuite()
{
	RunPerftTest("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1", 4,
				 {20, 400, 8902, 197281, 4865609});
	RunPerftTest("r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - ", 3,
				 {48, 2039, 97862, 4085603, 193690690});
	RunPerftTest("8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1", 5,
				 {14, 191, 2812, 43238, 674624, 11030083});
	RunPerftTest("r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1", 4,
				 {6, 264, 9467, 422333, 15833292, 706045033});
	RunPerftTest("rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8", 4,
				 {44, 1486, 62379, 2103487});
}