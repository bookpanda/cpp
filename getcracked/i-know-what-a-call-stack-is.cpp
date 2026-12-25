#include <algorithm>
#include <string>
#include <vector>

// Write your solution here
// C++26 using GCC 16.2
// Debug with std::cerr or std::clog.
// !!! IMPORTANT !!!
// 99% of headers are pre-compiled for you server-side.
// If your submission fails to compile due to a missing header, add it to your submission.

// DO NOT CHANGE THESE STRUCTS.
enum class Kind {
    Begin,
    End,
};

struct Event {
    Kind Type;
    double Elapsed;
    std::string Method;
};

using Events = std::vector<Event>;

struct Sample {
    double Elapsed;
    std::vector<std::string> Stack;
};

using Samples = std::vector<Sample>;

Events GenerateEvents(const Samples &samples) {
    // Implement your solution here.
    if (samples.empty())
        return {};

    Events events{};
    const auto firstSample = samples.at(0);
    for (const auto &method : firstSample.Stack) {
        events.push_back({Kind::Begin, firstSample.Elapsed, method});
    }

    for (size_t i{1}; i < samples.size(); ++i) {
        const auto &prevStack = samples.at(i - 1).Stack;
        const auto &currStack = samples.at(i).Stack;
        auto [prevIter, currIter] = std::mismatch(prevStack.begin(), prevStack.end(), currStack.begin());

        for (auto it = std::prev(prevStack.end()); it >= prevIter; --it) {
            events.push_back({Kind::End, samples[i].Elapsed, *it});
            // std::cerr << "End " << samples[i].Elapsed << " " << *it << "\n";
        }

        for (auto it = currIter; it != currStack.end(); ++it) {
            events.push_back({Kind::Begin, samples[i].Elapsed, *it});
            // std::cerr << "Begin " << samples[i].Elapsed << " " << *it << "\n";
        }
    }

    return events;
}
