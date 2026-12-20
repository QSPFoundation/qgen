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

#include "toolbarart.h"
#include "utils.h"

ToolBarArt::ToolBarArt(Settings *settings)
{
    _settings = settings;
    UpdateColoursFromSystem();
}

wxAuiToolBarArt *ToolBarArt::Clone()
{
    return new ToolBarArt(_settings);
}

void ToolBarArt::UpdateColoursFromSystem()
{
    wxAuiGenericToolBarArt::UpdateColoursFromSystem();
    m_baseColour = _settings->GetBaseBackColour();
    _textColor = _settings->GetColour(SYNTAX_BASE);
    _lineColor = Utils::BlendColors(_textColor, m_baseColour, 0.4);
}

void ToolBarArt::DrawBackground(wxDC &dc, wxWindow *wnd, const wxRect &rect)
{
    DrawPlainBackground(dc, wnd, rect);
}

void ToolBarArt::DrawPlainBackground(wxDC &dc, wxWindow *WXUNUSED(wnd), const wxRect &rect)
{
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.SetBrush(m_baseColour);
    dc.DrawRectangle(rect);
}

void ToolBarArt::DrawSeparator(wxDC &dc, wxWindow *wnd, const wxRect &rect)
{
    wxRect line(rect);
    if (m_flags & wxAUI_TB_VERTICAL)
    {
        line.y += line.height / 2;
        line.height = wnd->FromDIP(1);
        line.Deflate(line.width / 8, 0);
    }
    else
    {
        line.x += line.width / 2;
        line.width = wnd->FromDIP(1);
        line.Deflate(0, line.height / 8);
    }
    dc.SetPen(*wxTRANSPARENT_PEN);
    dc.SetBrush(_lineColor);
    dc.DrawRectangle(line);
}

void ToolBarArt::DrawButton(wxDC &dc, wxWindow *wnd, const wxAuiToolBarItem &item, const wxRect &rect)
{
    int state = item.GetState();
    double alpha = 0;
    if (!(state & wxAUI_BUTTON_STATE_DISABLED))
    {
        if (state & wxAUI_BUTTON_STATE_PRESSED)
            alpha = 0.3;
        else if ((state & (wxAUI_BUTTON_STATE_HOVER | wxAUI_BUTTON_STATE_CHECKED)) || item.IsSticky())
            alpha = 0.15;
    }
    if (alpha > 0)
    {
        dc.SetPen(_lineColor);
        dc.SetBrush(Utils::BlendColors(_textColor, m_baseColour, alpha));
        dc.DrawRectangle(rect);
    }
    wxBitmap bmp(item.GetCurrentBitmapFor(wnd));
    if (bmp.IsOk())
    {
        wxSize size(bmp.GetLogicalSize());
        dc.DrawBitmap(bmp, rect.x + (rect.width - size.x) / 2, rect.y + (rect.height - size.y) / 2, true);
    }
}
