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

#ifndef _QGEN_TOOLBAR_ART_H_
    #define _QGEN_TOOLBAR_ART_H_

    #include <wx/wx.h>
    #include <wx/aui/aui.h>
    #include "settings.h"

    class ToolBarArt : public wxAuiGenericToolBarArt
    {
    public:
        ToolBarArt(Settings *settings);

        virtual wxAuiToolBarArt *Clone();
        virtual void UpdateColoursFromSystem();
        virtual void DrawBackground(wxDC &dc, wxWindow *wnd, const wxRect &rect);
        virtual void DrawPlainBackground(wxDC &dc, wxWindow *wnd, const wxRect &rect);
        virtual void DrawSeparator(wxDC &dc, wxWindow *wnd, const wxRect &rect);
        virtual void DrawButton(wxDC &dc, wxWindow *wnd, const wxAuiToolBarItem &item, const wxRect &rect);
    private:
        Settings *_settings;
        wxColour _fontColor;
        wxColour _lineColor;
    };

#endif
