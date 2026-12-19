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

#include <set>
#include <utility>

// Width and height in pixels, as in the list of display modes
using Resolution = std::pair<int, int>;

inline constexpr Resolution kMinimumResolution{ 640, 480 };

// Returns requested if it is at least kMinimumResolution and no wider than the widest and no taller than the tallest
// of the available modes, otherwise fallback. Width and height are replaced together, so a size that is valid in one
// dimension only does not end up with the aspect ratio of neither.
Resolution validResolution(Resolution requested, const std::set<Resolution>& available, Resolution fallback);

#endif
