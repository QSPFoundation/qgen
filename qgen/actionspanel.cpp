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

#include "actionspanel.h"
#include "mainframe.h"
#include "toolbarart.h"
#include "icons.h"

static const CommandIcon ToolIcons[] =
{
    { ID_ACTION_ADD, SVG_PLUS },
    { ID_ACTION_REN, SVG_PENCIL },
    { ID_ACTION_DEL, SVG_X }
};

IMPLEMENT_CLASS(ActionsPanel, wxPanel)

BEGIN_EVENT_TABLE(ActionsPanel, wxPanel)
    EVT_TOOL(ID_ACTION_ADD, ActionsPanel::OnAddAction)
    EVT_TOOL(ID_ACTION_REN, ActionsPanel::OnRenAction)
    EVT_TOOL(ID_ACTION_DEL, ActionsPanel::OnDelAction)
END_EVENT_TABLE()

ActionsPanel::ActionsPanel(wxWindow *owner, ILocationPage *locPage, ActionCode *actCode, IControls *controls) : wxPanel(owner)
{
    _controls = controls;

    _actList = new ActionsListBox(this, wxID_ANY, locPage, actCode, controls);

    _toolBar = new wxAuiToolBar(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxAUI_TB_VERTICAL);
    _toolBar->AddTool(ID_ACTION_ADD, wxEmptyString, wxBitmapBundle());
    _toolBar->AddTool(ID_ACTION_REN, wxEmptyString, wxBitmapBundle());
    _toolBar->AddTool(ID_ACTION_DEL, wxEmptyString, wxBitmapBundle());
    Update();
    _toolBar->Realize();

    wxSizer *sizer = new wxBoxSizer(wxHORIZONTAL);
    sizer->Add(_toolBar);
    sizer->Add(_actList, 1, wxGROW);

    SetSizerAndFit(sizer);
    SetAutoLayout(true);
    _controls->GetSettings()->AddObserver(this);
}

ActionsPanel::~ActionsPanel()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void ActionsPanel::Update(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    wxColour backColor(settings->GetBaseBackColour());
    for (size_t i = 0; i < WXSIZEOF(ToolIcons); ++i)
    {
        wxAuiToolBarItem *tool = _toolBar->FindTool(ToolIcons[i].Id);
        tool->SetBitmap(Icons::GetBitmap(ToolIcons[i].Svg, 24, backColor));
        tool->SetDisabledBitmap(Icons::GetDisabledBitmap(ToolIcons[i].Svg, 24, backColor));
    }
    _toolBar->SetArtProvider(new ToolBarArt(settings));
    _toolBar->Refresh();
}

void ActionsPanel::OnAddAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->AddActionOnSelectedLoc();
}

void ActionsPanel::OnRenAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->RenameSelectedAction();
}

void ActionsPanel::OnDelAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteSelectedAction();
}

void ActionsPanel::EnableButtons()
{
    bool isAnyAction = (_actList->GetCount() > 0);
    _toolBar->EnableTool(ID_ACTION_REN, isAnyAction);
    _toolBar->EnableTool(ID_ACTION_DEL, isAnyAction);
    _toolBar->Refresh();
}
