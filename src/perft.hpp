#include <string>
#include <vector>

void PerftDivide(std::string fen, int depth);
bool RunPerftTest(std::string fen, int depth, std::vector<long long> expected);
void RunPerftSuite();