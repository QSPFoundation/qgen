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

#include "tabart.h"
#include "icons.h"
#include "utils.h"

TabArt::TabArt(Settings *settings)
{
    _settings = settings;
    UpdateColoursFromSystem();
}

wxAuiTabArt *TabArt::Clone()
{
    return new TabArt(_settings);
}

void TabArt::UpdateColoursFromSystem()
{
    wxAuiFlatTabArt::UpdateColoursFromSystem();
    wxColour backColor(_settings->GetBaseBackColour());
    wxColour textBackColor(_settings->GetTextBackColour());
    wxColour textColor(_settings->GetColour(SYNTAX_BASE));
    SetBackgroundColours(Utils::BlendColors(textColor, backColor, 0.1), backColor, textBackColor);
    SetColour(textColor);
    SetActiveColour(textColor);
    _pinBitmap = Icons::GetBitmap(SVG_PIN, 16, backColor);
    _activePinBitmap = Icons::GetBitmap(SVG_PIN, 16, textBackColor);
}

int TabArt::DrawPageTab(wxDC &dc, wxWindow *wnd, wxAuiNotebookPage &page, const wxRect &rect)
{
    if (page.bitmap.IsOk())
        page.bitmap = page.active ? _activePinBitmap : _pinBitmap;
    return wxAuiFlatTabArt::DrawPageTab(dc, wnd, page, rect);
}

int TabArt::ShowDropDown(wxWindow *wnd, const wxAuiNotebookPageArray &pages, int activeIdx)
{
    wxBitmapBundle pinBitmap(Icons::GetBitmap(SVG_PIN, 16, wxSystemSettings::GetColour(wxSYS_COLOUR_MENU)));
    wxAuiNotebookPageArray menuPages(pages);
    for (size_t i = 0; i < menuPages.GetCount(); ++i)
    {
        wxAuiNotebookPage &page = menuPages.Item(i);
        if (page.bitmap.IsOk())
            page.bitmap = pinBitmap;
    }
    return wxAuiFlatTabArt::ShowDropDown(wnd, menuPages, activeIdx);
}
