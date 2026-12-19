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

#include <SDL.h>

#include <algorithm>
#include <charconv>
#include <cstddef>
#include <memory>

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

int chooseDisplay(const std::vector<Resolution>& desktopSizes, std::optional<int> requested)
{
    const int count = static_cast<int>(desktopSizes.size());
    if (requested && *requested >= 0 && *requested < count) {
        return *requested;
    }

    int largest = 0;
    long long largestPixels = -1;
    for (int i = 0; i < count; ++i) {
        const auto [width, height] = desktopSizes[static_cast<std::size_t>(i)];
        const long long pixels = static_cast<long long>(width) * height;
        if (pixels > largestPixels) {
            largest = i;
            largestPixels = pixels;
        }
    }
    return largest;
}

std::optional<int> displayIndexFromNumber(std::string_view number)
{
    int value = 0;
    const char* begin = std::to_address(number.begin());
    const char* end = std::to_address(number.end());
    const auto [ptr, error] = std::from_chars(begin, end, value);
    if (error != std::errc{} || ptr != end || value < 1) {
        return std::nullopt;
    }
    return value - 1;
}

std::optional<int> requestedDisplay(std::optional<int> commandLineIndex, int displayNumber)
{
    if (commandLineIndex) {
        return commandLineIndex;
    }
    if (displayNumber > 0) {
        return displayNumber - 1;
    }
    return std::nullopt;
}

int nextDisplayNumber(int displayNumber, int displayCount)
{
    if (displayNumber < 0 || displayNumber >= displayCount) {
        return 0;
    }
    return displayNumber + 1;
}

std::vector<Resolution> connectedDesktopSizes()
{
    std::vector<Resolution> sizes;
    for (int displayIdx = 0; displayIdx < SDL_GetNumVideoDisplays(); ++displayIdx) {
        SDL_DisplayMode mode;
        Resolution size{ 0, 0 };
        if (SDL_GetDesktopDisplayMode(displayIdx, &mode) == 0) {
            size = { mode.w, mode.h };
        }
        sizes.push_back(size);
    }
    return sizes;
}
