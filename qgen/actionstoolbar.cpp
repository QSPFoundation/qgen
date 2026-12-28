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

#include "actionstoolbar.h"
#include "mainframe.h"
#include "toolbarart.h"
#include "icons.h"

static const CommandIcon ToolIcons[] =
{
    { ID_ACTION_ADD, SVG_PLUS },
    { ID_ACTION_REN, SVG_PENCIL },
    { ID_ACTION_DEL, SVG_X },
    { ID_ACTION_MOVEUP, SVG_ARROW_UP },
    { ID_ACTION_MOVEDOWN, SVG_ARROW_DOWN }
};

IMPLEMENT_CLASS(ActionsToolBar, wxAuiToolBar)

BEGIN_EVENT_TABLE(ActionsToolBar, wxAuiToolBar)
    EVT_LEFT_DOWN(ActionsToolBar::OnMouseLeftDown)
    EVT_UPDATE_UI(ID_ACTION_REN, ActionsToolBar::OnUpdateTool)
    EVT_UPDATE_UI(ID_ACTION_DEL, ActionsToolBar::OnUpdateTool)
    EVT_UPDATE_UI(ID_ACTION_MOVEUP, ActionsToolBar::OnUpdateTool)
    EVT_UPDATE_UI(ID_ACTION_MOVEDOWN, ActionsToolBar::OnUpdateTool)
END_EVENT_TABLE()

ActionsToolBar::ActionsToolBar(wxWindow *owner, ActionsListBox *actList, IControls *controls) : wxAuiToolBar(owner)
{
    _actList = actList;
    _controls = controls;
    SetExtraStyle(GetExtraStyle() | wxWS_EX_PROCESS_UI_UPDATES);
    AddTool(ID_ACTION_ADD, wxEmptyString, wxBitmapBundle());
    AddTool(ID_ACTION_REN, wxEmptyString, wxBitmapBundle());
    AddTool(ID_ACTION_DEL, wxEmptyString, wxBitmapBundle());
    AddSeparator();
    AddTool(ID_ACTION_MOVEUP, wxEmptyString, wxBitmapBundle());
    AddTool(ID_ACTION_MOVEDOWN, wxEmptyString, wxBitmapBundle());
    OnSettingsUpdated();
    Realize();
    _controls->GetSettings()->AddObserver(this);
}

ActionsToolBar::~ActionsToolBar()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void ActionsToolBar::OnSettingsUpdated(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    wxColour backColor(settings->GetBaseBackColour());
    for (size_t i = 0; i < WXSIZEOF(ToolIcons); ++i)
    {
        wxAuiToolBarItem *tool = FindTool(ToolIcons[i].Id);
        tool->SetBitmap(Icons::GetBitmap(ToolIcons[i].Svg, 24, backColor));
        tool->SetDisabledBitmap(Icons::GetDisabledBitmap(ToolIcons[i].Svg, 24, backColor));
    }
    SetArtProvider(new ToolBarArt(settings));
    Refresh();
}

void ActionsToolBar::OnMouseLeftDown(wxMouseEvent &event)
{
    _actList->SetFocus();
    event.Skip();
}

void ActionsToolBar::OnUpdateTool(wxUpdateUIEvent &event)
{
    long count = _actList->GetCount();
    long selection = _actList->GetSelection();
    switch (event.GetId())
    {
    case ID_ACTION_REN:
    case ID_ACTION_DEL:
        event.Enable(count > 0);
        break;
    case ID_ACTION_MOVEUP:
        event.Enable(selection > 0);
        break;
    case ID_ACTION_MOVEDOWN:
        event.Enable(selection >= 0 && selection + 1 < count);
        break;
    }
}
