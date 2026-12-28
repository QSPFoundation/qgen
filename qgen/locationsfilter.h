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

#ifndef _QGEN_LOCATIONS_FILTER_H_
    #define _QGEN_LOCATIONS_FILTER_H_

    #include <wx/wx.h>
    #include <wx/srchctrl.h>
    #include "icontrols.h"

    enum
    {
        ID_FILTER_TIMER = 10250
    };

    class LocationsFilter : public wxSearchCtrl, public ISettingsObserver
    {
        DECLARE_CLASS(LocationsFilter)
        DECLARE_EVENT_TABLE()
    private:
        IControls * _controls;
        wxTimer _timer;

        void OnText(wxCommandEvent &event);
        void OnSearch(wxCommandEvent &event);
        void OnCancel(wxCommandEvent &event);
        void OnKeyDown(wxKeyEvent &event);
        void OnTimer(wxTimerEvent &event);
    public:
        LocationsFilter(wxWindow *parent, wxWindowID id, IControls *controls);
        ~LocationsFilter();

        void OnSettingsUpdated(bool isFromObservable = false);
        void ApplyFilter();
        void Reset();
    };

#endif
