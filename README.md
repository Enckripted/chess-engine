# chess-engine

A really bad engine that communicates via the Universal Chess Interface protocol. My first C++ project.

# Usage

If you want to use the engine via the command line, it is done through the following commands:

- `position [fen <fen> | startpos] moves <move1> <move2>...` sets a position for evaluation. For convinence (even thought this technically goes against UCI) position is saved between go commands so you can just do `position moves <yourmove>`.
- `go [depth <depth>]` has the engine find the "best move" in that position using a purely material evaluation. It does not update the board state because UCI does not require that, so you'll need to run the position command again.
  Since the bot isn't on Lichess yet, if you don't want to go via the command line you can download [Cute Chess] (http://github.com/cutechess/cutechess) to play against it. Run the executable from the releases, then go Tools > Settings > Engines and add the engine executable you downloaded from the release (command: chess-engine.exe, working directory: where you have it).

# Building

If you for some reason want to compile from source, CMake uses G++ from the MSYS2 collection, which I installed using [this tutorial](https://code.visualstudio.com/docs/cpp/config-mingw). Then just build using CMake.
