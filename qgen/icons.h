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

#ifndef _QGEN_ICONS_H_
    #define _QGEN_ICONS_H_

    #include <wx/wx.h>
    #include <wx/bmpbndl.h>
    #include "icons_svg.h"

    struct CommandIcon
    {
        int Id;
        const char *Svg;
    };

    struct Shade
    {
        const char *Light;
        const char *Dark;
    };

    class Icons
    {
    private:
        static const char *SelectShade(const Shade &shade, const wxColour &backColor);
    public:
        static wxBitmapBundle GetBitmap(const char *svg, int size, const wxColour &backColor);
        static wxBitmapBundle GetDisabledBitmap(const char *svg, int size, const wxColour &backColor);
    };

#endif
