// Forward threshold search on a rectangle with at most 63 squares.
// Arguments: height, width, exact number of slides, minimum coverage.
#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <vector>

using Mask = std::uint64_t;

struct Ray {
    Mask cells;
    int destination;
};

int height, width, maxLength, moveCount, target;
Mask boardMask, leftEdge, rightEdge;
std::vector<std::vector<std::vector<Ray>>> moves;
int minAdded[65][65], maxAdded[65][65], route[65];
unsigned long long calls = 0;

Mask neighbors(Mask cells) {
    Mask row = cells | ((cells & ~rightEdge) << 1) | ((cells & ~leftEdge) >> 1);
    return (row | (row << width) | (row >> width)) & boardMask;
}

bool search(int position, Mask visited, int previousLength, int depth, int covered) {
    ++calls;
    route[depth] = position;
    if (depth == moveCount) return covered >= target;

    int remaining = moveCount - depth;
    int minFuture = minAdded[previousLength][remaining];
    int maxFuture = maxAdded[previousLength][remaining];
    if (covered + maxFuture < target || covered + minFuture > height * width) return false;

    // Alternating step parities determine the parity of the sum still to come.
    int minimum = std::max(target - covered, minFuture);
    int parity = (remaining / 2 + (remaining % 2) * ((previousLength + 1) % 2)) % 2;
    if (minimum % 2 != parity) ++minimum;
    if (minimum > std::min(maxFuture, height * width - covered)) return false;

    // Every future unit step must stay in this eight-neighbor component.
    if (depth >= 3) {
        Mask available = boardMask ^ visited;
        Mask reached = Mask(1) << position;
        Mask old = 0;
        while (reached != old) {
            old = reached;
            reached |= neighbors(reached) & available;
        }
        if (__builtin_popcountll(reached) - 1 < minimum) return false;
    }

    for (int length : {previousLength + 1, previousLength - 1}) {
        if (length < 1 || length > maxLength) continue;
        for (const Ray& ray : moves[position][length]) {
            if ((ray.cells & visited) == 0 &&
                search(ray.destination, visited | ray.cells, length, depth + 1,
                       covered + length)) {
                return true;
            }
        }
    }
    return false;
}

void prepare() {
    maxLength = std::max(width, height) - 1;
    boardMask = (Mask(1) << (height * width)) - 1;
    for (int row = 0; row < height; ++row) {
        leftEdge |= Mask(1) << (width * row);
        rightEdge |= Mask(1) << (width * row + width - 1);
    }
    moves.resize(height * width, std::vector<std::vector<Ray>>(maxLength + 1));
    for (int start = 0; start < height * width; ++start) {
        for (int dx = -1; dx <= 1; ++dx) {
            for (int dy = -1; dy <= 1; ++dy) {
                if (dx == 0 && dy == 0) continue;
                Mask cells = 0;
                int x = start % width, y = start / width;
                for (int length = 1;; ++length) {
                    x += dx;
                    y += dy;
                    if (x < 0 || x >= width || y < 0 || y >= height) break;
                    int destination = y * width + x;
                    cells |= Mask(1) << destination;
                    moves[start][length].push_back({cells, destination});
                }
            }
        }
    }

    // Extremal continuation lengths when collisions and board location are ignored.
    for (int remaining = 1; remaining <= moveCount; ++remaining) {
        for (int last = 1; last <= maxLength; ++last) {
            minAdded[last][remaining] = 999999;
            maxAdded[last][remaining] = -999999;
            for (int next : {last - 1, last + 1}) {
                if (next < 1 || next > maxLength) continue;
                minAdded[last][remaining] = std::min(minAdded[last][remaining],
                    next + minAdded[next][remaining - 1]);
                maxAdded[last][remaining] = std::max(maxAdded[last][remaining],
                    next + maxAdded[next][remaining - 1]);
            }
        }
    }
}

int main(int argc, char** argv) {
    if (argc != 5) return 2;
    height = std::atoi(argv[1]);
    width = std::atoi(argv[2]);
    moveCount = std::atoi(argv[3]);
    target = std::atoi(argv[4]);
    if (height < 1 || width < 1 || height > 63 || width > 63 ||
        height * width > 63 || moveCount < 1 || moveCount >= height * width ||
        target < 1 || target > height * width) return 2;
    prepare();

    for (int start = 0; start < height * width; ++start) {
        int x = start % width, y = start / width;
        // Reflections about the two axes and, on a square, its diagonal.
        if (x > width - 1 - x || y > height - 1 - y || (height == width && y > x)) continue;
        route[0] = start;
        for (int length = maxLength; length >= 1; --length) {
            for (const Ray& ray : moves[start][length]) {
                Mask visited = (Mask(1) << start) | ray.cells;
                if (search(ray.destination, visited, length, 1, length + 1)) {
                    std::cout << moveCount << ' ' << target << " YES " << calls;
                    for (int k = 0; k <= moveCount; ++k) std::cout << ' ' << route[k];
                    std::cout << '\n';
                    return 0;
                }
            }
        }
    }
    std::cout << moveCount << ' ' << target << " NO " << calls << '\n';
}
