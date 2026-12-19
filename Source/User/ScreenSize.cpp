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

#include "User/ScreenSize.hpp"

#include <algorithm>

Resolution validResolution(Resolution requested, const std::set<Resolution>& available, Resolution fallback)
{
    int maxWidth = 0;
    int maxHeight = 0;
    for (const auto& [width, height] : available) {
        maxWidth = std::max(maxWidth, width);
        maxHeight = std::max(maxHeight, height);
    }

    const auto [width, height] = requested;
    if (width < kMinimumResolution.first || height < kMinimumResolution.second || width > maxWidth ||
        height > maxHeight) {
        return fallback;
    }
    return requested;
}
