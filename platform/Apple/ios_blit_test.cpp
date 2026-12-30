#include "ios_blit.h"
#include <cassert>
#include <vector>

static void checkIPadRows(int width, int height, int sw, int sh)
{
    // Give each source row a different phase so a stride error is visible.
    std::vector<uint8_t> src(sw * sh);
    uint32_t colors[256];
    for (int i = 0; i < 256; ++i)
        colors[i] = 0xff000000u | i;
    for (int y = 0; y < sh; ++y)
        for (int x = 0; x < sw; ++x)
            src[y * sw + x] = (x + 17 * y) & 255;

    int const stride = (width + 15) & ~15;
    std::vector<uint32_t> out(stride * height, 0);
    iosBlitIndexed<uint32_t>(out.data(), width, height, stride * 4,
                             src.data(), sw, sh, colors);
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
            assert(out[y * stride + x] == colors[(x * sw / width + 17 * (y * sh / height)) & 255]);
        for (int x = width; x < stride; ++x)
            assert(out[y * stride + x] == 0);
    }
}

int main()
{
    checkIPadRows(1366, 1024, 1600, 1200);
    checkIPadRows(2732, 2048, 800, 600);
    checkIPadRows(1376, 1032, 1600, 1200);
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
