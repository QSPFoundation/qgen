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

#include "mainframe.h"
#include "game.h"
#include "dockart.h"
#include "icons.h"

static const CommandIcon MenuIcons[] =
{
    { ID_GAME_NEW, SVG_FILE_PLUS },
    { ID_GAME_OPEN, SVG_FOLDER_OPEN },
    { ID_GAME_SAVE, SVG_SAVE },
    { ID_QGEN_EXIT, SVG_LOG_OUT },
    { ID_GAME_PLAY, SVG_PLAY },
    { ID_UTIL_FIND, SVG_SEARCH },
    { ID_UTIL_INF, SVG_INFO },
    { ID_TEXT_UNDO, SVG_UNDO },
    { ID_TEXT_REDO, SVG_REDO },
    { ID_TEXT_CUT, SVG_SCISSORS },
    { ID_TEXT_COPY, SVG_COPY },
    { ID_TEXT_PASTE, SVG_CLIPBOARD_PASTE },
    { ID_TEXT_DEL, SVG_DELETE },
    { ID_HELP, SVG_CIRCLE_HELP },
    { ID_HELP_SEARCH, SVG_BOOK_SEARCH }
};

BEGIN_EVENT_TABLE(MainFrame, wxFrame)
    EVT_CLOSE(MainFrame::OnQuit)
    EVT_ACTIVATE(MainFrame::OnActivate)
    EVT_DROP_FILES(MainFrame::OnDropFiles)
    EVT_SYS_COLOUR_CHANGED(MainFrame::OnSysColourChanged)
    EVT_MENU(ID_QGEN_EXIT, MainFrame::OnExit)
    EVT_MENU(ID_TOGGLE_TOOLBAR, MainFrame::OnToggleToolbar)
    EVT_MENU(ID_TOGGLE_LISTBOX, MainFrame::OnToggleLocations)
    EVT_MENU(ID_TOGGLE_STATUSBAR, MainFrame::OnToggleStatusbar)
    EVT_MENU(ID_TAB_CLOSEALL, MainFrame::OnTabMenu)
    EVT_MENU(ID_TAB_CLOSEEXCEPTSELECTED, MainFrame::OnTabMenu)
    EVT_MENU(ID_TAB_CLOSESELECTED, MainFrame::OnTabMenu)
    EVT_MENU(ID_TAB_FIX, MainFrame::OnFixPage)
    EVT_MENU(ID_HELP, MainFrame::OnChmHelp)
    EVT_MENU(ID_HELP_SEARCH, MainFrame::OnSearchHelp)
    EVT_MENU(ID_HELP_CHECKUPDATES, MainFrame::OnCheckUpdates)
    EVT_MENU(ID_FOLDER_CREAT, MainFrame::OnCreateFolder)
    EVT_MENU(ID_FOLDER_RENAME, MainFrame::OnRenameFolder)
    EVT_MENU(ID_FOLDER_DEL, MainFrame::OnDeleteFolder)
    EVT_MENU(ID_LOC_DESCVISIBLE, MainFrame::OnLocDescVisible)
    EVT_MENU(ID_LOC_ACTVISIBLE, MainFrame::OnLocActsVisible)
    EVT_MENU(ID_LOC_CREATE, MainFrame::OnCreateLocation)
    EVT_MENU(ID_LOC_DEL, MainFrame::OnDeleteLocation)
    EVT_MENU(ID_LOC_RENAME, MainFrame::OnRenameLocation)
    EVT_MENU(ID_LOC_CLEAR, MainFrame::OnClearLocation)
    EVT_MENU(ID_LOC_COPY, MainFrame::OnCopyLocation)
    EVT_MENU(ID_LOC_REPLACE, MainFrame::OnPasteLocation)
    EVT_MENU(ID_LOC_PASTE, MainFrame::OnPasteLocation)
    EVT_MENU(ID_LOC_PASTENEW, MainFrame::OnPasteLocation)
    EVT_MENU(ID_LOC_SORTASC, MainFrame::OnSortLocations)
    EVT_MENU(ID_LOC_SORTDESC, MainFrame::OnSortLocations)
    EVT_MENU(ID_LOC_JUMPLOC, MainFrame::OnJumpLocation)
    EVT_MENU(ID_LOC_JUMPLOCSLIST, MainFrame::OnJumpLocationsList)
    EVT_MENU(ID_LOC_EXPAND, MainFrame::OnExpandLocation)
    EVT_MENU(ID_LOC_COLLAPSE, MainFrame::OnCollapseLocation)
    EVT_MENU(ID_ACTION_ADD, MainFrame::OnCreateAction)
    EVT_MENU(ID_ACTION_DEL, MainFrame::OnDeleteAction)
    EVT_MENU(ID_ACTION_DELALL, MainFrame::OnDeleteAllActions)
    EVT_MENU(ID_ACTION_REN, MainFrame::OnRenameAction)
    EVT_MENU(ID_ACTION_MOVEUP, MainFrame::OnMoveActionUp)
    EVT_MENU(ID_ACTION_MOVEDOWN, MainFrame::OnMoveActionDown)
    EVT_MENU(ID_GAME_NEW, MainFrame::OnNewGame)
    EVT_MENU(ID_GAME_OPEN, MainFrame::OnLoadFile)
    EVT_MENU(ID_GAME_SAVE, MainFrame::OnSaveQuest)
    EVT_MENU(ID_GAME_SAVEAS, MainFrame::OnSaveQuestAs)
    EVT_MENU(ID_GAME_MERGE, MainFrame::OnMergeQuest)
    EVT_MENU(ID_GAME_PLAY, MainFrame::OnPlayQuest)
    EVT_MENU(ID_UTIL_FIND, MainFrame::OnFindDialog)
    EVT_MENU(ID_UTIL_FINDNEXT, MainFrame::OnFindNext)
    EVT_MENU(ID_UTIL_FINDPREV, MainFrame::OnFindNext)
    EVT_MENU(ID_UTIL_INF, MainFrame::OnQuestInformation)
    EVT_MENU(ID_UTIL_OPTIONS, MainFrame::OnOptionsDialog)
    EVT_MENU(ID_TEXT_UNDO, MainFrame::OnUndoText)
    EVT_MENU(ID_TEXT_REDO, MainFrame::OnRedoText)
    EVT_MENU(ID_TEXT_COPY, MainFrame::OnCopyText)
    EVT_MENU(ID_TEXT_PASTE, MainFrame::OnPasteText)
    EVT_MENU(ID_TEXT_CUT, MainFrame::OnCutText)
    EVT_MENU(ID_TEXT_DEL, MainFrame::OnDeleteText)
    EVT_MENU(ID_TEXT_SELALL, MainFrame::OnSelectAllText)
    EVT_MENU(ID_GAME_EXPORTTXT, MainFrame::OnExportTxtFile)
    EVT_MENU(ID_GAME_EXPORTTXT2GAM, MainFrame::OnExportTxt2Gam)
    EVT_MENU(ID_GAME_IMPORTTXT2GAM, MainFrame::OnImportTxt2Gam)
    EVT_MENU(ID_ABOUT, MainFrame::OnAbout)
    EVT_MENU_OPEN(MainFrame::OnUpdateMenuItems)
    EVT_UPDATE_UI(wxID_ANY, MainFrame::OnUpdateCommand)
    EVT_TIMER(ID_TIMER_AUTO_SAVE, MainFrame::OnTimerAutoSave)
    EVT_TIMER(ID_TIMER_UPD_INFO, MainFrame::OnTimerUpdateInfo)
    EVT_KEY_DOWN(MainFrame::OnKeyDown)
END_EVENT_TABLE()

MainFrame::MainFrame(IControls *controls) :
    _timerAutoSave(this, ID_TIMER_AUTO_SAVE),
    _timerUpdInfo(this, ID_TIMER_UPD_INFO)
{
    Bind(wxEVT_WEBREQUEST_STATE, &MainFrame::OnVersionRequestState, this);

    wxTheApp->Bind(wxEVT_ACTIVATE_APP, &MainFrame::OnActivateApp, this);

    _controls = controls;
    Create(wxSize(640, 480), wxDEFAULT_FRAME_STYLE);
    _timerUpdInfo.Start(500);
    _findDlg = NULL;
    _isAutoSaveFailed = false;

    OnSettingsUpdated();
    _controls->GetSettings()->AddObserver(this);
}

MainFrame::~MainFrame()
{
    _controls->GetSettings()->RemoveObserver(this);
    wxTheApp->Unbind(wxEVT_ACTIVATE_APP, &MainFrame::OnActivateApp, this);

    _manager.UnInit();
}

bool MainFrame::Create(const wxSize &size, long style)
{
    bool res = wxFrame::Create(NULL, wxID_ANY, wxEmptyString, wxDefaultPosition, size, style);
    if (res)
    {
#ifdef __WXMSW__
        SetIcons(wxIconBundle(wxT("qgen"), NULL));
#endif
        SetMinSize(wxSize(550, 300));
        DragAcceptFiles(true);
        CreateControls();
    }
    return res;
}

void MainFrame::CreateControls()
{
    _manager.SetManagedWindow(this);
    CreateMainStatusBar();
    CreateMenuBar();
    CreateMainToolBar();
    CreateNotebook();
    CreateLocListBox();

    _manager.AddPane(_locNotebook, wxAuiPaneInfo().CenterPane().Name(wxT("LocationNotebook")));

    _manager.AddPane(_toolBar, wxAuiPaneInfo().ToolbarPane().
        Name(wxT("Toolbar")).Top().LeftDockable(false).RightDockable(false).Floatable(true));

    _manager.AddPane(_locListPanel, wxAuiPaneInfo().Left().
        Layer(1).PinButton().MaximizeButton().Name(wxT("LocationList")));

    LoadLayout();
    _manager.Update();
}

void MainFrame::CreateMenuBar()
{
    wxMenu *file_menu = new wxMenu;
    file_menu->Append(ID_GAME_NEW, wxT("-"));
    file_menu->Append(ID_GAME_OPEN, wxT("-"));
    file_menu->Append(ID_GAME_MERGE, wxT("-"));
    file_menu->AppendSeparator();
    file_menu->Append(ID_GAME_SAVE, wxT("-"));
    file_menu->Append(ID_GAME_SAVEAS, wxT("-"));
    file_menu->AppendSeparator();

    wxMenu *file_sub_exp_menu = new wxMenu;
    wxMenu *file_sub_imp_menu = new wxMenu;
    file_sub_exp_menu->Append(ID_GAME_EXPORTTXT, wxT("-"));
    file_sub_exp_menu->Append(ID_GAME_EXPORTTXT2GAM, wxT("-"));
    file_sub_imp_menu->Append(ID_GAME_IMPORTTXT2GAM, wxT("-"));

    file_menu->Append(ID_GAME_EXPORT, wxT("-"), file_sub_exp_menu);
    file_menu->Append(ID_GAME_IMPORT, wxT("-"), file_sub_imp_menu);
    file_menu->AppendSeparator();
    file_menu->Append(ID_QGEN_EXIT, wxT("-"));

    wxMenu *util_menu = new wxMenu;
    util_menu->Append(ID_GAME_PLAY, wxT("-"));
    util_menu->Append(ID_UTIL_INF, wxT("-"));
    util_menu->AppendSeparator();
    util_menu->Append(ID_UTIL_FIND, wxT("-"));
    util_menu->Append(ID_UTIL_FINDNEXT, wxT("-"));
    util_menu->Append(ID_UTIL_FINDPREV, wxT("-"));
    util_menu->AppendSeparator();
    util_menu->Append(ID_UTIL_OPTIONS, wxT("-"));

    wxMenu *loc_menu = new wxMenu;
    loc_menu->Append(ID_LOC_CREATE, wxT("-"));
    loc_menu->Append(ID_LOC_RENAME, wxT("-"));
    loc_menu->Append(ID_LOC_DEL, wxT("-"));
    loc_menu->AppendSeparator();
    loc_menu->Append(ID_FOLDER_CREAT, wxT("-"));
    loc_menu->Append(ID_FOLDER_RENAME, wxT("-"));
    loc_menu->Append(ID_FOLDER_DEL, wxT("-"));
    loc_menu->AppendSeparator();
    loc_menu->Append(ID_LOC_COPY, wxT("-"));
    loc_menu->Append(ID_LOC_PASTE, wxT("-"));
    loc_menu->Append(ID_LOC_REPLACE, wxT("-"));
    loc_menu->Append(ID_LOC_PASTENEW, wxT("-"));
    loc_menu->Append(ID_LOC_CLEAR, wxT("-"));
    loc_menu->AppendSeparator();

    wxMenu *loc_action_sub_menu = new wxMenu;

    loc_action_sub_menu->Append(ID_ACTION_ADD, wxT("-"));
    loc_action_sub_menu->Append(ID_ACTION_REN, wxT("-"));
    loc_action_sub_menu->Append(ID_ACTION_DEL, wxT("-"));
    loc_action_sub_menu->AppendSeparator();
    loc_action_sub_menu->Append(ID_ACTION_MOVEUP, wxT("-"));
    loc_action_sub_menu->Append(ID_ACTION_MOVEDOWN, wxT("-"));
    loc_action_sub_menu->AppendSeparator();
    loc_action_sub_menu->Append(ID_ACTION_DELALL, wxT("-"));
    loc_menu->Append(ID_ACTION_SUBMENU, wxT("-"), loc_action_sub_menu);

    loc_menu->AppendSeparator();

    loc_menu->Append(ID_LOC_SORTASC, wxT("-"));
    loc_menu->Append(ID_LOC_SORTDESC, wxT("-"));
    loc_menu->AppendSeparator();
    loc_menu->Append(ID_LOC_JUMPLOC, wxT("-"));
    loc_menu->Append(ID_LOC_JUMPLOCSLIST, wxT("-"));

    wxMenu *text_menu = new wxMenu;
    text_menu->Append(ID_TEXT_UNDO, wxT("-"));
    text_menu->Append(ID_TEXT_REDO, wxT("-"));
    text_menu->AppendSeparator();
    text_menu->Append(ID_TEXT_CUT, wxT("-"));
    text_menu->Append(ID_TEXT_COPY, wxT("-"));
    text_menu->Append(ID_TEXT_PASTE, wxT("-"));
    text_menu->Append(ID_TEXT_DEL, wxT("-"));
    text_menu->AppendSeparator();
    text_menu->Append(ID_TEXT_SELALL, wxT("-"));

    wxMenu *list_controls = new wxMenu;
    list_controls->Append(ID_TOGGLE_TOOLBAR, wxT("-"), wxEmptyString, wxITEM_CHECK);
    list_controls->Append(ID_TOGGLE_LISTBOX, wxT("-"), wxEmptyString, wxITEM_CHECK);
    list_controls->Append(ID_TOGGLE_STATUSBAR, wxT("-"), wxEmptyString, wxITEM_CHECK);

    wxMenu *view_menu = new wxMenu;
    view_menu->Append(ID_TOGGLE, wxT("-"), list_controls);
    view_menu->AppendSeparator();
    view_menu->Append(ID_TAB_CLOSEALL, wxT("-"));
    view_menu->Append(ID_TAB_CLOSEEXCEPTSELECTED, wxT("-"));
    view_menu->Append(ID_TAB_CLOSESELECTED, wxT("-"));
    view_menu->AppendSeparator();
    view_menu->Append(ID_TAB_FIX, wxT("-"));
    view_menu->AppendSeparator();
    view_menu->Append(ID_LOC_DESCVISIBLE, wxT("-"));
    view_menu->Append(ID_LOC_ACTVISIBLE, wxT("-"));

    wxMenu *help_menu = new wxMenu;
    help_menu->Append(ID_HELP, wxT("-"));
    help_menu->Append(ID_HELP_SEARCH, wxT("-"));
    help_menu->AppendSeparator();
    help_menu->Append(ID_HELP_CHECKUPDATES, wxT("-"));
    help_menu->Append(ID_ABOUT, wxT("-"));

    _menu_bar = new wxMenuBar;
    _menu_bar->Append(file_menu, wxT("-"));
    _menu_bar->Append(util_menu, wxT("-"));
    _menu_bar->Append(loc_menu, wxT("-"));
    _menu_bar->Append(text_menu, wxT("-"));
    _menu_bar->Append(view_menu, wxT("-"));
    _menu_bar->Append(help_menu, wxT("-"));
    SetMenuBar(_menu_bar);
    UpdateMenuBitmaps();
}

void MainFrame::UpdateMenuBitmaps()
{
    wxColour backColor(wxSystemSettings::GetColour(wxSYS_COLOUR_MENU));
    for (size_t i = 0; i < WXSIZEOF(MenuIcons); ++i)
    {
        wxMenu *menu;
        size_t pos;
        _menu_bar->FindItem(MenuIcons[i].Id, &menu);
        wxMenuItem *item = menu->FindChildItem(MenuIcons[i].Id, &pos);
        menu->Remove(item);
        item->SetBitmap(Icons::GetBitmap(MenuIcons[i].Svg, 16, backColor));
        menu->Insert(pos, item);
    }
}

void MainFrame::CreateMainStatusBar()
{
    const int widths[] = { -1, FromDIP(130) };
    CreateStatusBar(WXSIZEOF(widths));
    SetStatusWidths(WXSIZEOF(widths), widths);
}

void MainFrame::CreateMainToolBar()
{
    _toolBar = new ToolBar(this, ID_TOOLBAR, _controls);
}

void MainFrame::OnSettingsUpdated(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    wxMenuBar *menuBar = GetMenuBar();
    // Menu
    menuBar->SetMenuLabel(0, _("&Game"));
    menuBar->SetMenuLabel(1, _("&Utilities"));
    menuBar->SetMenuLabel(2, _("&Locations"));
    menuBar->SetMenuLabel(3, _("&Text"));
    menuBar->SetMenuLabel(4, _("&View"));
    menuBar->SetMenuLabel(5, _("&Help"));
    // Game
    menuBar->SetLabel(ID_GAME_NEW, _("&New\tCtrl+N"));
    menuBar->SetHelpString(ID_GAME_NEW, _("Create a new game"));
    menuBar->SetLabel(ID_GAME_OPEN, _("&Open...\tCtrl+O"));
    menuBar->SetHelpString(ID_GAME_OPEN, _("Open a game file"));
    menuBar->SetLabel(ID_GAME_MERGE, _("&Merge game...\tCtrl+M"));
    menuBar->SetHelpString(ID_GAME_MERGE, _("Add locations from another game"));
    menuBar->SetLabel(ID_GAME_SAVE, _("&Save\tCtrl+S"));
    menuBar->SetHelpString(ID_GAME_SAVE, _("Save the game"));
    menuBar->SetLabel(ID_GAME_SAVEAS, _("Save &as...\tCtrl+W"));
    menuBar->SetHelpString(ID_GAME_SAVEAS, _("Save the game into another file..."));
    menuBar->SetLabel(ID_GAME_EXPORT, _("&Export"));
    menuBar->SetLabel(ID_GAME_EXPORTTXT, _("Text file..."));
    menuBar->SetLabel(ID_GAME_EXPORTTXT2GAM,  _("Text file in TXT2GAM format..."));
    menuBar->SetLabel(ID_GAME_IMPORT, _("&Import"));
    menuBar->SetLabel(ID_GAME_IMPORTTXT2GAM,  _("Text file in TXT2GAM format..."));
    menuBar->SetLabel(ID_QGEN_EXIT, _("&Exit\tAlt+X"));
    menuBar->SetHelpString(ID_QGEN_EXIT, _("Close program"));
    // Utilities
    menuBar->SetLabel(ID_GAME_PLAY, _("&Run game\tF5"));
    menuBar->SetHelpString(ID_GAME_PLAY, _("Run the current game"));
    menuBar->SetLabel(ID_UTIL_FIND, _("&Find / Replace\tCtrl+F"));
    menuBar->SetHelpString(ID_UTIL_FIND, _("Find / replace some text"));
    menuBar->SetLabel(ID_UTIL_FINDNEXT, _("Find &next\tF3"));
    menuBar->SetHelpString(ID_UTIL_FINDNEXT, _("Find the next occurrence of the text"));
    menuBar->SetLabel(ID_UTIL_FINDPREV, _("Find &previous\tShift+F3"));
    menuBar->SetHelpString(ID_UTIL_FINDPREV, _("Find the previous occurrence of the text"));
    menuBar->SetLabel(ID_UTIL_INF, _("&Game info\tCtrl+I"));
    menuBar->SetHelpString(ID_UTIL_INF, _("Show short statistics"));
    menuBar->SetLabel(ID_UTIL_OPTIONS, _("&Settings...\tCtrl+P"));
    // Locations
    menuBar->SetLabel(ID_LOC_CREATE, _("&Create...\tF7"));
    menuBar->SetHelpString(ID_LOC_CREATE, _("Create a location"));
    menuBar->SetLabel(ID_LOC_RENAME, _("&Rename...\tF6"));
    menuBar->SetHelpString(ID_LOC_RENAME,  _("Rename the location"));
    menuBar->SetLabel(ID_LOC_DEL, _("&Delete\tF8"));
    menuBar->SetHelpString(ID_LOC_DEL, _("Delete the location"));
    menuBar->SetLabel(ID_FOLDER_CREAT, _("Create folder..."));
    menuBar->SetHelpString(ID_FOLDER_CREAT, _("Create a folder for locations"));
    menuBar->SetLabel(ID_FOLDER_RENAME, _("Rename folder..."));
    menuBar->SetHelpString(ID_FOLDER_RENAME, _("Rename the selected folder"));
    menuBar->SetLabel(ID_FOLDER_DEL, _("Delete folder"));
    menuBar->SetHelpString(ID_FOLDER_DEL, _("Delete the folder, but keep locations"));
    menuBar->SetLabel(ID_LOC_COPY, _("&Copy\tCtrl+Shift+C"));
    menuBar->SetHelpString(ID_LOC_COPY, _("Copy the selected location to the clipboard"));
    menuBar->SetLabel(ID_LOC_PASTE, _("&Paste\tCtrl+Shift+V"));
    menuBar->SetHelpString(ID_LOC_PASTE, _("Paste location from the clipboard"));
    menuBar->SetLabel(ID_LOC_REPLACE, _("&Replace\tCtrl+Shift+R"));
    menuBar->SetHelpString(ID_LOC_REPLACE, _("Replace the selected location with the clipboard data"));
    menuBar->SetLabel(ID_LOC_PASTENEW, _("P&aste in...\tCtrl+Shift+N"));
    menuBar->SetHelpString(ID_LOC_PASTENEW, _("Paste the clipboard data to a new location"));
    menuBar->SetLabel(ID_LOC_CLEAR, _("C&lear\tCtrl+Shift+D"));
    menuBar->SetHelpString(ID_LOC_CLEAR, _("Clear the location"));
    menuBar->SetLabel(ID_ACTION_SUBMENU, _("&Actions"));
    menuBar->SetLabel(ID_ACTION_ADD, _("&Create...\tAlt+F7"));
    menuBar->SetHelpString(ID_ACTION_ADD, _("Create an action at the selected location"));
    menuBar->SetLabel(ID_ACTION_REN, _("&Rename...\tAlt+F6"));
    menuBar->SetHelpString(ID_ACTION_REN, _("Rename the selected action"));
    menuBar->SetLabel(ID_ACTION_DEL, _("&Delete\tAlt+F8"));
    menuBar->SetHelpString(ID_ACTION_DEL, _("Delete the selected action"));
    menuBar->SetLabel(ID_ACTION_MOVEUP, _("Move &up"));
    menuBar->SetHelpString(ID_ACTION_MOVEUP, _("Move the selected action up"));
    menuBar->SetLabel(ID_ACTION_MOVEDOWN, _("Move do&wn"));
    menuBar->SetHelpString(ID_ACTION_MOVEDOWN, _("Move the selected action down"));
    menuBar->SetLabel(ID_ACTION_DELALL, _("D&elete all\tAlt+F10"));
    menuBar->SetLabel(ID_LOC_SORTASC, _("So&rt ascending\tCtrl+Shift+O"));
    menuBar->SetLabel(ID_LOC_SORTDESC, _("Sor&t descending\tCtrl+Shift+P"));
    menuBar->SetLabel(ID_LOC_JUMPLOC, _("G&o to location under cursor\tCtrl+G"));
    menuBar->SetLabel(ID_LOC_JUMPLOCSLIST, _("Go to location l&ist\tCtrl+E"));
    // Text
    menuBar->SetLabel(ID_TEXT_UNDO, _("&Undo\tCtrl+Z"));
    menuBar->SetLabel(ID_TEXT_REDO, _("&Redo\tCtrl+Y"));
    menuBar->SetLabel(ID_TEXT_CUT, _("&Cut\tCtrl+X"));
    menuBar->SetLabel(ID_TEXT_COPY, _("C&opy\tCtrl+C"));
    menuBar->SetLabel(ID_TEXT_PASTE, _("&Paste\tCtrl+V"));
    menuBar->SetLabel(ID_TEXT_DEL, _("&Delete\tCtrl+D"));
    menuBar->SetLabel(ID_TEXT_SELALL, _("S&elect all\tCtrl+A"));
    // View
    menuBar->SetLabel(ID_TOGGLE, _("&Window list"));
    menuBar->SetLabel(ID_TOGGLE_TOOLBAR, _("&Toolbar\tAlt+Shift+T"));
    menuBar->SetLabel(ID_TOGGLE_LISTBOX, _("&Location list\tAlt+Shift+L"));
    menuBar->SetLabel(ID_TOGGLE_STATUSBAR, _("&Statusbar\tAlt+Shift+S"));
    menuBar->SetLabel(ID_TAB_CLOSEALL, _("&Close all tabs\tCtrl+Shift+F4"));
    menuBar->SetLabel(ID_TAB_CLOSEEXCEPTSELECTED, _("Close all tabs &except current"));
    menuBar->SetLabel(ID_TAB_CLOSESELECTED, _("Close c&urrent tab\tCtrl+F4"));
    menuBar->SetLabel(ID_TAB_FIX, _("Pin/Unpin &tab"));
    menuBar->SetLabel(ID_LOC_DESCVISIBLE, _("Show/Hide location &description\tAlt+Shift+D"));
    menuBar->SetLabel(ID_LOC_ACTVISIBLE, _("Show/Hide location &actions\tAlt+Shift+A"));
    // Help
    menuBar->SetLabel(ID_HELP, _("&Help\tF1"));
    menuBar->SetLabel(ID_HELP_SEARCH, _("Help by &keyword\tCtrl+F1"));
    menuBar->SetLabel(ID_HELP_CHECKUPDATES, _("Check for latest version"));
    menuBar->SetLabel(ID_ABOUT, _("&About..."));

    _manager.GetPane(_locListPanel).Caption(_("Locations"));
    _locFilter->SetDescriptiveText(_("Filter"));

    _locListPanel->SetBackgroundColour(settings->GetBaseBackColour());
    _locListPanel->Refresh();

    _manager.SetArtProvider(new DockArt(settings));
    _manager.Update();

    if (settings->GetAutoSave())
        _timerAutoSave.StartOnce(settings->GetAutoSaveInterval() * 60000);
    else
        _timerAutoSave.Stop();
}

void MainFrame::OnExit(wxCommandEvent &WXUNUSED(event))
{
    Close();
}

void MainFrame::OnVersionRequestState(wxWebRequestEvent &event)
{
    switch (event.GetState())
    {
        case wxWebRequest::State_Completed:
            _controls->ProcessVersionResult(event.GetResponse().AsString(), event.GetId());
            break;
        case wxWebRequest::State_Failed:
        case wxWebRequest::State_Unauthorized:
            _controls->ProcessVersionResult(wxEmptyString, event.GetId());
            break;
    }
}

void MainFrame::OnNewGame(wxCommandEvent &WXUNUSED(event))
{
    if (CloseCurrentGame())
    {
        _controls->NewGame();
        UpdateTitle();
    }
}

void MainFrame::OnQuit(wxCloseEvent &event)
{
    if (CloseCurrentGame())
    {
        SaveLayout();
        event.Skip();
    }
}

void MainFrame::OnActivate(wxActivateEvent &event)
{
    event.Skip();
    if (!event.GetActive()) _locListBox->HideTip();
}

void MainFrame::OnActivateApp(wxActivateEvent &event)
{
    event.Skip();
    if (event.GetActive()) return;
    if (_controls->GetSettings()->GetAutoSaveOnFocusLoss() && wxModalDialogHook::GetOpenCount() == 0)
        CallAfter(&MainFrame::AutoSave);
}

void MainFrame::OnDropFiles(wxDropFilesEvent &event)
{
    if (event.GetNumberOfFiles() > 0)
        CallAfter(&MainFrame::OpenGame, *event.GetFiles());
}

void MainFrame::OnSysColourChanged(wxSysColourChangedEvent &event)
{
    UpdateMenuBitmaps();
    event.Skip();
}

void MainFrame::OnAbout(wxCommandEvent &WXUNUSED(event))
{
    wxAboutDialogInfo info;
    info.SetIcon(wxBitmapBundle::FromSVG(SVG_QGEN, wxSize(48, 48)).GetIconFor(this));
    info.SetName(QGEN_TITLE);
    info.SetCopyright(wxT("QSP Foundation, 2001-2026"));
    info.SetDescription(wxString::Format(_("Version: %s\nBuilt: %s\n\nUsed: %s"),
        QGEN_VER, wxT(__DATE__) wxT(", ") wxT(__TIME__), wxGetLibraryVersionInfo().ToString()));
    info.SetWebSite(wxT("https://qsp.org"));
    info.AddDeveloper(wxT("BaxZzZz [baxzzzz@gmail.com]"));
    info.AddDeveloper(wxT("Byte [byte@qsp.org]"));
    info.AddDeveloper(wxT("Nex [nex@otaku.ru]"));
    info.AddDeveloper(wxT("rrock.ru [rrock.ru@gmail.com]"));
    wxAboutBox(info);
}

void MainFrame::OnLoadFile(wxCommandEvent &WXUNUSED(event))
{
    if (CloseCurrentGame())
    {
        wxFileDialog dialog(this,
            _("Open game file"), wxEmptyString, wxEmptyString,
            _("QSP games (*.qsp;*.gam)|*.qsp;*.gam"), wxFD_OPEN);
        dialog.CenterOnParent();
        if (dialog.ShowModal() == wxID_OK)
        {
            if (_controls->LoadGame(dialog.GetPath()))
                UpdateTitle();
            else
                _controls->ShowMessage(QGEN_MSG_CANTLOADGAME);
        }
    }
}

void MainFrame::OnSaveQuestAs(wxCommandEvent &WXUNUSED(event))
{
    wxFileDialog dialog(this,
        _("Save game file"), wxEmptyString, wxT("game.qsp"),
        _("QSP games (*.qsp)|*.qsp"), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
    dialog.CenterOnParent();
    if (dialog.ShowModal() == wxID_OK)
    {
        wxString password;
        wxPasswordEntryDialog dlgEntry(this,
            _("Enter the password:"),
            _("Game password"), wxEmptyString);
        if (dlgEntry.ShowModal() != wxID_CANCEL) password = dlgEntry.GetValue();
        if (password.IsEmpty()) password = QGEN_PASSWD;
        if (_controls->SaveGame(dialog.GetPath(), password))
            UpdateTitle();
        else
            _controls->ShowMessage(QGEN_MSG_CANTSAVEGAME);
    }
}

void MainFrame::OnSaveQuest(wxCommandEvent &WXUNUSED(event))
{
    wxCommandEvent dummy;
    if (!_controls->SaveGameWithCheck()) OnSaveQuestAs(dummy);
}

void MainFrame::CreateLocListBox()
{
    _locListPanel = new wxPanel(this, ID_LOCSLIST);
    _locFilter = new LocationsFilter(_locListPanel, wxID_ANY, _controls);
    _locListBox = new LocationsListBox(_locListPanel, this, wxID_ANY, _controls);
    wxSizer *sizer = new wxBoxSizer(wxVERTICAL);
    sizer->Add(_locFilter, 0, wxGROW);
    sizer->Add(_locListBox, 1, wxTOP|wxGROW, 2);
    _locListPanel->SetSizer(sizer);
}

void MainFrame::CreateNotebook()
{
    _locNotebook = new LocationsNotebook(this, wxID_ANY, _controls);
}

void MainFrame::LoadLayout()
{
    Settings *settings = _controls->GetSettings();
    SetSize(settings->GetLeftFramePos(), settings->GetTopFramePos(),
        settings->GetFrameWidth(), settings->GetFrameHeight());
    Maximize(settings->GetMaximizeFrame());
    wxStatusBar *statusBar = GetStatusBar();
    if (settings->GetShowStatusBar())
    {
        if (!statusBar) CreateMainStatusBar();
    }
    else
    {
        if (statusBar)
        {
            SetStatusBar(NULL);
            statusBar->Destroy();
        }
    }

    _manager.LoadPerspective(settings->GetPanelsConfig());
    wxAuiPaneInfo &locsListPane = _manager.GetPane(_locListPanel);
    locsListPane.Caption(_("Locations")).MinimizeButton(false);
    _manager.RestoreMaximizedPane();
}

void MainFrame::SaveLayout()
{
    Settings *settings = _controls->GetSettings();
    if (IsMaximized())
    {
        settings->SetMaximizeFrame(true);
        Maximize(false);
    }
    else
        settings->SetMaximizeFrame(false);
    settings->SetShowStatusBar(GetStatusBar() != NULL);
    if (IsFullScreen()) ShowFullScreen(false);
    if (IsIconized()) Iconize(false);
    settings->SetPanelsConfig(_manager.SavePerspective());
    wxRect r = GetRect();
    settings->SetLeftFramePos(r.GetLeft());
    settings->SetTopFramePos(r.GetTop());
    settings->SetFrameWidth(r.GetWidth());
    settings->SetFrameHeight(r.GetHeight());
}

void MainFrame::TogglePaneVisibility(const wxString &paneName)
{
    size_t i, count;
    wxAuiPaneInfoArray& allPanes = _manager.GetAllPanes();
    for (i = 0, count = allPanes.GetCount(); i < count; ++i)
    {
        wxAuiPaneInfo& pane = allPanes.Item(i);
        if (pane.name == paneName)
        {
            if (pane.IsShown())
                _manager.ClosePane(pane);
            else
                pane.Show();
            _manager.Update();
            break;
        }
    }
}

void MainFrame::OnToggleToolbar(wxCommandEvent &WXUNUSED(event))
{
    TogglePaneVisibility(wxT("Toolbar"));
}

void MainFrame::OnToggleLocations(wxCommandEvent &WXUNUSED(event))
{
    TogglePaneVisibility(wxT("LocationList"));
}

void MainFrame::OnToggleStatusbar(wxCommandEvent &WXUNUSED(event))
{
    wxStatusBar *statusBar = GetStatusBar();
    if (statusBar)
    {
        SetStatusBar(NULL);
        statusBar->Destroy();
    }
    else
        CreateMainStatusBar();
}

bool MainFrame::TryBefore(wxEvent &event)
{
    if (event.GetEventType() == wxEVT_MENU && wxWindow::GetCapture()) return true;
    return wxFrame::TryBefore(event);
}

void MainFrame::OnFindDialog(wxCommandEvent &WXUNUSED(event))
{
    wxString word;
    if (_locListBox->IsShownOnScreen() && _locListBox->HasFocus())
        word = _locListBox->GetStringSelection();
    else
        word = _controls->GetSelectedWord();
    if (!_findDlg)
    {
        _findDlg = new SearchDialog(this, _controls, wxRESIZE_BORDER);
        _findDlg->CenterOnParent();
        _controls->InitSearchData();
    }
    if (!word.IsEmpty())
        _findDlg->SetTextToSearch(word);

    if (_findDlg->IsShown())
        _findDlg->SetFocusOnTextToSearch();
    else
        _findDlg->Show();
}

void MainFrame::OnFindNext(wxCommandEvent &event)
{
    if (_findDlg && !_findDlg->GetTextToSearch().IsEmpty())
        _findDlg->FindNext(event.GetId() == ID_UTIL_FINDPREV);
    else
        OnFindDialog(event);
}

void MainFrame::OnCreateLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->AddLocation();
}

void MainFrame::OnDeleteLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteSelectedLocation();
}

void MainFrame::OnRenameLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->RenameSelectedLocation();
}

void MainFrame::OnClearLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->ClearSelectedLocation();
}

void MainFrame::OnCopyLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->CopySelectedLocToClipboard();
}

void MainFrame::OnPasteLocation(wxCommandEvent &event)
{
    switch (event.GetId())
    {
    case ID_LOC_REPLACE:
        _controls->PasteLocFromClipboard(PASTE_REPLACE);
        break;
    case ID_LOC_PASTE:
        _controls->PasteLocFromClipboard(PASTE_NEW_AUTO);
        break;
    case ID_LOC_PASTENEW:
        _controls->PasteLocFromClipboard(PASTE_NEW);
        break;
    }
}

void MainFrame::OnSortLocations(wxCommandEvent &event)
{
    _controls->SortLocations(event.GetId() == ID_LOC_SORTASC);
}

void MainFrame::OnCreateAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->AddActionOnSelectedLoc();
}

void MainFrame::OnDeleteAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteSelectedAction();
}

void MainFrame::OnDeleteAllActions(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteAllActions();
}

void MainFrame::OnRenameAction(wxCommandEvent &WXUNUSED(event))
{
    _controls->RenameSelectedAction();
}

void MainFrame::OnMoveActionUp(wxCommandEvent &WXUNUSED(event))
{
    _controls->MoveSelectedAction(-1);
}

void MainFrame::OnMoveActionDown(wxCommandEvent &WXUNUSED(event))
{
    _controls->MoveSelectedAction(1);
}

void MainFrame::OnUndoText(wxCommandEvent &WXUNUSED(event))
{
    _controls->UndoText();
}

void MainFrame::OnRedoText(wxCommandEvent &WXUNUSED(event))
{
    _controls->RedoText();
}

void MainFrame::OnCopyText(wxCommandEvent &WXUNUSED(event))
{
    _controls->CopySelectedTextToClipboard();
}

void MainFrame::OnCutText(wxCommandEvent &WXUNUSED(event))
{
    _controls->CutSelectedTextToClipboard();
}

void MainFrame::OnPasteText(wxCommandEvent &WXUNUSED(event))
{
    _controls->PasteTextFromClipboard();
}

void MainFrame::OnSelectAllText(wxCommandEvent &WXUNUSED(event))
{
    _controls->SelectAllText();
}

void MainFrame::OnDeleteText(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteSelectedText();
}

void MainFrame::OnChmHelp(wxCommandEvent &WXUNUSED(event))
{
    _controls->ShowHelp(wxEmptyString);
}

void MainFrame::OnSearchHelp(wxCommandEvent &WXUNUSED(event))
{
    _controls->ShowHelp(_controls->GetSelectedWord());
}

void MainFrame::OnCheckUpdates(wxCommandEvent &WXUNUSED(event))
{
    CheckLatestVersion(UPDATE_SHOW_ALL_RESULTS);
}

void MainFrame::CheckLatestVersion(int type)
{
    wxWebRequest verRequest = wxWebSession::GetDefault().CreateRequest(this, QGEN_LATESTVERAPI, type);

    verRequest.Start();
}

void MainFrame::OnMergeQuest(wxCommandEvent &WXUNUSED(event))
{
    wxFileDialog dialog(this,
        _("Merge game file"), wxEmptyString, wxEmptyString,
        _("QSP games (*.qsp;*.gam)|*.qsp;*.gam"), wxFD_OPEN);
    dialog.CenterOnParent();
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!_controls->JoinGame(dialog.GetPath()))
            _controls->ShowMessage(QGEN_MSG_CANTLOADGAME);
    }
}

void MainFrame::OnPlayQuest(wxCommandEvent &WXUNUSED(event))
{
    wxCommandEvent dummy;
    Settings *settings = _controls->GetSettings();
    if (!wxFile::Exists(settings->GetCurrentPlayerPath()))
    {
        wxFileDialog dialog(this,
            _("Select player file"), wxEmptyString, wxEmptyString,
            _("Executables (*.exe)|*.exe|All files (*.*)|*"), wxFD_OPEN);
        dialog.CenterOnParent();
        if (dialog.ShowModal() == wxID_CANCEL) return;
        settings->SetCurrentPlayerPath(dialog.GetPath());
    }
    OnSaveQuest(dummy);
    if (_controls->IsGameSaved())
        wxExecute(wxString::Format("\"%s\" \"%s\"", settings->GetCurrentPlayerPath(), _controls->GetGamePath()));
}

void MainFrame::OnExportTxtFile(wxCommandEvent &WXUNUSED(event))
{
    wxFileDialog dialog(this,
        _("Save text file"), wxEmptyString, wxT("game.txt"),
        _("Text files (*.txt)|*.txt"), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
    dialog.CenterOnParent();
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!_controls->ExportTxt(dialog.GetPath()))
            _controls->ShowMessage(QGEN_MSG_CANTSAVEGAME);
    }
}

void MainFrame::OnExportTxt2Gam(wxCommandEvent &WXUNUSED(event))
{
    wxFileDialog dialog(this,
        _("Save text file"), wxEmptyString, wxT("game.txt"),
        _("Text files (*.txt)|*.txt"), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
    dialog.CenterOnParent();
    if (dialog.ShowModal() == wxID_OK)
    {
        wxCommandEvent dummy;
        if (!SelectTxt2Gam()) return;
        OnSaveQuest(dummy);
        if (_controls->IsGameSaved())
        {
            if (!_controls->ExportTxt2Gam(dialog.GetPath()))
                _controls->ShowMessage(QGEN_MSG_CANTSAVEGAME);
        }
    }
}

void MainFrame::OnImportTxt2Gam(wxCommandEvent &WXUNUSED(event))
{
    if (!_controls->GetContainer()->IsEmpty())
    {
        wxMessageDialog dlgMsg(this,
            _("The new file will replace the current game file. Continue?"),
            _("Import text file"),
            wxYES_NO | wxCENTRE | wxICON_QUESTION);
        if (dlgMsg.ShowModal() == wxID_NO) return;
    }
    wxFileDialog dialog(this,
        _("Open text file"), wxEmptyString, wxEmptyString,
        _("Text files (*.txt)|*.txt"), wxFD_OPEN);
    dialog.CenterOnParent();
    if (dialog.ShowModal() == wxID_OK)
    {
        if (!SelectTxt2Gam()) return;
        wxString gamePath(_controls->GetGamePath());
        if (!_controls->HasGameFile())
        {
            wxFileDialog gameDialog(this,
                _("Save game file"), wxEmptyString, wxT("game.qsp"),
                _("QSP games (*.qsp)|*.qsp"), wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
            gameDialog.CenterOnParent();
            if (gameDialog.ShowModal() == wxID_CANCEL) return;
            gamePath = gameDialog.GetPath();
        }
        if (!_controls->ImportTxt2Gam(dialog.GetPath(), gamePath))
            _controls->ShowMessage(QGEN_MSG_CANTLOADGAME);
    }
}

void MainFrame::OnQuestInformation(wxCommandEvent &WXUNUSED(event))
{
    wxMessageDialog dialog(this, _controls->GetGameInfo(),
        _("Game statistics"), wxOK | wxCENTRE | wxICON_INFORMATION);
    dialog.ShowModal();
}

void MainFrame::OnOptionsDialog(wxCommandEvent &WXUNUSED(event))
{
    OptionsDialog dialog(this, _controls);
    dialog.CenterOnParent();
    dialog.ShowModal();
}

void MainFrame::OnUpdateMenuItems(wxMenuEvent &event)
{
    // wx doesn't do this itself when UBUNTU_MENUPROXY is set
    DoMenuUpdates(event.GetMenu());
}

void MainFrame::OnUpdateCommand(wxUpdateUIEvent &event)
{
    switch (event.GetId())
    {
    case ID_TOGGLE_TOOLBAR:
        event.Check(_manager.GetPane(wxT("Toolbar")).IsShown());
        break;
    case ID_TOGGLE_LISTBOX:
        event.Check(_manager.GetPane(wxT("LocationList")).IsShown());
        break;
    case ID_TOGGLE_STATUSBAR:
        event.Check(GetStatusBar() != NULL);
        break;
    default:
        event.Enable(_controls->IsCommandEnabled(event.GetId()));
        break;
    }
}

void MainFrame::OnTimerAutoSave(wxTimerEvent &WXUNUSED(event))
{
    AutoSave();
    _timerAutoSave.StartOnce();
}

void MainFrame::OnTimerUpdateInfo(wxTimerEvent &WXUNUSED(event))
{
    UpdateTitle();
    UpdateLocationsCount();
}

bool MainFrame::SelectTxt2Gam()
{
    Settings *settings = _controls->GetSettings();
    if (!wxFile::Exists(settings->GetCurrentTxt2GamPath()))
    {
        wxFileDialog dialog(this,
            _("Select converter file"), wxEmptyString, wxEmptyString,
            _("Executables (*.exe)|*.exe|All files (*.*)|*"), wxFD_OPEN);
        dialog.CenterOnParent();
        if (dialog.ShowModal() == wxID_CANCEL) return false;
        settings->SetCurrentTxt2GamPath(dialog.GetPath());
    }
    return true;
}

bool MainFrame::CloseCurrentGame()
{
    wxCommandEvent dummy;
    if (!_controls->IsGameSaved())
    {
        wxMessageDialog dlgMsg(this,
            _("Do you want to save the game file?"),
            _("File was changed"),
            wxYES_NO | wxCANCEL | wxCENTRE | wxICON_QUESTION);
        switch (dlgMsg.ShowModal())
        {
        case wxID_YES:
            OnSaveQuest(dummy);
            return _controls->IsGameSaved();
        case wxID_NO:
            return true;
        }
        return false;
    }
    return true;
}

void MainFrame::AutoSave()
{
    if (wxTheApp->IsScheduledForDestruction(this))
        return;

    if (!_controls->HasGameFile() || _controls->SaveGameWithCheck())
        _isAutoSaveFailed = false;
    else if (!_isAutoSaveFailed && !wxWindow::GetCapture())
    {
        _isAutoSaveFailed = true;
        _controls->ShowMessage(QGEN_MSG_CANTSAVEGAME);
    }
}

void MainFrame::OpenGame(const wxString &path)
{
    if (wxModalDialogHook::GetOpenCount() == 0 && CloseCurrentGame())
    {
        if (_controls->LoadGame(path))
            UpdateTitle();
        else
            _controls->ShowMessage(QGEN_MSG_CANTLOADGAME);
    }
}

void MainFrame::UpdateTitle()
{
    wxString title;
    if (_controls->IsGameSaved())
        title.Printf(wxT("%s - %s %s"), _controls->GetGamePath(), QGEN_TITLE, QGEN_VER);
    else
        title.Printf(wxT("* %s - %s %s"), _controls->GetGamePath(), QGEN_TITLE, QGEN_VER);
    SetTitle(title);
}

void MainFrame::UpdateLocationsCount()
{
    wxStatusBar *statusBar = GetStatusBar();
    if (statusBar)
    {
        wxString locsInfo;
        int locsCount = _controls->GetContainer()->GetLocationsCount();
        locsInfo.Printf(_("Locations: %i"), locsCount);
        statusBar->SetStatusText(locsInfo, STATUS_LOCSCOUNT);
    }
}

void MainFrame::OnTabMenu(wxCommandEvent &event)
{
    CloseTypePage type = CLOSE_ALL;
    switch (event.GetId())
    {
    case ID_TAB_CLOSEALL:
        type = CLOSE_ALL_NONFIXED;
        break;
    case ID_TAB_CLOSEEXCEPTSELECTED:
        type = CLOSE_ALL_NONFIXED_EXCEPT_SELECTED;
        break;
    case ID_TAB_CLOSESELECTED:
        type = CLOSE_SELECTED;
        break;
    }
    _locNotebook->ClosePages(type);
}

void MainFrame::OnFixPage(wxCommandEvent &WXUNUSED(event))
{
    int selPage = _locNotebook->GetSelection();
    if (selPage >= 0) _locNotebook->SwitchPageFixed(selPage);
}

void MainFrame::OnLocDescVisible(wxCommandEvent &WXUNUSED(event))
{
    _controls->SwitchLocDesc();
}

void MainFrame::OnLocActsVisible(wxCommandEvent &WXUNUSED(event))
{
    _controls->SwitchLocActs();
}

void MainFrame::OnExpandLocation(wxCommandEvent &WXUNUSED(event))
{
    _locListBox->ExpandCollapseItems(true);
}

void MainFrame::OnCollapseLocation(wxCommandEvent &WXUNUSED(event))
{
    _locListBox->ExpandCollapseItems(false);
}

void MainFrame::OnJumpLocation(wxCommandEvent &WXUNUSED(event))
{
    _controls->JumpToSelectedLoc();
}

void MainFrame::OnJumpLocationsList(wxCommandEvent &WXUNUSED(event))
{
    if (!_manager.GetPane(wxT("LocationList")).IsShown())
        TogglePaneVisibility(wxT("LocationList"));
    _locListBox->SetFocus();
    _locListBox->ScrollToSelection();
}

void MainFrame::OnKeyDown(wxKeyEvent &event)
{
    if (!_controls->ExecuteHotkey(event.GetKeyCode(), event.GetModifiers()))
        event.Skip();
}

void MainFrame::OnCreateFolder(wxCommandEvent &WXUNUSED(event))
{
    _controls->AddFolder();
}

void MainFrame::OnRenameFolder(wxCommandEvent &WXUNUSED(event))
{
    _controls->RenameSelectedFolder();
}

void MainFrame::OnDeleteFolder(wxCommandEvent &WXUNUSED(event))
{
    _controls->DeleteSelectedFolder();
}
