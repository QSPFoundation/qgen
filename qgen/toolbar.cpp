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

#include "toolbar.h"
#include "mainframe.h"
#include "toolbarart.h"
#include "icons.h"

static const CommandIcon ToolIcons[] =
{
    { ID_LOC_CREATE, SVG_MAP_PIN_PLUS },
    { ID_LOC_RENAME, SVG_MAP_PIN_PEN },
    { ID_LOC_DEL, SVG_MAP_PIN_X },
    { ID_GAME_OPEN, SVG_FOLDER_OPEN },
    { ID_GAME_SAVE, SVG_SAVE },
    { ID_GAME_SAVEAS, SVG_SAVE_PEN },
    { ID_GAME_PLAY, SVG_PLAY },
    { ID_UTIL_INF, SVG_INFO },
    { ID_TEXT_UNDO, SVG_UNDO },
    { ID_TEXT_REDO, SVG_REDO },
    { ID_LOC_COPY, SVG_COPY },
    { ID_LOC_PASTE, SVG_CLIPBOARD_PASTE },
    { ID_LOC_CLEAR, SVG_ERASER },
    { ID_UTIL_FIND, SVG_SEARCH },
    { ID_UTIL_OPTIONS, SVG_SETTINGS }
};

IMPLEMENT_CLASS(ToolBar, wxAuiToolBar)

BEGIN_EVENT_TABLE(ToolBar, wxAuiToolBar)
    EVT_MOTION(ToolBar::OnMotion)
    EVT_LEAVE_WINDOW(ToolBar::OnLeaveWindow)
    EVT_UPDATE_UI(ID_LOC_PASTE, ToolBar::OnUpdatePasteTool)
END_EVENT_TABLE()

ToolBar::ToolBar(wxWindow *parent, wxWindowID id, IControls *controls) : wxAuiToolBar(parent, id)
{
    _controls = controls;
    SetExtraStyle(GetExtraStyle() | wxWS_EX_PROCESS_UI_UPDATES);
    SetToolBitmapSize(wxSize(24, 24));
    AddTool(ID_LOC_CREATE, wxEmptyString, wxBitmapBundle());
    AddTool(ID_LOC_RENAME, wxEmptyString, wxBitmapBundle());
    AddTool(ID_LOC_DEL, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_GAME_OPEN, wxEmptyString, wxBitmapBundle());
    AddTool(ID_GAME_SAVE, wxEmptyString, wxBitmapBundle());
    AddTool(ID_GAME_SAVEAS, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_GAME_PLAY, wxEmptyString, wxBitmapBundle());
    AddTool(ID_UTIL_INF, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_TEXT_UNDO, wxEmptyString, wxBitmapBundle());
    AddTool(ID_TEXT_REDO, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_LOC_COPY, wxEmptyString, wxBitmapBundle());
    AddTool(ID_LOC_PASTE, wxEmptyString, wxBitmapBundle());
    AddTool(ID_LOC_CLEAR, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_UTIL_FIND, wxEmptyString, wxBitmapBundle());
    AddTool(ID_UTIL_OPTIONS, wxEmptyString, wxBitmapBundle());

    OnSettingsUpdated();
    Realize();
    _controls->GetSettings()->AddObserver(this);
}

ToolBar::~ToolBar()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void ToolBar::OnSettingsUpdated(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    wxColour backColor(settings->GetBaseBackColour());
    for (size_t i = 0; i < WXSIZEOF(ToolIcons); ++i)
    {
        wxAuiToolBarItem *tool = FindTool(ToolIcons[i].Id);
        tool->SetBitmap(Icons::GetBitmap(ToolIcons[i].Svg, 24, backColor));
        tool->SetDisabledBitmap(Icons::GetDisabledBitmap(ToolIcons[i].Svg, 24, backColor));
    }
    SetToolShortHelp(ID_LOC_CREATE, _("Create location... (F7)"));
    SetToolShortHelp(ID_LOC_RENAME, _("Rename selected location... (F6)"));
    SetToolShortHelp(ID_LOC_DEL, _("Delete selected location (F8)"));
    SetToolShortHelp(ID_GAME_OPEN, _("Open game... (Ctrl+O)"));
    SetToolShortHelp(ID_GAME_SAVE, _("Save game (Ctrl+S)"));
    SetToolShortHelp(ID_GAME_SAVEAS, _("Save game into another file... (Ctrl+W)"));
    SetToolShortHelp(ID_GAME_PLAY, _("Run game (F5)"));
    SetToolShortHelp(ID_UTIL_INF, _("Show game statistics (Ctrl+I)"));
    SetToolShortHelp(ID_TEXT_UNDO, _("Undo (Ctrl+Z)"));
    SetToolShortHelp(ID_TEXT_REDO, _("Redo (Ctrl+Y)"));
    SetToolShortHelp(ID_LOC_COPY, _("Copy selected location (Ctrl+Shift+C)"));
    SetToolShortHelp(ID_LOC_PASTE, _("Paste location (Ctrl+Shift+V)"));
    SetToolShortHelp(ID_LOC_CLEAR, _("Clear selected location (Ctrl+Shift+D)"));
    SetToolShortHelp(ID_UTIL_FIND, _("Find / Replace... (Ctrl+F)"));
    SetToolShortHelp(ID_UTIL_OPTIONS, _("Settings... (Ctrl+P)"));
    SetArtProvider(new ToolBarArt(settings));
    Refresh();
}

void ToolBar::OnMotion(wxMouseEvent &evt)
{
    wxAuiToolBar::OnMotion(evt);
    if (m_tipItem)
        _controls->SetStatusText(m_tipItem->GetShortHelp());
    else
        _controls->SetStatusText(wxEmptyString);
}

void ToolBar::OnLeaveWindow(wxMouseEvent &evt)
{
    wxAuiToolBar::OnLeaveWindow(evt);
    _controls->SetStatusText(wxEmptyString);
}

void ToolBar::OnUpdatePasteTool(wxUpdateUIEvent &event)
{
    // Reading the clipboard in idle time is too slow
    event.Enable(true);
}
