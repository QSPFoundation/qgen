// Copyright (C) 2005-2025
// Vladimir Bauer (baxzzzz AT gmail DOT com)
// Nex (nex AT otaku DOT ru)
// Shchannikov Dmitry (rrock DOT ru AT gmail DOT com)
// Valeriy Argunov (byte AT qsp DOT org)
/*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; either version 2 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program; if not, write to the Free Software
* Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301, USA.
*/

#include "icons.h"

struct Shade
{
    const char *Light;
    const char *Dark;
};

static const Shade Shades[] =
{
    { "#3f3f46", "#d4d4d8" },
    { "#16a34a", "#4ade80" },
    { "#dc2626", "#f87171" },
    { "#2563eb", "#60a5fa" },
    { "#d97706", "#fbbf24" }
};

static const Shade DisabledShade = { "#a1a1aa", "#52525b" };

static const char *SelectShade(const Shade &shade, const wxColour &backColor)
{
    return backColor.GetLuminance() < 0.5 ? shade.Dark : shade.Light;
}

wxBitmapBundle Icons::GetBitmap(const char *svg, int size, const wxColour &backColor)
{
    wxString text(wxString::FromUTF8(svg));
    for (size_t i = 0; i < WXSIZEOF(Shades); ++i)
        text.Replace(Shades[i].Light, SelectShade(Shades[i], backColor));
    return wxBitmapBundle::FromSVG(text.utf8_str(), wxSize(size, size));
}

wxBitmapBundle Icons::GetDisabledBitmap(const char *svg, int size, const wxColour &backColor)
{
    wxString text(wxString::FromUTF8(svg));
    for (size_t i = 0; i < WXSIZEOF(Shades); ++i)
        text.Replace(Shades[i].Light, SelectShade(DisabledShade, backColor));
    return wxBitmapBundle::FromSVG(text.utf8_str(), wxSize(size, size));
}
