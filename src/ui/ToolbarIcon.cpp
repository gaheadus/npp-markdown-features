#include "ui/ToolbarIcon.h"

#include <array>

namespace nmf {
namespace {

struct Stroke {
    int x1;
    int y1;
    int x2;
    int y2;
};

struct Glyph {
    std::array<Stroke, 4> strokes;
    int penWidth;
};

void DrawStrokes(HDC dc, COLORREF foreground, const Glyph& glyph) {
    HPEN fgPen = ::CreatePen(PS_SOLID, glyph.penWidth, foreground);
    auto* oldPen = static_cast<HPEN>(::SelectObject(dc, fgPen));
    for (const Stroke& stroke : glyph.strokes) {
        ::MoveToEx(dc, stroke.x1, stroke.y1, nullptr);
        ::LineTo(dc, stroke.x2, stroke.y2);
    }
    ::SelectObject(dc, oldPen);
    ::DeleteObject(fgPen);
}

constexpr std::array<Stroke, 4> kRenderedViewStrokes{{
    {4, 3, 4, 13},
    {4, 3, 8, 9},
    {8, 9, 12, 3},
    {12, 3, 12, 13},
}};

constexpr std::array<Stroke, 4> kOutlineStrokes{{
    {4, 2, 4, 14},
    {6, 4, 13, 4},
    {6, 8, 11, 8},
    {6, 12, 13, 12},
}};

constexpr Glyph kRenderedViewGlyph{kRenderedViewStrokes, 2};

constexpr Glyph kOutlineGlyph{kOutlineStrokes, 1};

HICON CreateIconFromPixels(COLORREF foreground, COLORREF background, const Glyph& glyph) {
    constexpr int size = 16;
    HDC screen = ::GetDC(nullptr);
    HDC colorDc = ::CreateCompatibleDC(screen);
    HDC maskDc = ::CreateCompatibleDC(screen);
    HBITMAP color = ::CreateCompatibleBitmap(screen, size, size);
    HBITMAP mask = ::CreateBitmap(size, size, 1, 1, nullptr);
    auto* oldColor = static_cast<HBITMAP>(::SelectObject(colorDc, color));
    auto* oldMask = static_cast<HBITMAP>(::SelectObject(maskDc, mask));

    HBRUSH bg = ::CreateSolidBrush(background);
    RECT rect{0, 0, size, size};
    ::FillRect(colorDc, &rect, bg);
    ::DeleteObject(bg);

    DrawStrokes(colorDc, foreground, glyph);

    ::PatBlt(maskDc, 0, 0, size, size, WHITENESS);
    for (int y = 1; y < 15; ++y) {
        for (int x = 1; x < 15; ++x) {
            ::SetPixel(maskDc, x, y, RGB(0, 0, 0));
        }
    }

    ICONINFO info{};
    info.fIcon = TRUE;
    info.hbmColor = color;
    info.hbmMask = mask;
    HICON icon = ::CreateIconIndirect(&info);

    ::SelectObject(colorDc, oldColor);
    ::SelectObject(maskDc, oldMask);
    ::DeleteObject(color);
    ::DeleteObject(mask);
    ::DeleteDC(colorDc);
    ::DeleteDC(maskDc);
    ::ReleaseDC(nullptr, screen);
    return icon;
}

HBITMAP CreateBitmapFromPixels(COLORREF foreground, COLORREF background, const Glyph& glyph) {
    constexpr int size = 16;
    HDC screen = ::GetDC(nullptr);
    HDC dc = ::CreateCompatibleDC(screen);
    HBITMAP bitmap = ::CreateCompatibleBitmap(screen, size, size);
    auto* oldBitmap = static_cast<HBITMAP>(::SelectObject(dc, bitmap));

    HBRUSH bg = ::CreateSolidBrush(background);
    RECT rect{0, 0, size, size};
    ::FillRect(dc, &rect, bg);
    ::DeleteObject(bg);

    HPEN borderPen = ::CreatePen(PS_SOLID, 1, RGB(80, 80, 80));
    auto* oldPen = static_cast<HPEN>(::SelectObject(dc, borderPen));
    ::Rectangle(dc, 0, 0, size, size);
    ::SelectObject(dc, oldPen);
    ::DeleteObject(borderPen);

    DrawStrokes(dc, foreground, glyph);

    ::SelectObject(dc, oldBitmap);
    ::DeleteDC(dc);
    ::ReleaseDC(nullptr, screen);
    return bitmap;
}

}  // namespace

HICON CreateToolbarIcon(bool darkMode) {
    return CreateIconFromPixels(darkMode ? RGB(245, 245, 245) : RGB(20, 70, 140), darkMode ? RGB(38, 38, 38) : RGB(255, 255, 255), kRenderedViewGlyph);
}

HBITMAP CreateToolbarBitmap() {
    return CreateBitmapFromPixels(RGB(20, 70, 140), RGB(255, 255, 255), kRenderedViewGlyph);
}

HICON CreateOutlineToolbarIcon(bool darkMode) {
    return CreateIconFromPixels(darkMode ? RGB(245, 245, 245) : RGB(20, 70, 140), darkMode ? RGB(38, 38, 38) : RGB(255, 255, 255), kOutlineGlyph);
}

HBITMAP CreateOutlineToolbarBitmap() {
    return CreateBitmapFromPixels(RGB(20, 70, 140), RGB(255, 255, 255), kOutlineGlyph);
}

}  // namespace nmf
