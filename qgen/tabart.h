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

#ifndef _QGEN_TAB_ART_H_
    #define _QGEN_TAB_ART_H_

    #include <wx/wx.h>
    #include <wx/aui/aui.h>
    #include "settings.h"

    class TabArt : public wxAuiFlatTabArt
    {
    public:
        TabArt(Settings *settings);

        virtual wxAuiTabArt *Clone();
        virtual void UpdateColoursFromSystem();
        virtual int DrawPageTab(wxDC &dc, wxWindow *wnd, wxAuiNotebookPage &page, const wxRect &rect);
        virtual int ShowDropDown(wxWindow *wnd, const wxAuiNotebookPageArray &pages, int activeIdx);
    private:
        Settings *_settings;
        wxBitmapBundle _pinBitmap;
        wxBitmapBundle _activePinBitmap;
    };

#endif
