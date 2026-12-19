/*
Copyright (C) 2026 - Lugaru contributors (see AUTHORS file)

This file is part of Lugaru.

Lugaru is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

Lugaru is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Lugaru.  If not, see <http://www.gnu.org/licenses/>.
*/

#ifndef LUGARU_USER_SCREENSIZE_HPP
#define LUGARU_USER_SCREENSIZE_HPP

#include <optional>
#include <set>
#include <string_view>
#include <utility>
#include <vector>

// Width and height in pixels, as in the list of display modes
using Resolution = std::pair<int, int>;

inline constexpr Resolution kMinimumResolution{ 640, 480 };

// Returns requested if it is at least kMinimumResolution and no wider than the widest and no taller than the tallest
// of the available modes, otherwise fallback. Width and height are replaced together, so a size that is valid in one
// dimension only does not end up with the aspect ratio of neither.
Resolution validResolution(Resolution requested, const std::set<Resolution>& available, Resolution fallback);

// Returns the SDL index of the display to open the window on: requested if such a display exists, otherwise the one
// whose desktop has the most pixels, the lowest index among equals. desktopSizes holds one entry per display, by SDL
// index. Without displays, returns 0.
int chooseDisplay(const std::vector<Resolution>& desktopSizes, std::optional<int> requested);

// Converts a display number as users count, from 1, into an SDL index. Returns std::nullopt unless number is a
// positive integer.
std::optional<int> displayIndexFromNumber(std::string_view number);

// Returns the SDL index of the display the player asked for: the command line index before the displayNumber of the
// config, which counts from 1 and is 0 for automatic. Returns std::nullopt if neither asks for a display.
std::optional<int> requestedDisplay(std::optional<int> commandLineIndex, int displayNumber);

// Returns the display setting that follows displayNumber in the options menu: automatic (0), 1 to displayCount, then
// automatic again. A number without a connected display is followed by automatic.
int nextDisplayNumber(int displayNumber, int displayCount);

// Asks SDL for the desktop size of every display, by SDL index; 0x0 for a display without a known desktop mode, so it
// is not chosen as the largest.
std::vector<Resolution> connectedDesktopSizes();

#endif
