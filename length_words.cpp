// Independent threshold search specialized to the 7 x 7 board.
// Arguments: exact number of slides and minimum number of covered squares.
#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <iterator>
#include <vector>

using Mask = std::uint64_t;
constexpr int side = 7;
constexpr int squares = side * side;

struct Ray {
    int end;
    Mask cells;
};

std::array<std::array<std::vector<Ray>, side>, squares> rays;
int moveCount, threshold;
int lengths[squares], locations[squares + 1];
unsigned long long wordsTried = 0, partialPlacements = 0;

void makeRays() {
    for (int start = 0; start < squares; ++start) {
        for (int destination = 0; destination < squares; ++destination) {
            int x = start % side, y = start / side;
            int dx = destination % side - x, dy = destination / side - y;
            int length = std::max(std::abs(dx), std::abs(dy));
            if (length == 0 || (dx != 0 && dy != 0 && std::abs(dx) != std::abs(dy))) continue;
            dx /= length;
            dy /= length;
            Mask cells = 0;
            for (int j = 0; j < length; ++j) {
                x += dx;
                y += dy;
                cells |= Mask(1) << (x + side * y);
            }
            rays[start][length].push_back({destination, cells});
        }
    }
}

bool extend(int leftIndex, int rightIndex, Mask visited) {
    ++partialPlacements;
    if (leftIndex == 0 && rightIndex == moveCount) return true;

    Ray left[8], right[8];
    int leftCount = 0, rightCount = 0;
    if (leftIndex > 0) {
        for (Ray ray : rays[locations[leftIndex]][lengths[leftIndex - 1]]) {
            if ((ray.cells & visited) == 0) left[leftCount++] = ray;
        }
        if (leftCount == 0) return false;
    }
    if (rightIndex < moveCount) {
        for (Ray ray : rays[locations[rightIndex]][lengths[rightIndex]]) {
            if ((ray.cells & visited) == 0) right[rightCount++] = ray;
        }
        if (rightCount == 0) return false;
    }

    // Extending the end with fewer legal rays is only a choice of search order.
    if (leftIndex > 0 && (rightIndex == moveCount || leftCount <= rightCount)) {
        for (int i = 0; i < leftCount; ++i) {
            locations[leftIndex - 1] = left[i].end;
            if (extend(leftIndex - 1, rightIndex, visited | left[i].cells)) return true;
        }
    } else {
        for (int i = 0; i < rightCount; ++i) {
            locations[rightIndex + 1] = right[i].end;
            if (extend(leftIndex, rightIndex + 1, visited | right[i].cells)) return true;
        }
    }
    return false;
}

bool placeWord() {
    // A path and its reversal visit the same squares.
    if (std::lexicographical_compare(std::make_reverse_iterator(lengths + moveCount),
        std::make_reverse_iterator(lengths), lengths, lengths + moveCount)) return false;
    ++wordsTried;
    int cut = std::max_element(lengths, lengths + moveCount) - lengths;
    for (int start = 0; start < squares; ++start) {
        for (Ray ray : rays[start][lengths[cut]]) {
            int dx = ray.end % side - start % side;
            int dy = ray.end / side - start / side;
            // A square symmetry sends any oriented ray to east or southeast.
            if (dx <= 0 || (dy != 0 && dy != dx)) continue;
            locations[cut] = start;
            locations[cut + 1] = ray.end;
            if (extend(cut, cut + 1, ray.cells | (Mask(1) << start))) return true;
        }
    }
    return false;
}

bool tryWords(int lengthCount, int sum) {
    if (sum > squares - 1 || sum + (side - 1) * (moveCount - lengthCount) < threshold - 1)
        return false;
    if (lengthCount == moveCount) return sum >= threshold - 1 && placeWord();
    for (int v = 1; v < side; ++v) {
        if (lengthCount > 0 && std::abs(lengths[lengthCount - 1] - v) != 1) continue;
        lengths[lengthCount] = v;
        if (tryWords(lengthCount + 1, sum + v)) return true;
    }
    return false;
}

int main(int argc, char** argv) {
    if (argc != 3) return 2;
    moveCount = std::atoi(argv[1]);
    threshold = std::atoi(argv[2]);
    if (moveCount < 1 || moveCount >= squares || threshold < 1 || threshold > squares) return 2;
    makeRays();
    bool found = tryWords(0, 0);
    std::cout << moveCount << ' ' << threshold << (found ? " YES " : " NO ")
              << wordsTried << ' ' << partialPlacements;
    if (found) {
        for (int i = 0; i <= moveCount; ++i) std::cout << ' ' << locations[i];
    }
    std::cout << '\n';
}
