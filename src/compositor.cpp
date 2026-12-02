// ============================================================================
// SurShell: Sovereign Clean-Room Modern ISO C++23 Desktop Shell for MicaNT
// (src/compositor.cpp)
// ============================================================================

#include "surshell/compositor.hpp"
#include <cstring>
#include <fstream>
#include <iostream>

namespace surshell {

namespace {

// Standard embedded 8x8 font glyphs (ASCII 32 to 126)
// Clean-room authored proportional/monospace 8x8 dot matrix font.
constexpr uint8_t FONT_8X8[95][8] = {
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, // 32 ' '
    {0x18, 0x3C, 0x3C, 0x18, 0x18, 0x00, 0x18, 0x00}, // 33 '!'
    {0x66, 0x66, 0x24, 0x00, 0x00, 0x00, 0x00, 0x00}, // 34 '"'
    {0x6C, 0x6C, 0xFE, 0x6C, 0xFE, 0x6C, 0x6C, 0x00}, // 35 '#'
    {0x18, 0x3E, 0x60, 0x3C, 0x06, 0x7C, 0x18, 0x00}, // 36 '$'
    {0x00, 0x66, 0xA6, 0xD8, 0x1B, 0x65, 0x66, 0x00}, // 37 '%'
    {0x38, 0x6C, 0x38, 0x76, 0xDC, 0xCC, 0x76, 0x00}, // 38 '&'
    {0x30, 0x30, 0x60, 0x00, 0x00, 0x00, 0x00, 0x00}, // 39 '''
    {0x0C, 0x18, 0x30, 0x30, 0x30, 0x18, 0x0C, 0x00}, // 40 '('
    {0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x18, 0x30, 0x00}, // 41 ')'
    {0x00, 0x66, 0x3C, 0xFF, 0x3C, 0x66, 0x00, 0x00}, // 42 '*'
    {0x00, 0x18, 0x18, 0x7E, 0x18, 0x18, 0x00, 0x00}, // 43 '+'
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x30}, // 44 ','
    {0x00, 0x00, 0x00, 0x7E, 0x00, 0x00, 0x00, 0x00}, // 45 '-'
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x18, 0x18, 0x00}, // 46 '.'
    {0x06, 0x0C, 0x18, 0x30, 0x60, 0xC0, 0x80, 0x00}, // 47 '/'
    {0x3C, 0x66, 0x6E, 0x76, 0x66, 0x66, 0x3C, 0x00}, // 48 '0'
    {0x18, 0x38, 0x18, 0x18, 0x18, 0x18, 0x7E, 0x00}, // 49 '1'
    {0x3C, 0x66, 0x06, 0x0C, 0x18, 0x30, 0x7E, 0x00}, // 50 '2'
    {0x3C, 0x66, 0x06, 0x1C, 0x06, 0x66, 0x3C, 0x00}, // 51 '3'
    {0x0C, 0x1C, 0x34, 0x64, 0x7E, 0x04, 0x04, 0x00}, // 52 '4'
    {0x7E, 0x60, 0x7C, 0x06, 0x06, 0x66, 0x3C, 0x00}, // 53 '5'
    {0x3C, 0x66, 0x60, 0x7C, 0x66, 0x66, 0x3C, 0x00}, // 54 '6'
    {0x7E, 0x06, 0x0C, 0x18, 0x30, 0x30, 0x30, 0x00}, // 55 '7'
    {0x3C, 0x66, 0x66, 0x3C, 0x66, 0x66, 0x3C, 0x00}, // 56 '8'
    {0x3C, 0x66, 0x66, 0x3E, 0x06, 0x66, 0x3C, 0x00}, // 57 '9'
    {0x00, 0x18, 0x18, 0x00, 0x18, 0x18, 0x00, 0x00}, // 58 ':'
    {0x00, 0x18, 0x18, 0x00, 0x18, 0x18, 0x30, 0x00}, // 59 ';'
    {0x06, 0x0C, 0x18, 0x30, 0x18, 0x0C, 0x06, 0x00}, // 60 '<'
    {0x00, 0x00, 0x7E, 0x00, 0x7E, 0x00, 0x00, 0x00}, // 61 '='
    {0x60, 0x30, 0x18, 0x0C, 0x18, 0x30, 0x60, 0x00}, // 62 '>'
    {0x3C, 0x66, 0x06, 0x0C, 0x18, 0x00, 0x18, 0x00}, // 63 '?'
    {0x3C, 0x42, 0x99, 0xA5, 0xA5, 0x99, 0x42, 0x3C}, // 64 '@'
    {0x18, 0x3C, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x00}, // 65 'A'
    {0x7C, 0x66, 0x66, 0x7C, 0x66, 0x66, 0x7C, 0x00}, // 66 'B'
    {0x3C, 0x66, 0x60, 0x60, 0x60, 0x66, 0x3C, 0x00}, // 67 'C'
    {0x78, 0x6C, 0x66, 0x66, 0x66, 0x6C, 0x78, 0x00}, // 68 'D'
    {0x7E, 0x60, 0x60, 0x7C, 0x60, 0x60, 0x7E, 0x00}, // 69 'E'
    {0x7E, 0x60, 0x60, 0x7C, 0x60, 0x60, 0x60, 0x00}, // 70 'F'
    {0x3C, 0x66, 0x60, 0x6E, 0x66, 0x66, 0x3E, 0x00}, // 71 'G'
    {0x66, 0x66, 0x66, 0x7E, 0x66, 0x66, 0x66, 0x00}, // 72 'H'
    {0x3C, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00}, // 73 'I'
    {0x0E, 0x06, 0x06, 0x06, 0x06, 0x66, 0x3C, 0x00}, // 74 'J'
    {0x66, 0x6C, 0x78, 0x70, 0x78, 0x6C, 0x66, 0x00}, // 75 'K'
    {0x60, 0x60, 0x60, 0x60, 0x60, 0x60, 0x7E, 0x00}, // 76 'L'
    {0x63, 0x77, 0x7F, 0x6B, 0x63, 0x63, 0x63, 0x00}, // 77 'M'
    {0x66, 0x76, 0x7E, 0x7E, 0x6E, 0x66, 0x66, 0x00}, // 78 'N'
    {0x3C, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00}, // 79 'O'
    {0x7C, 0x66, 0x66, 0x7C, 0x60, 0x60, 0x60, 0x00}, // 80 'P'
    {0x3C, 0x66, 0x66, 0x66, 0x66, 0x6E, 0x3C, 0x06}, // 81 'Q'
    {0x7C, 0x66, 0x66, 0x7C, 0x78, 0x6C, 0x66, 0x00}, // 82 'R'
    {0x3C, 0x66, 0x60, 0x3C, 0x06, 0x66, 0x3C, 0x00}, // 83 'S'
    {0x7E, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00}, // 84 'T'
    {0x66, 0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x00}, // 85 'U'
    {0x66, 0x66, 0x66, 0x66, 0x66, 0x3C, 0x18, 0x00}, // 86 'V'
    {0x63, 0x63, 0x63, 0x6B, 0x7F, 0x77, 0x63, 0x00}, // 87 'W'
    {0x66, 0x66, 0x3C, 0x18, 0x3C, 0x66, 0x66, 0x00}, // 88 'X'
    {0x66, 0x66, 0x66, 0x3C, 0x18, 0x18, 0x18, 0x00}, // 89 'Y'
    {0x7E, 0x06, 0x0C, 0x18, 0x30, 0x60, 0x7E, 0x00}, // 90 'Z'
    {0x3C, 0x30, 0x30, 0x30, 0x30, 0x30, 0x3C, 0x00}, // 91 '['
    {0xC0, 0x60, 0x30, 0x18, 0x0C, 0x06, 0x02, 0x00}, // 92 '\'
    {0x3C, 0x0C, 0x0C, 0x0C, 0x0C, 0x0C, 0x3C, 0x00}, // 93 ']'
    {0x18, 0x3C, 0x66, 0x00, 0x00, 0x00, 0x00, 0x00}, // 94 '^'
    {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF}, // 95 '_'
    {0x30, 0x18, 0x0C, 0x00, 0x00, 0x00, 0x00, 0x00}, // 96 '`'
    {0x00, 0x00, 0x3C, 0x06, 0x3E, 0x66, 0x3B, 0x00}, // 97 'a'
    {0x60, 0x60, 0x7C, 0x66, 0x66, 0x66, 0x7C, 0x00}, // 98 'b'
    {0x00, 0x00, 0x3C, 0x66, 0x60, 0x66, 0x3C, 0x00}, // 99 'c'
    {0x06, 0x06, 0x3E, 0x66, 0x66, 0x66, 0x3E, 0x00}, // 100 'd'
    {0x00, 0x00, 0x3C, 0x66, 0x7E, 0x60, 0x3C, 0x00}, // 101 'e'
    {0x1C, 0x30, 0x7C, 0x30, 0x30, 0x30, 0x30, 0x00}, // 102 'f'
    {0x00, 0x00, 0x3E, 0x66, 0x66, 0x3E, 0x06, 0x3C}, // 103 'g'
    {0x60, 0x60, 0x7C, 0x66, 0x66, 0x66, 0x66, 0x00}, // 104 'h'
    {0x18, 0x00, 0x38, 0x18, 0x18, 0x18, 0x3C, 0x00}, // 105 'i'
    {0x06, 0x00, 0x0E, 0x06, 0x06, 0x66, 0x3C, 0x00}, // 106 'j'
    {0x60, 0x60, 0x66, 0x6C, 0x78, 0x6C, 0x66, 0x00}, // 107 'k'
    {0x38, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3C, 0x00}, // 108 'l'
    {0x00, 0x00, 0x66, 0x7F, 0x7F, 0x6B, 0x63, 0x00}, // 109 'm'
    {0x00, 0x00, 0x7C, 0x66, 0x66, 0x66, 0x66, 0x00}, // 110 'n'
    {0x00, 0x00, 0x3C, 0x66, 0x66, 0x66, 0x3C, 0x00}, // 111 'o'
    {0x00, 0x00, 0x7C, 0x66, 0x66, 0x7C, 0x60, 0x60}, // 112 'p'
    {0x00, 0x00, 0x3E, 0x66, 0x66, 0x3E, 0x06, 0x06}, // 113 'q'
    {0x00, 0x00, 0x7C, 0x66, 0x60, 0x60, 0x60, 0x00}, // 114 'r'
    {0x00, 0x00, 0x3E, 0x60, 0x3C, 0x06, 0x7C, 0x00}, // 115 's'
    {0x18, 0x18, 0x7E, 0x18, 0x18, 0x18, 0x0E, 0x00}, // 116 't'
    {0x00, 0x00, 0x66, 0x66, 0x66, 0x66, 0x3B, 0x00}, // 117 'u'
    {0x00, 0x00, 0x66, 0x66, 0x66, 0x3C, 0x18, 0x00}, // 118 'v'
    {0x00, 0x00, 0x63, 0x6B, 0x7F, 0x3E, 0x36, 0x00}, // 119 'w'
    {0x00, 0x00, 0x66, 0x3C, 0x18, 0x3C, 0x66, 0x00}, // 120 'x'
    {0x00, 0x00, 0x66, 0x66, 0x66, 0x3E, 0x06, 0x3C}, // 121 'y'
    {0x00, 0x00, 0x7E, 0x0C, 0x18, 0x30, 0x7E, 0x00}, // 122 'z'
    {0x0E, 0x18, 0x18, 0x70, 0x18, 0x18, 0x0E, 0x00}, // 123 '{'
    {0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x18, 0x00}, // 124 '|'
    {0x70, 0x18, 0x18, 0x0E, 0x18, 0x18, 0x70, 0x00}, // 125 '}'
    {0x36, 0x5C, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}  // 126 '~'
};

} // anonymous namespace

namespace {
constexpr uint32_t kMaxSurfaceDimension = 16384u;
constexpr uint64_t kMaxSurfacePixels = 64ULL * 1024ULL * 1024ULL; // 64M pixels (~256 MB cap)
}

Surface::Surface(uint32_t width, uint32_t height, Color fill) {
    resize(width, height, fill);
}

void Surface::resize(uint32_t width, uint32_t height, Color fill) {
    if (width == 0 || height == 0 || width > kMaxSurfaceDimension || height > kMaxSurfaceDimension ||
        static_cast<uint64_t>(width) * static_cast<uint64_t>(height) > kMaxSurfacePixels) {
        width_ = 0;
        height_ = 0;
        pixels_.clear();
        return;
    }
    width_ = width;
    height_ = height;
    pixels_.assign(static_cast<size_t>(width) * static_cast<size_t>(height), fill.toBgra());
}

void Surface::clear(Color color) noexcept {
    const uint32_t val = color.toBgra();
    std::fill(pixels_.begin(), pixels_.end(), val);
}

void Surface::putPixel(int32_t x, int32_t y, Color color) noexcept {
    if (x < 0 || x >= static_cast<int32_t>(width_) ||
        y < 0 || y >= static_cast<int32_t>(height_)) {
        return;
    }
    const size_t idx = static_cast<size_t>(y) * width_ + static_cast<size_t>(x);
    if (color.a == 255) {
        pixels_[idx] = color.toBgra();
    } else if (color.a > 0) {
        Color dst = getPixel(x, y);
        pixels_[idx] = color.blendOver(dst).toBgra();
    }
}

Color Surface::getPixel(int32_t x, int32_t y) const noexcept {
    if (x < 0 || x >= static_cast<int32_t>(width_) ||
        y < 0 || y >= static_cast<int32_t>(height_)) {
        return Color{0, 0, 0, 0};
    }
    const uint32_t val = pixels_[static_cast<size_t>(y) * width_ + static_cast<size_t>(x)];
    return Color{
        static_cast<uint8_t>((val >> 16) & 0xFF),
        static_cast<uint8_t>((val >> 8) & 0xFF),
        static_cast<uint8_t>(val & 0xFF),
        static_cast<uint8_t>((val >> 24) & 0xFF)
    };
}

void Surface::fillRect(Rect rect, Color color) noexcept {
    if (rect.empty() || width_ == 0 || height_ == 0) return;
    const int64_t xStart64 = std::max<int64_t>(0, rect.x);
    const int64_t yStart64 = std::max<int64_t>(0, rect.y);
    const int64_t xEnd64 = std::min<int64_t>(static_cast<int64_t>(width_), rect.right64());
    const int64_t yEnd64 = std::min<int64_t>(static_cast<int64_t>(height_), rect.bottom64());

    if (xEnd64 <= xStart64 || yEnd64 <= yStart64) return;
    const int32_t xStart = static_cast<int32_t>(xStart64);
    const int32_t yStart = static_cast<int32_t>(yStart64);
    const int32_t xEnd = static_cast<int32_t>(xEnd64);
    const int32_t yEnd = static_cast<int32_t>(yEnd64);

    if (color.a == 255) {
        const uint32_t val = color.toBgra();
        for (int32_t y = yStart; y < yEnd; ++y) {
            uint32_t* row = &pixels_[static_cast<size_t>(y) * width_ + static_cast<size_t>(xStart)];
            std::fill_n(row, xEnd - xStart, val);
        }
    } else if (color.a > 0) {
        for (int32_t y = yStart; y < yEnd; ++y) {
            for (int32_t x = xStart; x < xEnd; ++x) {
                putPixel(x, y, color);
            }
        }
    }
}

void Surface::drawRect(Rect rect, Color color) noexcept {
    if (rect.empty() || width_ == 0 || height_ == 0) return;
    const int64_t rightEdge = rect.right64() - 1;
    const int64_t bottomEdge = rect.bottom64() - 1;
    fillRect(Rect{rect.x, rect.y, rect.width, 1}, color);
    if (bottomEdge >= 0 && bottomEdge < static_cast<int64_t>(height_)) {
        fillRect(Rect{rect.x, static_cast<int32_t>(bottomEdge), rect.width, 1}, color);
    }
    fillRect(Rect{rect.x, rect.y, 1, rect.height}, color);
    if (rightEdge >= 0 && rightEdge < static_cast<int64_t>(width_)) {
        fillRect(Rect{static_cast<int32_t>(rightEdge), rect.y, 1, rect.height}, color);
    }
}

void Surface::drawVerticalGradient(Rect rect, Color top, Color bottom) noexcept {
    if (rect.empty() || width_ == 0 || height_ == 0) return;
    const int64_t xStart64 = std::max<int64_t>(0, rect.x);
    const int64_t yStart64 = std::max<int64_t>(0, rect.y);
    const int64_t xEnd64 = std::min<int64_t>(static_cast<int64_t>(width_), rect.right64());
    const int64_t yEnd64 = std::min<int64_t>(static_cast<int64_t>(height_), rect.bottom64());

    if (xEnd64 <= xStart64 || yEnd64 <= yStart64) return;
    const int32_t xStart = static_cast<int32_t>(xStart64);
    const int32_t yStart = static_cast<int32_t>(yStart64);
    const int32_t xEnd = static_cast<int32_t>(xEnd64);
    const int32_t yEnd = static_cast<int32_t>(yEnd64);

    for (int32_t y = yStart; y < yEnd; ++y) {
        const float t = static_cast<float>(static_cast<int64_t>(y) - static_cast<int64_t>(rect.y)) / static_cast<float>(rect.height);
        const Color rowColor = Color::lerp(top, bottom, t);
        const uint32_t val = rowColor.toBgra();
        uint32_t* row = &pixels_[static_cast<size_t>(y) * width_ + static_cast<size_t>(xStart)];
        std::fill_n(row, xEnd - xStart, val);
    }
}

void Surface::drawHorizontalGradient(Rect rect, Color left, Color right) noexcept {
    if (rect.empty() || width_ == 0 || height_ == 0) return;
    const int64_t xStart64 = std::max<int64_t>(0, rect.x);
    const int64_t yStart64 = std::max<int64_t>(0, rect.y);
    const int64_t xEnd64 = std::min<int64_t>(static_cast<int64_t>(width_), rect.right64());
    const int64_t yEnd64 = std::min<int64_t>(static_cast<int64_t>(height_), rect.bottom64());

    if (xEnd64 <= xStart64 || yEnd64 <= yStart64) return;
    const int32_t xStart = static_cast<int32_t>(xStart64);
    const int32_t yStart = static_cast<int32_t>(yStart64);
    const int32_t xEnd = static_cast<int32_t>(xEnd64);
    const int32_t yEnd = static_cast<int32_t>(yEnd64);

    for (int32_t x = xStart; x < xEnd; ++x) {
        const float t = static_cast<float>(static_cast<int64_t>(x) - static_cast<int64_t>(rect.x)) / static_cast<float>(rect.width);
        const Color col = Color::lerp(left, right, t);
        for (int32_t y = yStart; y < yEnd; ++y) {
            putPixel(x, y, col);
        }
    }
}

void Surface::drawRoundedRect(Rect rect, int32_t radius, Color color, bool filled) noexcept {
    if (rect.empty() || width_ == 0 || height_ == 0) return;
    const Rect surfRect{0, 0, static_cast<int32_t>(width_), static_cast<int32_t>(height_)};
    if (!rect.intersects(surfRect)) return;

    const int32_t maxSurfaceR = static_cast<int32_t>(std::min<uint32_t>(std::max(width_, height_), 4096u));
    radius = std::clamp(radius, 0, std::min(std::min(rect.width, rect.height) / 2, maxSurfaceR));

    if (radius <= 0) {
        if (filled) fillRect(rect, color);
        else drawRect(rect, color);
        return;
    }

    auto putChecked = [&](int64_t px, int64_t py) {
        if (px >= 0 && px < static_cast<int64_t>(width_) && py >= 0 && py < static_cast<int64_t>(height_)) {
            putPixel(static_cast<int32_t>(px), static_cast<int32_t>(py), color);
        }
    };

    const int64_t r64 = static_cast<int64_t>(radius);
    const int64_t rx = static_cast<int64_t>(rect.x);
    const int64_t ry = static_cast<int64_t>(rect.y);
    const int64_t rr = rect.right64();
    const int64_t rb = rect.bottom64();

    if (filled) {
        // Center rectangle
        fillRect(Rect{rect.x, satAdd32(rect.y, radius), rect.width, std::max(0, rect.height - radius * 2)}, color);
        // Top and bottom slabs
        fillRect(Rect{satAdd32(rect.x, radius), rect.y, std::max(0, rect.width - radius * 2), radius}, color);
        const int64_t botSlabY = rb - r64;
        if (botSlabY < static_cast<int64_t>(height_) && botSlabY + r64 > 0) {
            fillRect(Rect{satAdd32(rect.x, radius), clampToInt32(botSlabY), std::max(0, rect.width - radius * 2), radius}, color);
        }

        // Four corner circles (int64_t math avoids dx*dx overflow UB)
        const int64_t rSq = r64 * r64;
        for (int64_t cy = 0; cy < r64; ++cy) {
            for (int64_t cx = 0; cx < r64; ++cx) {
                const int64_t dx = r64 - cx - 1;
                const int64_t dy = r64 - cy - 1;
                if ((dx * dx + dy * dy) <= rSq) {
                    putChecked(rx + cx, ry + cy);             // Top-Left
                    putChecked(rr - 1 - cx, ry + cy);         // Top-Right
                    putChecked(rx + cx, rb - 1 - cy);         // Bottom-Left
                    putChecked(rr - 1 - cx, rb - 1 - cy);     // Bottom-Right
                }
            }
        }
    } else {
        // Outline mode
        fillRect(Rect{satAdd32(rect.x, radius), rect.y, std::max(0, rect.width - radius * 2), 1}, color);
        if (rb - 1 >= 0 && rb - 1 < static_cast<int64_t>(height_)) {
            fillRect(Rect{satAdd32(rect.x, radius), static_cast<int32_t>(rb - 1), std::max(0, rect.width - radius * 2), 1}, color);
        }
        fillRect(Rect{rect.x, satAdd32(rect.y, radius), 1, std::max(0, rect.height - radius * 2)}, color);
        if (rr - 1 >= 0 && rr - 1 < static_cast<int64_t>(width_)) {
            fillRect(Rect{static_cast<int32_t>(rr - 1), satAdd32(rect.y, radius), 1, std::max(0, rect.height - radius * 2)}, color);
        }
    }
}

void Surface::drawDropShadow(Rect rect, int32_t radius, float opacity) noexcept {
    if (radius <= 0 || opacity <= 0.0f || rect.empty() || width_ == 0 || height_ == 0) return;
    radius = std::clamp(radius, 1, 64);

    for (int32_t r = radius; r >= 1; --r) {
        const float falloff = std::pow(1.0f - (static_cast<float>(r) / static_cast<float>(radius)), 1.5f);
        const auto alpha = static_cast<uint8_t>(std::clamp(opacity * falloff * 255.0f, 0.0f, 255.0f));
        if (alpha == 0) continue;

        Rect shadowLayer = rect.inflate(r, r).offset(0, r / 2);
        drawRoundedRect(shadowLayer, 8 + r, Color{0, 0, 0, alpha}, false);
    }
}

void Surface::applyBoxBlur(Rect area, int32_t radius) noexcept {
    if (radius <= 0 || width_ == 0 || height_ == 0) return;
    const Rect bounds = area.intersectWith(Rect{0, 0, static_cast<int32_t>(width_), static_cast<int32_t>(height_)});
    if (bounds.empty()) return;

    radius = std::clamp(radius, 1, 32);
    const uint32_t winSize = static_cast<uint32_t>(2 * radius + 1);

    // Scratch buffer for horizontal intermediate pass
    std::vector<uint32_t> temp(static_cast<size_t>(bounds.width) * static_cast<size_t>(bounds.height));

    // Pass 1: Horizontal box blur (from pixels_ into temp)
    for (int32_t y = 0; y < bounds.height; ++y) {
        const int32_t srcY = bounds.y + y;
        const size_t rowOffset = static_cast<size_t>(srcY) * width_;

        uint32_t sumR = 0, sumG = 0, sumB = 0, sumA = 0;

        for (int32_t dx = -radius; dx <= radius; ++dx) {
            const int32_t sampleX = std::clamp(bounds.x + dx, 0, static_cast<int32_t>(width_ - 1));
            const uint32_t p = pixels_[rowOffset + static_cast<size_t>(sampleX)];
            sumR += (p >> 16) & 0xFF;
            sumG += (p >> 8) & 0xFF;
            sumB += p & 0xFF;
            sumA += (p >> 24) & 0xFF;
        }

        for (int32_t x = 0; x < bounds.width; ++x) {
            const int32_t curX = bounds.x + x;
            const uint8_t avgR = static_cast<uint8_t>(sumR / winSize);
            const uint8_t avgG = static_cast<uint8_t>(sumG / winSize);
            const uint8_t avgB = static_cast<uint8_t>(sumB / winSize);
            const uint8_t avgA = static_cast<uint8_t>(sumA / winSize);

            temp[static_cast<size_t>(y) * bounds.width + static_cast<size_t>(x)] =
                (static_cast<uint32_t>(avgA) << 24) |
                (static_cast<uint32_t>(avgR) << 16) |
                (static_cast<uint32_t>(avgG) << 8)  |
                static_cast<uint32_t>(avgB);

            const int32_t remX = std::clamp(curX - radius, 0, static_cast<int32_t>(width_ - 1));
            const int32_t addX = std::clamp(curX + radius + 1, 0, static_cast<int32_t>(width_ - 1));

            const uint32_t pRem = pixels_[rowOffset + static_cast<size_t>(remX)];
            const uint32_t pAdd = pixels_[rowOffset + static_cast<size_t>(addX)];

            sumR += ((pAdd >> 16) & 0xFF) - ((pRem >> 16) & 0xFF);
            sumG += ((pAdd >> 8) & 0xFF) - ((pRem >> 8) & 0xFF);
            sumB += (pAdd & 0xFF) - (pRem & 0xFF);
            sumA += ((pAdd >> 24) & 0xFF) - ((pRem >> 24) & 0xFF);
        }
    }

    // Pass 2: Vertical box blur (from temp back into pixels_)
    for (int32_t x = 0; x < bounds.width; ++x) {
        const int32_t dstX = bounds.x + x;

        uint32_t sumR = 0, sumG = 0, sumB = 0, sumA = 0;

        for (int32_t dy = -radius; dy <= radius; ++dy) {
            const int32_t sampleY = std::clamp(dy, 0, bounds.height - 1);
            const uint32_t p = temp[static_cast<size_t>(sampleY) * bounds.width + static_cast<size_t>(x)];
            sumR += (p >> 16) & 0xFF;
            sumG += (p >> 8) & 0xFF;
            sumB += p & 0xFF;
            sumA += (p >> 24) & 0xFF;
        }

        for (int32_t y = 0; y < bounds.height; ++y) {
            const int32_t dstY = bounds.y + y;
            const uint8_t avgR = static_cast<uint8_t>(sumR / winSize);
            const uint8_t avgG = static_cast<uint8_t>(sumG / winSize);
            const uint8_t avgB = static_cast<uint8_t>(sumB / winSize);
            const uint8_t avgA = static_cast<uint8_t>(sumA / winSize);

            pixels_[static_cast<size_t>(dstY) * width_ + static_cast<size_t>(dstX)] =
                (static_cast<uint32_t>(avgA) << 24) |
                (static_cast<uint32_t>(avgR) << 16) |
                (static_cast<uint32_t>(avgG) << 8)  |
                static_cast<uint32_t>(avgB);

            const int32_t remY = std::clamp(y - radius, 0, bounds.height - 1);
            const int32_t addY = std::clamp(y + radius + 1, 0, bounds.height - 1);

            const uint32_t pRem = temp[static_cast<size_t>(remY) * bounds.width + static_cast<size_t>(x)];
            const uint32_t pAdd = temp[static_cast<size_t>(addY) * bounds.width + static_cast<size_t>(x)];

            sumR += ((pAdd >> 16) & 0xFF) - ((pRem >> 16) & 0xFF);
            sumG += ((pAdd >> 8) & 0xFF) - ((pRem >> 8) & 0xFF);
            sumB += (pAdd & 0xFF) - (pRem & 0xFF);
            sumA += ((pAdd >> 24) & 0xFF) - ((pRem >> 24) & 0xFF);
        }
    }
}

void Surface::applyAcrylicTint(Rect area, Color tint, int32_t blurRadius) noexcept {
    if (area.empty()) return;
    if (blurRadius > 0) {
        applyBoxBlur(area, blurRadius);
    }
    fillRect(area, tint);
}

void Surface::blit(const Surface& src, Rect srcRect, Point dstPos, uint8_t alpha) noexcept {
    if (srcRect.empty() || src.width_ == 0 || src.height_ == 0 || width_ == 0 || height_ == 0) return;
    const int64_t sxStart64 = std::max<int64_t>(0, srcRect.x);
    const int64_t syStart64 = std::max<int64_t>(0, srcRect.y);
    const int64_t sxEnd64 = std::min<int64_t>(static_cast<int64_t>(src.width_), srcRect.right64());
    const int64_t syEnd64 = std::min<int64_t>(static_cast<int64_t>(src.height_), srcRect.bottom64());

    if (sxEnd64 <= sxStart64 || syEnd64 <= syStart64) return;

    for (int64_t sy = syStart64; sy < syEnd64; ++sy) {
        const int64_t dy = static_cast<int64_t>(dstPos.y) + (sy - static_cast<int64_t>(srcRect.y));
        if (dy < 0 || dy >= static_cast<int64_t>(height_)) continue;

        for (int64_t sx = sxStart64; sx < sxEnd64; ++sx) {
            const int64_t dx = static_cast<int64_t>(dstPos.x) + (sx - static_cast<int64_t>(srcRect.x));
            if (dx < 0 || dx >= static_cast<int64_t>(width_)) continue;

            Color srcColor = src.getPixel(static_cast<int32_t>(sx), static_cast<int32_t>(sy));
            if (alpha < 255) {
                srcColor.a = static_cast<uint8_t>((static_cast<uint32_t>(srcColor.a) * alpha) / 255);
            }
            putPixel(static_cast<int32_t>(dx), static_cast<int32_t>(dy), srcColor);
        }
    }
}

void Surface::blitScaled(const Surface& src, Rect srcRect, Rect dstRect, uint8_t alpha) noexcept {
    if (srcRect.empty() || dstRect.empty()) return;
    if (src.width_ == 0 || src.height_ == 0 || width_ == 0 || height_ == 0) return;

    // Constrain destination rectangle within surface bounds using int64_t (immune to INT32_MIN/MAX overflow)
    const int64_t dstXStart64 = std::max<int64_t>(0, dstRect.x);
    const int64_t dstYStart64 = std::max<int64_t>(0, dstRect.y);
    const int64_t dstXEnd64 = std::min<int64_t>(static_cast<int64_t>(width_), dstRect.right64());
    const int64_t dstYEnd64 = std::min<int64_t>(static_cast<int64_t>(height_), dstRect.bottom64());

    if (dstXEnd64 <= dstXStart64 || dstYEnd64 <= dstYStart64) return;
    const int32_t dstXStart = static_cast<int32_t>(dstXStart64);
    const int32_t dstYStart = static_cast<int32_t>(dstYStart64);
    const int32_t dstXEnd = static_cast<int32_t>(dstXEnd64);
    const int32_t dstYEnd = static_cast<int32_t>(dstYEnd64);

    const double scaleX = static_cast<double>(srcRect.width) / static_cast<double>(dstRect.width);
    const double scaleY = static_cast<double>(srcRect.height) / static_cast<double>(dstRect.height);
    const double srcMinX = static_cast<double>(srcRect.x);
    const double srcMaxX = static_cast<double>(srcRect.right64() - 1);
    const double srcMinY = static_cast<double>(srcRect.y);
    const double srcMaxY = static_cast<double>(srcRect.bottom64() - 1);

    for (int32_t dy = dstYStart; dy < dstYEnd; ++dy) {
        const double srcYVal = srcMinY + (static_cast<double>(static_cast<int64_t>(dy) - static_cast<int64_t>(dstRect.y)) + 0.5) * scaleY - 0.5;
        const double clampedSrcY = std::clamp(srcYVal, srcMinY, srcMaxY);
        const int64_t sy0 = static_cast<int64_t>(std::floor(clampedSrcY));
        const int64_t sy1 = std::min<int64_t>(sy0 + 1, srcRect.bottom64() - 1);
        const float wy = static_cast<float>(clampedSrcY - static_cast<double>(sy0));

        for (int32_t dx = dstXStart; dx < dstXEnd; ++dx) {
            const double srcXVal = srcMinX + (static_cast<double>(static_cast<int64_t>(dx) - static_cast<int64_t>(dstRect.x)) + 0.5) * scaleX - 0.5;
            const double clampedSrcX = std::clamp(srcXVal, srcMinX, srcMaxX);
            const int64_t sx0 = static_cast<int64_t>(std::floor(clampedSrcX));
            const int64_t sx1 = std::min<int64_t>(sx0 + 1, srcRect.right64() - 1);
            const float wx = static_cast<float>(clampedSrcX - static_cast<double>(sx0));

            const Color c00 = src.getPixel(clampToInt32(sx0), clampToInt32(sy0));
            const Color c10 = src.getPixel(clampToInt32(sx1), clampToInt32(sy0));
            const Color c01 = src.getPixel(clampToInt32(sx0), clampToInt32(sy1));
            const Color c11 = src.getPixel(clampToInt32(sx1), clampToInt32(sy1));

            const Color top = Color::lerp(c00, c10, wx);
            const Color bot = Color::lerp(c01, c11, wx);
            Color finalCol = Color::lerp(top, bot, wy);

            if (alpha < 255) {
                finalCol.a = static_cast<uint8_t>((static_cast<uint32_t>(finalCol.a) * alpha) / 255);
            }

            putPixel(dx, dy, finalCol);
        }
    }
}

void Surface::drawChar(int32_t x, int32_t y, char c, Color color, int32_t scale) noexcept {
    if (scale <= 0 || width_ == 0 || height_ == 0) return;
    scale = std::clamp(scale, 1, 64);
    const int64_t glyphSpan = 8LL * scale;
    if (static_cast<int64_t>(x) + glyphSpan <= 0 || static_cast<int64_t>(x) >= static_cast<int64_t>(width_) ||
        static_cast<int64_t>(y) + glyphSpan <= 0 || static_cast<int64_t>(y) >= static_cast<int64_t>(height_)) {
        return;
    }
    if (c < 32 || c > 126) c = '?';
    const uint8_t* glyph = FONT_8X8[c - 32];

    for (int64_t row = 0; row < 8; ++row) {
        uint8_t line = glyph[row];
        for (int64_t col = 0; col < 8; ++col) {
            if ((line & (0x80 >> col)) != 0) {
                const int64_t px = static_cast<int64_t>(x) + col * scale;
                const int64_t py = static_cast<int64_t>(y) + row * scale;
                if (scale == 1) {
                    if (px >= 0 && px < static_cast<int64_t>(width_) && py >= 0 && py < static_cast<int64_t>(height_)) {
                        putPixel(static_cast<int32_t>(px), static_cast<int32_t>(py), color);
                    }
                } else {
                    fillRect(Rect{clampToInt32(px), clampToInt32(py), scale, scale}, color);
                }
            }
        }
    }
}

void Surface::drawString(int32_t x, int32_t y, std::string_view text, Color color, int32_t scale) noexcept {
    if (scale <= 0 || width_ == 0 || height_ == 0) return;
    scale = std::clamp(scale, 1, 64);
    int64_t curX = static_cast<int64_t>(x);
    int64_t curY = static_cast<int64_t>(y);
    const int64_t charWidth = 8LL * scale;
    const int64_t lineHeight = 10LL * scale;

    for (char c : text) {
        if (c == '\n') {
            curY += lineHeight;
            curX = static_cast<int64_t>(x);
            continue;
        }
        if (curX < static_cast<int64_t>(width_) && curX + charWidth > 0 &&
            curY < static_cast<int64_t>(height_) && curY + charWidth > 0) {
            drawChar(clampToInt32(curX), clampToInt32(curY), c, color, scale);
        }
        curX += charWidth;
    }
}

bool Surface::exportBmp(const std::string& filepath) const {
    if (width_ == 0 || height_ == 0 || pixels_.empty()) return false;
    std::ofstream out(filepath, std::ios::binary);
    if (!out.is_open()) return false;

    // Standard 32-bit BMP header structure
    #pragma pack(push, 1)
    struct BmpHeader {
        uint16_t bfType{0x4D42};        // "BM"
        uint32_t bfSize{0};
        uint16_t bfReserved1{0};
        uint16_t bfReserved2{0};
        uint32_t bfOffBits{54};
        uint32_t biSize{40};
        int32_t  biWidth{0};
        int32_t  biHeight{0};          // Negative for top-down DIB
        uint16_t biPlanes{1};
        uint16_t biBitCount{32};
        uint32_t biCompression{0};     // BI_RGB
        uint32_t biSizeImage{0};
        int32_t  biXPelsPerMeter{2835}; // 72 DPI
        int32_t  biYPelsPerMeter{2835};
        uint32_t biClrUsed{0};
        uint32_t biClrImportant{0};
    };
    #pragma pack(pop)

    const uint32_t imageSize = width_ * height_ * 4;
    BmpHeader header;
    header.bfSize = sizeof(BmpHeader) + imageSize;
    header.biWidth = static_cast<int32_t>(width_);
    header.biHeight = -static_cast<int32_t>(height_); // Top-down
    header.biSizeImage = imageSize;

    out.write(reinterpret_cast<const char*>(&header), sizeof(header));
    out.write(reinterpret_cast<const char*>(pixels_.data()), pixels_.size() * sizeof(uint32_t));
    return true;
}

std::optional<Surface> Surface::loadBmp(const std::string& filepath) {
    std::ifstream in(filepath, std::ios::binary);
    if (!in.is_open()) return std::nullopt;

    #pragma pack(push, 1)
    struct BmpFileHeader {
        uint16_t bfType{0};
        uint32_t bfSize{0};
        uint16_t bfReserved1{0};
        uint16_t bfReserved2{0};
        uint32_t bfOffBits{0};
    };
    struct BmpInfoHeader {
        uint32_t biSize{0};
        int32_t  biWidth{0};
        int32_t  biHeight{0};
        uint16_t biPlanes{0};
        uint16_t biBitCount{0};
        uint32_t biCompression{0};
        uint32_t biSizeImage{0};
        int32_t  biXPelsPerMeter{0};
        int32_t  biYPelsPerMeter{0};
        uint32_t biClrUsed{0};
        uint32_t biClrImportant{0};
    };
    #pragma pack(pop)

    BmpFileHeader fileHeader;
    in.read(reinterpret_cast<char*>(&fileHeader), sizeof(fileHeader));
    if (!in || fileHeader.bfType != 0x4D42) return std::nullopt;

    BmpInfoHeader infoHeader;
    in.read(reinterpret_cast<char*>(&infoHeader), sizeof(infoHeader));
    if (!in) return std::nullopt;

    const int32_t rawW = infoHeader.biWidth;
    const int32_t rawH = infoHeader.biHeight;
    if (infoHeader.biSize < 40 || rawW <= 0 || rawH == 0 || rawW > 8192 || rawH < -8192 || rawH > 8192) return std::nullopt;
    if (infoHeader.biCompression != 0) return std::nullopt;

    const uint32_t w = static_cast<uint32_t>(rawW);
    const uint32_t h = static_cast<uint32_t>(rawH < 0 ? -rawH : rawH);
    const bool isTopDown = (rawH < 0);

    if (infoHeader.biBitCount != 24 && infoHeader.biBitCount != 32) return std::nullopt;

    in.seekg(0, std::ios::end);
    const std::streamoff fileLen = in.tellg();
    if (fileLen < 0 || static_cast<uint64_t>(fileHeader.bfOffBits) > static_cast<uint64_t>(fileLen)) {
        return std::nullopt;
    }

    Surface surface(w, h, Color{0, 0, 0, 255});
    in.seekg(static_cast<std::streamoff>(fileHeader.bfOffBits), std::ios::beg);
    if (!in) return std::nullopt;

    if (infoHeader.biBitCount == 32) {
        std::vector<uint32_t> row(w);
        for (uint32_t y = 0; y < h; ++y) {
            const uint32_t destY = isTopDown ? y : (h - 1 - y);
            in.read(reinterpret_cast<char*>(row.data()), w * sizeof(uint32_t));
            if (!in) break;
            for (uint32_t x = 0; x < w; ++x) {
                uint32_t px = row[x];
                if ((px & 0xFF000000) == 0) {
                    px |= 0xFF000000;
                }
                surface.setPixelRaw(x, destY, px);
            }
        }
    } else if (infoHeader.biBitCount == 24) {
        const size_t rowBytes = ((w * 3 + 3) / 4) * 4;
        std::vector<uint8_t> row(rowBytes);
        for (uint32_t y = 0; y < h; ++y) {
            const uint32_t destY = isTopDown ? y : (h - 1 - y);
            in.read(reinterpret_cast<char*>(row.data()), rowBytes);
            if (!in) break;
            for (uint32_t x = 0; x < w; ++x) {
                const uint8_t b = row[x * 3 + 0];
                const uint8_t g = row[x * 3 + 1];
                const uint8_t r = row[x * 3 + 2];
                surface.putPixel(static_cast<int32_t>(x), static_cast<int32_t>(destY), Color{r, g, b, 255});
            }
        }
    }

    return surface;
}

void Surface::drawPrismLogo(Point center, int32_t size, Color accent, Color facetDark, Color facetLight) noexcept {
    const int32_t r = size;
    const int32_t cx = center.x;
    const int32_t cy = center.y;

    // Outer bounding fill
    for (int32_t dy = -r; dy <= r; ++dy) {
        const int32_t y = cy + dy;
        const int32_t span = static_cast<int32_t>(static_cast<float>(r - std::abs(dy)) * 0.95f);
        for (int32_t dx = -span; dx <= span; ++dx) {
            const int32_t x = cx + dx;
            // Shading facets based on quadrant
            if (dy < 0 && std::abs(dx) < -dy) {
                putPixel(x, y, facetLight); // Top facet
            } else if (dx < 0) {
                putPixel(x, y, accent);     // Left facet
            } else {
                putPixel(x, y, facetDark);  // Right facet
            }
        }
    }

    // Facet seam lines in vibrant highlight
    for (int32_t i = -r; i <= r; ++i) {
        putPixel(cx, cy + i, Color::fromRgba(255, 255, 255, 180));
    }
    for (int32_t i = 0; i <= r; ++i) {
        putPixel(cx - i, cy + (i / 2), Color::fromRgba(255, 255, 255, 140));
        putPixel(cx + i, cy + (i / 2), Color::fromRgba(255, 255, 255, 140));
    }
    // Center crystal apex
    putPixel(cx, cy, Color::fromRgb(255, 255, 255));
    putPixel(cx - 1, cy, Color::fromRgb(255, 255, 255));
    putPixel(cx + 1, cy, Color::fromRgb(255, 255, 255));
    putPixel(cx, cy - 1, Color::fromRgb(255, 255, 255));
    putPixel(cx, cy + 1, Color::fromRgb(255, 255, 255));
}

void Surface::drawVectorFolder(Rect bounds, Color folderCol, Color tabCol) noexcept {
    if (bounds.empty()) return;
    const int32_t tabW = bounds.width * 2 / 5;
    const int32_t tabH = bounds.height / 3;

    // Tab
    drawRoundedRect(Rect{bounds.x, bounds.y, tabW, tabH + 2}, 3, tabCol, true);
    // Body
    drawRoundedRect(Rect{bounds.x, bounds.y + tabH - 2, bounds.width, bounds.height - tabH + 2}, 4, folderCol, true);
    // Front tab gradient flap
    drawRoundedRect(Rect{bounds.x + 2, bounds.y + tabH + 4, bounds.width - 4, bounds.height - tabH - 6}, 3, tabCol.withAlpha(160), true);
    // Subtle horizontal folder seam
    fillRect(Rect{bounds.x + 4, bounds.y + tabH + 2, bounds.width - 8, 1}, Color::fromRgba(255, 255, 255, 120));
}

void Surface::drawVectorTerminal(Rect bounds, Color bgCol, Color promptCol) noexcept {
    if (bounds.empty()) return;
    drawRoundedRect(bounds, 4, bgCol, true);
    drawRoundedRect(bounds, 4, promptCol.withAlpha(120), false);

    // Terminal header bar
    fillRect(Rect{bounds.x + 1, bounds.y + 1, bounds.width - 2, 5}, promptCol.withAlpha(60));

    // Terminal prompt ">_"
    drawString(bounds.x + 4, bounds.y + 7, ">_", promptCol, 1);
}

void Surface::drawVectorTaskMgr(Rect bounds, Color bgCol, Color pulseCol) noexcept {
    if (bounds.empty()) return;
    drawRoundedRect(bounds, 4, bgCol, true);
    drawRoundedRect(bounds, 4, pulseCol.withAlpha(100), false);

    // Grid lines
    const int32_t midY = bounds.y + bounds.height / 2;
    for (int32_t gx = bounds.x + 4; gx < bounds.right() - 4; gx += 6) {
        putPixel(gx, midY, Color::fromRgba(255, 255, 255, 40));
    }

    // EKG waveform pulse
    const int32_t x0 = bounds.x + 4;
    const int32_t w = bounds.width - 8;
    for (int32_t i = 0; i < w; ++i) {
        int32_t py = midY;
        if (i == w / 3) py -= 6;
        else if (i == w / 3 + 2) py += 8;
        else if (i == w / 3 + 4) py -= 10;
        else if (i == w / 3 + 6) py += 4;
        putPixel(x0 + i, py, pulseCol);
        putPixel(x0 + i, py + 1, pulseCol.withAlpha(180));
    }
}

void Surface::drawVectorShield(Rect bounds, Color shieldCol, Color accentCol) noexcept {
    if (bounds.empty()) return;
    const int32_t cx = bounds.x + bounds.width / 2;
    const int32_t top = bounds.y + 2;
    const int32_t bottom = bounds.bottom() - 2;
    const int32_t h = bottom - top;

    for (int32_t y = top; y <= bottom; ++y) {
        const float t = static_cast<float>(y - top) / static_cast<float>(std::max(1, h));
        const int32_t halfW = static_cast<int32_t>(static_cast<float>(bounds.width / 2 - 2) * (1.0f - t * t * 0.7f));
        for (int32_t x = cx - halfW; x <= cx + halfW; ++x) {
            putPixel(x, y, shieldCol);
        }
    }

    // Shield border
    drawRect(Rect{bounds.x + 2, top, bounds.width - 4, h / 2}, accentCol);
    // Center keyhole
    fillRect(Rect{cx - 1, top + h / 3, 3, 5}, accentCol);
    putPixel(cx, top + h / 3 - 2, accentCol);
}

void Surface::drawVectorMesh(Rect bounds, Color nodeCol, Color linkCol) noexcept {
    if (bounds.empty()) return;
    const int32_t cx = bounds.x + bounds.width / 2;
    const int32_t cy = bounds.y + bounds.height / 2;
    const int32_t n1x = cx, n1y = bounds.y + 4;
    const int32_t n2x = bounds.x + 4, n2y = bounds.bottom() - 5;
    const int32_t n3x = bounds.right() - 5, n3y = bounds.bottom() - 5;

    // Links between nodes
    for (int32_t i = 0; i <= 10; ++i) {
        const float t = static_cast<float>(i) / 10.0f;
        putPixel(static_cast<int32_t>(n1x + (n2x - n1x) * t), static_cast<int32_t>(n1y + (n2y - n1y) * t), linkCol);
        putPixel(static_cast<int32_t>(n1x + (n3x - n1x) * t), static_cast<int32_t>(n1y + (n3y - n1y) * t), linkCol);
        putPixel(static_cast<int32_t>(n2x + (n3x - n2x) * t), static_cast<int32_t>(n2y + (n3y - n2y) * t), linkCol);
    }

    // Nodes (3-pixel squares)
    auto drawNode = [this, nodeCol](int32_t nx, int32_t ny) {
        fillRect(Rect{nx - 1, ny - 1, 3, 3}, nodeCol);
    };
    drawNode(n1x, n1y);
    drawNode(n2x, n2y);
    drawNode(n3x, n3y);
    // Center hub
    drawNode(cx, cy);
}

void Surface::drawVectorGear(Rect bounds, Color gearCol) noexcept {
    if (bounds.empty()) return;
    const int32_t cx = bounds.x + bounds.width / 2;
    const int32_t cy = bounds.y + bounds.height / 2;
    const int32_t r = std::min(bounds.width, bounds.height) / 2 - 2;

    // Body ring
    drawRoundedRect(Rect{cx - r, cy - r, r * 2, r * 2}, r, gearCol, true);
    // 4 cardinal teeth
    fillRect(Rect{cx - 2, cy - r - 2, 5, 3}, gearCol);
    fillRect(Rect{cx - 2, cy + r - 1, 5, 3}, gearCol);
    fillRect(Rect{cx - r - 2, cy - 2, 3, 5}, gearCol);
    fillRect(Rect{cx + r - 1, cy - 2, 3, 5}, gearCol);
    // Center hole
    drawRoundedRect(Rect{cx - r / 2, cy - r / 2, r, r}, r / 2, Color::fromRgba(16, 22, 34, 255), true);
}

void Surface::drawVectorPrismIcon(Rect bounds, Color accentCol) noexcept {
    if (bounds.empty()) return;
    const int32_t cx = bounds.x + bounds.width / 2;
    const int32_t cy = bounds.y + bounds.height / 2;
    drawPrismLogo(Point{cx, cy}, std::min(bounds.width, bounds.height) / 2 - 2, accentCol, Color::fromHex(0x006699), Color::fromHex(0x80EAFF));
}

} // namespace surshell
