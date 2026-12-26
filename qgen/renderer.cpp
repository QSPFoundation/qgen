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

#include "renderer.h"

Renderer::Renderer(wxRendererNative &renderer) : wxDelegateRendererNative(renderer)
{
}

void Renderer::DrawSplitterSash(wxWindow *win, wxDC &dc, const wxSize &size, wxCoord position,
    wxOrientation orient, int WXUNUSED(flags))
{
    int sashSize = GetSplitterParams(win).widthSash;
    wxRect rect(size);
    if (orient == wxVERTICAL)
    {
        rect.x = position;
        rect.width = sashSize;
    }
    else
    {
        rect.y = position;
        rect.height = sashSize;
    }
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.SetBrush(win->GetBackgroundColour());
    dc.DrawRectangle(rect);
}

void Renderer::DrawTreeItemButton(wxWindow *win, wxDC &dc, const wxRect &rect, int flags)
{
    int size = wxMin(rect.width, rect.height) / 4;
    wxPoint centre(rect.GetX() + rect.GetWidth() / 2, rect.GetY() + rect.GetHeight() / 2);
    wxPoint points[3];
    if (flags & wxCONTROL_EXPANDED)
    {
        points[0] = wxPoint(-size, -size / 2);
        points[1] = wxPoint(0, size / 2);
        points[2] = wxPoint(size, -size / 2);
    }
    else
    {
        points[0] = wxPoint(-size / 2, -size);
        points[1] = wxPoint(size / 2, 0);
        points[2] = wxPoint(-size / 2, size);
    }
    wxColour color;
    if (flags & wxCONTROL_SELECTED)
        color = wxSystemSettings::GetColour(wxSYS_COLOUR_LISTBOXHIGHLIGHTTEXT);
    else
        color = win->GetForegroundColour();
    dc.SetPen(wxPen(color, win->FromDIP(2)));
    dc.DrawLines(3, points, centre.x, centre.y);
}
