# chess-engine

The goal is to make this a proper chess engine that has UCI support, in order to properly learn the C++ language. Currently has all of the game of chess implemented except for three-fold repetition and fifty move draws just because I don't care about those right now, alongside a performance test that is currently just used to check correctness.

Move generation is horrible and fails at depth=4 on some of the tests.

# Usage

Currently has support for two commands:

`chess-engine perft` runs the performance test suite and verifies it using the perft results from the chess programming wiki.

`chess-engine tui` lets you play against the current iteration of the bot, where the bot will play black.

Being able to input moves through algebraic notation is something I plan on adding but once again, I ran out of time. You have to instead use [UCI notation](https://en.wikipedia.org/wiki/Universal_Chess_Interface), where every move follows the format start square, end square, and promotion (if applicable) concatenated together without spaces.

# Building

If you for some reason want to compile from source, CMake uses G++ from the MSYS2 collection, which I installed using [this tutorial](https://code.visualstudio.com/docs/cpp/config-mingw). Then just build using CMake.
