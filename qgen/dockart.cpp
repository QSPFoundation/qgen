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

#include "dockart.h"

DockArt::DockArt(Settings *settings)
{
    _settings = settings;
    UpdateColoursFromSystem();
}

wxAuiDockArt *DockArt::Clone()
{
    return new DockArt(_settings);
}

void DockArt::UpdateColoursFromSystem()
{
    wxAuiDefaultDockArt::UpdateColoursFromSystem();
    wxColour backColor(_settings->GetBaseBackColour());
    wxColour fontColor(_settings->GetBaseFontColour());
    SetColour(wxAUI_DOCKART_BACKGROUND_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_SASH_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_BORDER_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_GRIPPER_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_INACTIVE_CAPTION_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_INACTIVE_CAPTION_GRADIENT_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_ACTIVE_CAPTION_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_ACTIVE_CAPTION_GRADIENT_COLOUR, backColor);
    SetColour(wxAUI_DOCKART_INACTIVE_CAPTION_TEXT_COLOUR, fontColor);
    SetColour(wxAUI_DOCKART_ACTIVE_CAPTION_TEXT_COLOUR, fontColor);
}

void DockArt::DrawBorder(wxDC &dc, wxWindow *window, const wxRect &rect, wxAuiPaneInfo &WXUNUSED(pane))
{
    wxRect border(rect);
    int borderWidth = GetMetricForWindow(wxAUI_DOCKART_PANE_BORDER_SIZE, window);
    dc.SetPen(m_borderPen);
    dc.SetBrush(*wxTRANSPARENT_BRUSH);
    for (int i = 0; i < borderWidth; ++i)
    {
        dc.DrawRectangle(border);
        border.Deflate(1);
    }
}
