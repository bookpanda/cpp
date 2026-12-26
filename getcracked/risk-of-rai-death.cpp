#include <algorithm>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <numeric>
#include <optional>
#include <vector>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

std::optional<int> secondsToEscape(int A, int B, int Z, const std::vector<int> &spawns,
                                   const std::vector<std::pair<int, int>> &teleports) {
    if (spawns.size() == 0 || std::all_of(spawns.begin(), spawns.end(), [B](int x) { return x == B; }))
        return 0;

    std::vector<int> positions(spawns.begin(), spawns.end());
    std::erase_if(positions, [B](int x) { return x >= B; });
    if (positions.empty()) {
        return 0;
    }

    std::cerr << "A: " << A << ", B: " << B << ", Z: " << Z << "\n";
    for (auto p : positions) {
        std::cerr << p << " ";
    }

    int bossPx = Z;
    int teleIdx = 0;
    int prevSumPos = std::accumulate(positions.begin(), positions.end(), 0);
    for (int time = 1;; ++time) {
        if (teleIdx < teleports.size() && teleports[teleIdx].first == time) {
            bossPx = teleports[teleIdx].second;
            bool shockwave = std::any_of(positions.begin(), positions.end(), [bossPx](int x) { return x == bossPx; });
            if (shockwave)
                return std::nullopt;
            ++teleIdx;
        }

        std::transform(positions.begin(), positions.end(), positions.begin(), [bossPx](int x) {
            if (x <= bossPx)
                return x;
            return x + 10;
        });
        std::erase_if(positions, [B](int x) { return x >= B; });

        if (positions.empty()) {
            return time;
        }

        int sumPos = std::accumulate(positions.begin(), positions.end(), 0);
        if (prevSumPos == sumPos && teleIdx == teleports.size())
            return std::nullopt;
        prevSumPos = sumPos;
    }

    return {};
}
