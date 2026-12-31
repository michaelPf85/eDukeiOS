#pragma once
#include <stdint.h>
#include <stddef.h>

// SDL pitch is in bytes and can include padding after each visible row.
template<typename Pixel>
inline void iosBlitIndexed(void *pixels, int width, int height, int pitch,
                           uint8_t const *src, int sw, int sh, uint32_t const *palette)
{
    if (!pixels || !src || width <= 0 || height <= 0 || sw <= 0 || sh <= 0 ||
        pitch < width * (int64_t)sizeof(Pixel) || pitch % sizeof(Pixel))
        return;

    for (int y = 0; y < height; ++y)
    {
        auto *row = reinterpret_cast<Pixel *>(static_cast<uint8_t *>(pixels) + (size_t)y * pitch);
        auto const *line = src + (size_t)((int64_t)y * sh / height) * sw;
        for (int x = 0; x < width; ++x)
            row[x] = static_cast<Pixel>(palette[line[(int64_t)x * sw / width]]);
    }
}
