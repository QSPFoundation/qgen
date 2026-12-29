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

#ifndef _QGEN_CONTROLS_H_
    #define _QGEN_CONTROLS_H_

    #include <wx/wx.h>
    #include <wx/clipbrd.h>
    #include <wx/filename.h>
    #include <wx/progdlg.h>
    #include <wx/regex.h>
    #include <wx/stopwatch.h>
    #include <wx/tokenzr.h>
    #include "mainframe.h"
    #include "datacontainer.h"
    #include "locationslistbox.h"
    #include "locationsnotebook.h"
    #include "datacontainer.h"
    #include "icontrols.h"
    #include "mergedialog.h"
    #include "game.h"
    #ifdef __WXMSW__
        #include <wx/help.h>
        #include "keysparser.h"
        #include "desktopwindow.h"
    #endif
    #include "utils.h"
    #include "gamesearch.h"

    #define QGEN_PROGRESSDELAY 1000
    #define QGEN_PROGRESSINTERVAL 100

    class Controls : public IControls
    {
    private:
        MainFrame * _mainFrame;
        LocationsListBox * _locListBox;
        LocationsNotebook * _locNotebook;
        DataContainer * _container;
        Settings * _settings;

        #ifdef __WXMSW__
            KeysParser * _keysParser;
        #endif

        KeywordsStore * _keywordsStore;
        GameSearch * _search;
        wxString _currentGamePath;
        wxString _currentGamePass;
        bool _hasGameFile;
        long _execHotkeyEnters;
        wxLocale * _locale;

        SearchStatus FindSearchString(const wxString &str, bool toFindAgain,
            bool isCaseSensitive, bool isWholeString, bool isRegExp, bool isBackward);
        void ShowSearchStatus(SearchStatus status);
        void ShowFoundString();
        bool ReplaceFieldStrings(const TextReplacementsArray &replacements);
        void UpdateLocationsList(const wxString &filter);
        bool CheckNameLength(const wxString &name, size_t maxLength, long errorCode);
        bool SearchHelpFile();
        static wxWindow *GetCurrentTopLevelWindow();
        static bool ReplaceGameFile(const wxString &tempFile, const wxString &filename);

        void InitData();
        int GetSelectedLocationIndex() const;
        int GetSelectedFolderIndex() const;
        int AddLocationByName(const wxString &name);
        void ResetLocationsFilter();
        void UpdateOpenedLocationsIndexes();
        static wxString GetMessageDesc(long errorNum);
        wxString GetBufferedLocName(const wxString &buffer);
        static wxString EncodeString(const wxString &str);
        static wxString DecodeString(const wxString &str);
        bool IsSelectedLocationEmpty() const;
        bool IsAllLocsClosed() const;
        bool IsActionsOnSelectedLocEmpty() const;
        bool CanMoveSelectedAction(long offset) const;
        bool IsClipboardEmpty();
        static bool IsCorrectDataFormat(const wxString &str);
        static wxTextEntryBase *GetCurrentTextBox(const wxWindow *parent);
        bool CanUndoText() const;
        bool CanRedoText() const;
        bool CanCopyText();
        bool CanPasteText();
        bool CanSelectText();
        wxString SerializeLocData(size_t locIndex);
        bool DeserializeLocData(size_t locIndex, const wxString &buffer);
        static wxString GetClipboardText();

    public:
        Controls();
        ~Controls();

        Settings *GetSettings() const { return _settings; }
        DataContainer *GetContainer() const { return _container; }
        KeywordsStore *GetKeywordsStore() const { return _keywordsStore; }

        void SetMainFrame(MainFrame *mainFrame) { _mainFrame = mainFrame; }
        void SetLocListBox(LocationsListBox *locListBox) { _locListBox = locListBox; }
        void SetNotebook(LocationsNotebook *locNotebook) { _locNotebook = locNotebook; }

        wxString GetGamePath() const { return _currentGamePath; }
        wxString GetGamePass() const { return _currentGamePass; }

        void SelectLocation(size_t locIndex);
        bool RenameFolder(size_t folderIndex, const wxString &name);
        bool RenameLocation(size_t locIndex, const wxString &name);
        bool RenameAction(size_t locIndex, size_t actIndex, const wxString &name);
        int AddLocation(const wxString &name = wxEmptyString);

        bool DeleteSelectedLocation();
        bool RenameSelectedLocation();
        void SortLocations(bool isAscending);
        void ClearSelectedLocation();
        void UpdateLocationsList();
        void SetLocationsFilter(const wxString &filter);
        void ApplyLocationsFilter();
        void UpdateLocationIcon(size_t locIndex, bool isOpened);
        bool IsCommandEnabled(int id);
        void ShowOpenedLocationsIcons();
        void SyncWithLocationsList();

        bool AddActionOnSelectedLoc();
        bool DeleteSelectedAction();
        bool RenameSelectedAction();
        bool MoveSelectedAction(long offset);
        bool DeleteAllActions();

        void ShowMessage(long errorNum);

        void CopySelectedLocToClipboard();
        void PasteLocFromClipboard(PasteType type);

        bool IsGameSaved();
        bool IsInHotkeyExecution() const { return _execHotkeyEnters != 0; }

        void UndoText();
        void RedoText();
        void CopySelectedTextToClipboard();
        void CutSelectedTextToClipboard();
        void PasteTextFromClipboard();
        void DeleteSelectedText();
        void SelectAllText();

        wxString SelectPicturePath();

        bool SaveGameWithCheck();
        bool SaveGame(const wxString &path, const wxString &password);
        bool LoadGame(const wxString &filename);
        void NewGame();
        bool JoinGame(const wxString &filename);
        bool ExportTxt(const wxString &filename);
        bool ExportTxt2Gam(const wxString &filename);
        bool ImportTxt2Gam(const wxString &filename, const wxString &gamePath);

        wxString GetSelectedWord() const;
        void JumpToSelectedLoc();
        bool SearchString(const wxString &str, bool toFindAgain,
            bool isCaseSensitive = false, bool isWholeString = false, bool isRegExp = false,
            bool isBackward = false);
        bool ReplaceSearchString(const wxString &str, const wxString &replaceString,
            bool isCaseSensitive = false, bool isWholeString = false, bool isRegExp = false);
        void ReplaceAllSearchStrings(const wxString &str, const wxString &replaceString,
            bool isCaseSensitive, bool isWholeString, bool isRegExp, bool isBackward);
        bool SearchNextLoc(bool isBackward);
        void InitSearchData();
        wxString GetGameInfo() const;

        void SwitchLocDesc();
        void SwitchLocActs();

        LocationPage *ShowLocation(const wxString& locName);
        void MoveActionTo(size_t locIndex, size_t actIndex, size_t moveTo);

        bool HasGameFile() const { return _hasGameFile; }
        bool ExecuteHotkey(int keyCode, int modifiers);
        void SetStatusText(const wxString &text);

        bool AddFolder();
        bool DeleteSelectedFolder();
        bool RenameSelectedFolder();

        void ShowHelp(const wxString &keyword);
        void UpdateLocale(int lang);

        void ProcessVersionResult(const wxString &versionInfo, int type);
    };

#endif
