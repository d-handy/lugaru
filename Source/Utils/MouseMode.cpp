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

#include "Utils/MouseMode.hpp"

#include "Utils/Input.hpp"

#include <utility>

MouseMode::MouseMode(bool grab, Setter setWindowGrab, Setter setRelativeMode)
    : grab(grab)
    , setWindowGrab(std::move(setWindowGrab))
    , setRelativeMode(std::move(setRelativeMode))
{
}

void MouseMode::setInMenu(bool inMenu)
{
    this->inMenu = inMenu;
    applyRelativeMode();
}

void MouseMode::toggleGrab(bool fullscreen)
{
    grab = fullscreen || !grab;
    setWindowGrab(grab);
    applyRelativeMode();
}

bool MouseMode::grabbed() const
{
    return grab;
}

void MouseMode::applyRelativeMode()
{
    setRelativeMode(Input::relativeMouseMode(inMenu, grab));
}
