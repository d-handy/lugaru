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

#ifndef LUGARU_UTILS_MOUSEMODE_HPP
#define LUGARU_UTILS_MOUSEMODE_HPP

#include <functional>

// The only place that sets the window grab and the relative mouse mode. It holds whether the mouse is grabbed and
// whether a menu is open, so a grab released with Ctrl+G stays released when a menu opens or closes. The SDL calls
// are passed in, so tests can record them instead.
class MouseMode
{
public:
    using Setter = std::function<void(bool)>;

    MouseMode(bool grab, Setter setWindowGrab, Setter setRelativeMode);

    void setInMenu(bool inMenu);

    // Ctrl+G: releases or grabs the mouse in a window; in fullscreen it grabs it
    void toggleGrab(bool fullscreen);

    [[nodiscard]] bool grabbed() const;

private:
    void applyRelativeMode();

    bool grab;
    // The game starts in the main menu
    bool inMenu = true;
    Setter setWindowGrab;
    Setter setRelativeMode;
};

#endif
