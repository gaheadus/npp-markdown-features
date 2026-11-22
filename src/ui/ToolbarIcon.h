#pragma once

#include <windows.h>

namespace nmf {

HICON CreateToolbarIcon(bool darkMode);
HBITMAP CreateToolbarBitmap();

HICON CreateOutlineToolbarIcon(bool darkMode);
HBITMAP CreateOutlineToolbarBitmap();

}  // namespace nmf
