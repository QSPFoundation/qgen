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

#include "locationsfilter.h"

IMPLEMENT_CLASS(LocationsFilter, wxSearchCtrl)

BEGIN_EVENT_TABLE(LocationsFilter, wxSearchCtrl)
    EVT_TEXT(wxID_ANY, LocationsFilter::OnText)
    EVT_SEARCH(wxID_ANY, LocationsFilter::OnSearch)
    EVT_SEARCH_CANCEL(wxID_ANY, LocationsFilter::OnCancel)
    EVT_KEY_DOWN(LocationsFilter::OnKeyDown)
    EVT_TIMER(ID_FILTER_TIMER, LocationsFilter::OnTimer)
END_EVENT_TABLE()

LocationsFilter::LocationsFilter(wxWindow *parent, wxWindowID id, IControls *controls) :
    wxSearchCtrl(parent, id, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PROCESS_ENTER),
    _timer(this, ID_FILTER_TIMER)
{
    _controls = controls;
    ShowCancelButton(true);

    Update();
    _controls->GetSettings()->AddObserver(this);
}

LocationsFilter::~LocationsFilter()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void LocationsFilter::Update(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    SetFont(settings->GetFont(SYNTAX_TEXT));
    SetForegroundColour(settings->GetColour(SYNTAX_TEXT));
    SetBackgroundColour(settings->GetTextBackColour());
    Refresh();
}

void LocationsFilter::ApplyFilter()
{
    _timer.Stop();
    _controls->SetLocationsFilter(GetValue());
}

void LocationsFilter::Reset()
{
    _timer.Stop();
    ChangeValue(wxEmptyString);
}

void LocationsFilter::OnText(wxCommandEvent &event)
{
    _timer.StartOnce(200);
    event.Skip();
}

void LocationsFilter::OnSearch(wxCommandEvent &WXUNUSED(event))
{
    ApplyFilter();
}

void LocationsFilter::OnCancel(wxCommandEvent &WXUNUSED(event))
{
    Reset();
    ApplyFilter();
}

void LocationsFilter::OnKeyDown(wxKeyEvent &event)
{
    if (wxGetMouseState().LeftIsDown()) return;
    if (event.GetKeyCode() == WXK_ESCAPE && !GetValue().IsEmpty())
    {
        Reset();
        ApplyFilter();
        return;
    }
    event.Skip();
}

void LocationsFilter::OnTimer(wxTimerEvent &WXUNUSED(event))
{
    ApplyFilter();
}
