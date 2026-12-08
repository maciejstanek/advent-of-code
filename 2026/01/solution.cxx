#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <array>
#include <ranges>
#include <utility>

auto parse(std::istream& input) -> std::vector<int> {
    std::vector<int> result;
    std::string line;
    while (std::getline(input, line)) {
        result.push_back(std::stoi(line));
    }
    return result;
}

auto main() -> int {
    const auto x = parse(std::cin);
    std::map<int, size_t> counts;
    for (auto val : x) {
       ++counts[val];
    }
    std::array<std::pair<int, size_t>, 3> top3;
    auto end_it = std::partial_sort_copy(
        counts.begin(), counts.end(),
        top3.begin(), top3.end(),
        [](const auto& a, const auto& b) {
            return a.second > b.second;
        });
    std::cout << std::ranges::fold_left(
            std::ranges::subrange(top3.begin(), end_it) | std::views::keys,
            1LL,
            std::multiplies<>{}) << '\n';
    std::array<std::pair<int, size_t>, 3> bottom3;
    auto end_it2 = std::partial_sort_copy(
        counts.begin(), counts.end(),
        bottom3.begin(), bottom3.end(),
        [](const auto& a, const auto& b) {
            return a.second < b.second;
        });
    std::cout << std::ranges::fold_left(
            std::ranges::subrange(bottom3.begin(), end_it2) | std::views::keys,
            1LL,
            std::multiplies<>{}) << '\n';
    return 0;
}
