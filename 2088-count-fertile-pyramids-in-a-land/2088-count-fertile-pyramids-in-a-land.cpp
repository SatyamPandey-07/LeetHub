#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <emmintrin.h>
#include <vector>

using namespace std;

static constexpr int MAX_COLS = 1000;
static constexpr int SIMD_WIDTH = 16;

static int CountPyramidsDir(const vector<vector<int>>& grid, int start, int step) {
    const int m = grid.size();
    const size_t n = grid[0].size();
    assert(n >= 3 && n <= MAX_COLS);
    array<uint8_t, MAX_COLS + 2> prevBuffer, currBuffer;
    auto* prevH = prevBuffer.data();
    auto* currH = currBuffer.data();
    fill_n(prevH, n + 2, 0);
    currH[0] = currH[n + 1] = 0;
    const __m128i zero = _mm_setzero_si128();
    const __m128i one = _mm_set1_epi8(1);
    __m128i vectorTotal = zero;
    int total = 0;
    for (int t = 0, r = start; t < m; ++t, r += step) {
        const int* row = grid[r].data();
        size_t c = 0;
        for (; c + SIMD_WIDTH <= n; c += SIMD_WIDTH) {
            const __m128i left = _mm_loadu_si128(reinterpret_cast<const __m128i*>(prevH + c));
            const __m128i center = _mm_loadu_si128(reinterpret_cast<const __m128i*>(prevH + c + 1));
            const __m128i right = _mm_loadu_si128(reinterpret_cast<const __m128i*>(prevH + c + 2));
            const __m128i suppH = _mm_min_epu8(_mm_min_epu8(left, center), right);
            const __m128i first = _mm_packs_epi32(_mm_loadu_si128(reinterpret_cast<const __m128i*>(row + c)),_mm_loadu_si128(reinterpret_cast<const __m128i*>(row + c + 4)));
            const __m128i second = _mm_packs_epi32(_mm_loadu_si128(reinterpret_cast<const __m128i*>(row + c + 8)), _mm_loadu_si128(reinterpret_cast<const __m128i*>(row + c + 12)));
            const __m128i fertile = _mm_packus_epi16(first, second);
            const __m128i height = _mm_and_si128( _mm_add_epi8(suppH, one), _mm_sub_epi8(zero, fertile));
            _mm_storeu_si128(reinterpret_cast<__m128i*>(currH + c + 1), height);
            vectorTotal = _mm_add_epi64(vectorTotal, _mm_sad_epu8(height, fertile));
        }
        for (; c < n; ++c) {
            const int suppH = min({prevH[c], prevH[c + 1], prevH[c + 2]});
            const int fertile = row[c];
            const int height = fertile ? suppH + 1 : 0;
            currH[c + 1] = static_cast<uint8_t>(height);
            total += height - fertile;
        }
        swap(prevH, currH);
    }
    alignas(16) uint64_t sums[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(sums), vectorTotal);
    return total + static_cast<int>(sums[0] + sums[1]);
}

class Solution {
public:
    int countPyramids(vector<vector<int>>& grid) {
        const int m = grid.size(), n = grid[0].size();
        if (m < 2 || n < 3) return 0;
    return CountPyramidsDir(grid, m - 1, -1) + CountPyramidsDir(grid, 0, 1);
    }
};