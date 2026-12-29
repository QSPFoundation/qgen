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

#ifndef _QGEN_MAIN_FRAME_H_
    #define _QGEN_MAIN_FRAME_H_

    #include <wx/filedlg.h>
    #include <wx/wfstream.h>
    #include <wx/fdrepdlg.h>
    #include <wx/aboutdlg.h>
    #include <wx/aui/aui.h>
    #include <wx/modalhook.h>
    #include <wx/webrequest.h>
    #include "icontrols.h"
    #include "locationslistbox.h"
    #include "locationsfilter.h"
    #include "locationsnotebook.h"
    #include "searchdialog.h"
    #include "optionsdialog.h"
    #include "updateappdialog.h"
    #include "toolbar.h"
    #include "utils.h"

    #define QGEN_TITLE wxT("Quests Generator")

    enum
    {
        ID_LOCSLIST = 10000,
        ID_TOOLBAR,
        ID_TIMER_AUTO_SAVE,
        ID_TIMER_UPD_INFO,
        ID_TOGGLE,
        ID_TOGGLE_TOOLBAR,
        ID_TOGGLE_STATUSBAR,
        ID_TOGGLE_LISTBOX,
        ID_GAME_NEW,
        ID_GAME_OPEN,
        ID_GAME_MERGE,
        ID_GAME_SAVE,
        ID_GAME_SAVEAS,
        ID_GAME_EXPORT,
        ID_GAME_EXPORTTXT,
        ID_GAME_EXPORTTXT2GAM,
        ID_GAME_IMPORT,
        ID_GAME_IMPORTTXT2GAM,
        ID_GAME_PLAY,
        ID_QGEN_EXIT,
        ID_UTIL_FIND,
        ID_UTIL_FINDNEXT,
        ID_UTIL_FINDPREV,
        ID_UTIL_INF,
        ID_UTIL_OPTIONS,
        ID_FOLDER_CREAT,
        ID_FOLDER_RENAME,
        ID_FOLDER_DEL,
        ID_LOC_CREATE,
        ID_LOC_RENAME,
        ID_LOC_DEL,
        ID_LOC_COPY,
        ID_LOC_REPLACE,
        ID_LOC_PASTE,
        ID_LOC_PASTENEW,
        ID_LOC_CLEAR,
        ID_LOC_SORTASC,
        ID_LOC_SORTDESC,
        ID_LOC_JUMPLOC,
        ID_LOC_JUMPLOCSLIST,
        ID_LOC_EXPAND,
        ID_LOC_COLLAPSE,
        ID_LOC_DESCVISIBLE,
        ID_LOC_ACTVISIBLE,
        ID_ACTION_ADD,
        ID_ACTION_REN,
        ID_ACTION_DEL,
        ID_ACTION_DELALL,
        ID_ACTION_MOVEUP,
        ID_ACTION_MOVEDOWN,
        ID_ACTION_SUBMENU,
        ID_HELP,
        ID_HELP_SEARCH,
        ID_HELP_CHECKUPDATES,
        ID_ABOUT,
        ID_TEXT_UNDO,
        ID_TEXT_REDO,
        ID_TEXT_CUT,
        ID_TEXT_COPY,
        ID_TEXT_PASTE,
        ID_TEXT_DEL,
        ID_TEXT_SELALL,
        ID_TAB_CLOSEALL,
        ID_TAB_CLOSEEXCEPTSELECTED,
        ID_TAB_CLOSESELECTED,
        ID_TAB_FIX
    };

    enum
    {
        STATUS_HINT,
        STATUS_LOCSCOUNT
    };

    class MainFrame : public wxFrame, public ISettingsObserver
    {
        DECLARE_EVENT_TABLE()
    private:
        wxAuiManager _manager;
        wxTimer _timerAutoSave;
        wxTimer _timerUpdInfo;
        bool _isAutoSaveFailed;
        ToolBar * _toolBar;
        wxMenuBar * _menu_bar;
        wxPanel * _locListPanel;
        LocationsFilter * _locFilter;
        LocationsListBox * _locListBox;
        LocationsNotebook * _locNotebook;
        IControls * _controls;
        SearchDialog * _findDlg;

        void OnVersionRequestState(wxWebRequestEvent &event);
        void OnExit(wxCommandEvent &event);
        void OnQuit(wxCloseEvent &event);
        void OnActivate(wxActivateEvent &event);
        void OnActivateApp(wxActivateEvent &event);
        void OnDropFiles(wxDropFilesEvent &event);
        void OnSysColourChanged(wxSysColourChangedEvent &event);
        void OnChmHelp(wxCommandEvent &event);
        void OnSearchHelp(wxCommandEvent &event);
        void OnCheckUpdates(wxCommandEvent &event);
        void OnAbout(wxCommandEvent &event);
        void OnLoadFile(wxCommandEvent &event);
        void OnSaveQuestAs(wxCommandEvent &event);
        void OnSaveQuest(wxCommandEvent &event);
        void OnNewGame(wxCommandEvent &event);
        void OnMergeQuest(wxCommandEvent &event);
        void OnPlayQuest(wxCommandEvent &event);
        void OnExportTxtFile(wxCommandEvent &event);
        void OnExportTxt2Gam(wxCommandEvent &event);
        void OnImportTxt2Gam(wxCommandEvent &event);
        void OnCreateFolder(wxCommandEvent &event);
        void OnRenameFolder(wxCommandEvent &event);
        void OnDeleteFolder(wxCommandEvent &event);
        void OnCreateLocation(wxCommandEvent &event);
        void OnDeleteLocation(wxCommandEvent &event);
        void OnRenameLocation(wxCommandEvent &event);
        void OnClearLocation(wxCommandEvent &event);
        void OnCopyLocation(wxCommandEvent &event);
        void OnPasteLocation(wxCommandEvent &event);
        void OnSortLocations(wxCommandEvent &event);
        void OnJumpLocation(wxCommandEvent &event);
        void OnJumpLocationsList(wxCommandEvent &event);
        void OnExpandLocation(wxCommandEvent &event);
        void OnCollapseLocation(wxCommandEvent &event);
        void OnToggleToolbar(wxCommandEvent &event);
        void OnToggleLocations(wxCommandEvent &event);
        void OnToggleStatusbar(wxCommandEvent &event);
        void OnFindDialog(wxCommandEvent &event);
        void OnFindNext(wxCommandEvent &event);
        void OnQuestInformation(wxCommandEvent &event);
        void OnOptionsDialog(wxCommandEvent &event);
        void OnCreateAction(wxCommandEvent &event);
        void OnDeleteAction(wxCommandEvent &event);
        void OnDeleteAllActions(wxCommandEvent &event);
        void OnRenameAction(wxCommandEvent &event);
        void OnMoveActionUp(wxCommandEvent &event);
        void OnMoveActionDown(wxCommandEvent &event);
        void OnUndoText(wxCommandEvent &event);
        void OnRedoText(wxCommandEvent &event);
        void OnCopyText(wxCommandEvent &event);
        void OnCutText(wxCommandEvent &event);
        void OnPasteText(wxCommandEvent &event);
        void OnDeleteText(wxCommandEvent &event);
        void OnSelectAllText(wxCommandEvent &event);
        void OnTabMenu(wxCommandEvent &event);
        void OnFixPage(wxCommandEvent &event);
        void OnLocDescVisible(wxCommandEvent &event);
        void OnLocActsVisible(wxCommandEvent &event);
        void OnUpdateMenuItems(wxMenuEvent &event);
        void OnUpdateCommand(wxUpdateUIEvent &event);
        void OnTimerAutoSave(wxTimerEvent &event);
        void OnTimerUpdateInfo(wxTimerEvent &event);
        void OnKeyDown(wxKeyEvent &event);

        void CreateControls();
        void CreateMenuBar();
        void UpdateMenuBitmaps();
        void CreateMainStatusBar();
        void CreateMainToolBar();
        void CreateLocListBox();
        void CreateNotebook();
        void LoadLayout();
        void SaveLayout();
        void UpdateLocationsCount();
        bool CloseCurrentGame();
        void AutoSave();
        bool SelectTxt2Gam();
        void TogglePaneVisibility(const wxString &paneName);
        virtual bool TryBefore(wxEvent &event);

    public:
        MainFrame(IControls *controls);
        ~MainFrame();

        bool Create(const wxSize& size = wxDefaultSize, long style = wxDEFAULT_FRAME_STYLE);
        void OnSettingsUpdated(bool isFromObservable = false);
        LocationsListBox *GetLocListBox() const { return _locListBox; }
        LocationsFilter *GetLocFilter() const { return _locFilter; }
        LocationsNotebook *GetNotebook() const { return _locNotebook; }
        void UpdateTitle();
        void OpenGame(const wxString &path);
        void CheckLatestVersion(int type);
    };

#endif
