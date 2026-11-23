# chess-engine

The goal is to make this a proper chess engine that has UCI support, in order to properly learn the C++ language. Currently has all of the game of chess implemented except for three-fold repetition and fifty move draws just because I don't care about those right now, alongside a performance test that is currently just used to check correctness.

Move generation is horrible and fails at depth=4 on some of the tests.

# Usage

Currently has support for two commands:

`chess-engine perft` runs the performance test suite and verifies it using the perft results from the chess programming wiki.

`chess-engine tui` lets you play against the current iteration of the bot, where the bot will play black.

Moves are inputed via algebraic chess notation, which you can learn about [here](<https://en.wikipedia.org/wiki/Algebraic_notation_(chess)>)

# Building

If you for some reason want to compile from source, CMake uses G++ from the MSYS2 collection, which I installed using [this tutorial](https://code.visualstudio.com/docs/cpp/config-mingw). Then just build using CMake.
