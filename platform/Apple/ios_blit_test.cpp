#include "ios_blit.h"
#include <cassert>

int main()
{
    uint8_t const source[] = {1, 2, 3, 4};
    uint32_t const palette[] = {0, 10, 20, 30, 40};
    uint32_t screen[20] = {};
    iosBlitIndexed<uint32_t>(screen, 4, 4, 20, source, 2, 2, palette);
    for (int y = 0; y < 4; ++y)
    {
        for (int x = 0; x < 4; ++x)
            assert(screen[y * 5 + x] == palette[source[y / 2 * 2 + x / 2]]);
        assert(screen[y * 5 + 4] == 0);
    }

    uint16_t small[3] = {};
    iosBlitIndexed<uint16_t>(small, 1, 2, 4, source, 2, 2, palette);
    assert(small[0] == 10 && small[1] == 0 && small[2] == 30);
    iosBlitIndexed<uint16_t>(small, 2, 1, 2, source, 2, 2, palette);
    assert(small[1] == 0);

    // Nine bytes fit two pixels but would misalign the next row.
    uint32_t guarded[4] = {99, 99, 99, 99};
    iosBlitIndexed<uint32_t>(guarded, 2, 1, 9, source, 2, 2, palette);
    assert(guarded[0] == 99 && guarded[1] == 99);
}
