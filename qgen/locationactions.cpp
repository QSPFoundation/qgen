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

#include "locationactions.h"

IMPLEMENT_CLASS(LocationActions, wxPanel)

LocationActions::LocationActions(wxWindow *owner, ILocationPage *locPage, IControls *controls) : wxPanel(owner)
{
    _locPage = locPage;
    _controls = controls;

    _splitterv_down = new wxSplitterWindow(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSP_THIN_SASH);
    _actCode = new ActionCode(_splitterv_down, _locPage, _controls);
    _actList = new ActionsListBox(_splitterv_down, wxID_ANY, _locPage, _actCode, _controls);
    _splitterv_down->SetMinimumPaneSize(1);
    _splitterv_down->SplitVertically(_actList, _actCode);

    _actToolBar = new ActionsToolBar(this, _actList, _controls);
    _stTextBaseActions = new wxStaticText(this, wxID_ANY, wxEmptyString,
        wxDefaultPosition, wxDefaultSize, wxALIGN_CENTRE);

    wxSizer *sizerHead = new wxBoxSizer(wxHORIZONTAL);
    sizerHead->Add(_actToolBar);
    sizerHead->Add(_stTextBaseActions, 1, wxALIGN_CENTRE_VERTICAL);

    wxSizer *sizerDown = new wxBoxSizer(wxVERTICAL);
    sizerDown->Add(sizerHead, 0, wxGROW);
    sizerDown->Add(_splitterv_down, 1, wxGROW);

    SetSizerAndFit(sizerDown);
    SetAutoLayout(true);
    FitInside();

    OnSettingsUpdated();

    Settings *settings = _controls->GetSettings();
    int actsWidth = _locPage->GetPageWidth() * settings->GetWidthsCoeff2() - _splitterv_down->GetSashSize();
    _splitterv_down->SetSashGravity(settings->GetWidthsCoeff2());
    _splitterv_down->SetSashPosition(actsWidth);

    settings->AddObserver(this);
}

LocationActions::~LocationActions()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void LocationActions::OnSettingsUpdated(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    _splitterv_down->SetBackgroundColour(settings->GetBaseBackColour());
    _stTextBaseActions->SetForegroundColour(settings->GetBaseFontColour());
    _stTextBaseActions->SetLabel(_("Base actions:"));
    GetSizer()->Layout();
}

void LocationActions::SaveAction()
{
    _actList->SaveActionData();
}

void LocationActions::LoadAllActions()
{
    _actList->LoadAllActions();
}

void LocationActions::Clear()
{
    _actList->DeleteAllActions();
}

size_t LocationActions::AddActionToList(const wxString& name)
{
    return _actList->AddAction(name);
}

void LocationActions::DeleteActionFromList(size_t actIndex)
{
    _actList->DeleteAction(actIndex);
}

long LocationActions::GetSelectedAction()
{
    return _actList->GetSelection();
}

void LocationActions::RenameActionInList(size_t index, const wxString& name)
{
    _actList->SetString(index, name);
}

bool LocationActions::IsActionsListEmpty()
{
    return !_actList->GetCount();
}

void LocationActions::SelectActionInList(size_t actIndex)
{
    _actList->SetFocus();
    if (GetSelectedAction() != (long)actIndex)
        _actList->Select(actIndex);
}

void LocationActions::SelectPicturePathString(long startPos, long lastPos)
{
    _actCode->SelectPicturePathString(startPos, lastPos);
}

void LocationActions::SelectActionCodeString(long startPos, long lastPos)
{
    _actCode->SelectCodeString(startPos, lastPos);
}

void LocationActions::DeselectText()
{
    _actCode->DeselectText();
}

void LocationActions::ReplacePicturePathString(long start, long end, const wxString& str)
{
    _actCode->ReplacePicturePathString(start, end, str);
}

void LocationActions::ReplaceActionCodeString(long start, long end, const wxString& str)
{
    _actCode->ReplaceCodeString(start, end, str);
}

void LocationActions::MoveActionTo(size_t actIndex, size_t moveTo)
{
    _actList->MoveItemTo(actIndex, moveTo);
}

void LocationActions::RefreshActions()
{
    _actList->RefreshActions();
}

void LocationActions::SetFocusOnActionCode()
{
    _actCode->SetFocusOnActionCode();
}
