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

#include "controls.h"

Controls::Controls()
{
    _mainFrame = NULL;
    _locListBox = NULL;
    _locNotebook = NULL;
    _locale = NULL;
    _execHotkeyEnters = 0;

    _settings = new Settings();
    _container = new DataContainer();
    _search = new GameSearch(_container);

#ifdef __WXMSW__
    _keysParser = new KeysParser(_settings->GetHotKeys());
#endif

    _keywordsStore = new KeywordsStore();

    InitData();
}

Controls::~Controls()
{
    delete _settings;
    delete _search;
    delete _container;

#ifdef __WXMSW__
    delete _keysParser;
#endif

    delete _keywordsStore;
    if (_locale) delete _locale;
}

int Controls::GetSelectedLocationIndex() const
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (page && !_locListBox->HasFocus()) return page->GetLocationIndex();

    wxString locName(_locListBox->GetStringSelection());
    if (!locName.IsEmpty()) return _container->FindLocationIndex(locName);
    return -1;
}

int Controls::AddLocationByName(const wxString &name)
{
    if (!CheckNameLength(name, QGEN_MAXLOCATIONNAMELEN, QGEN_MSG_TOOLONGLOCATIONNAME))
        return -1;
    ResetLocationsFilter();
    wxString locName(_locListBox->GetStringSelection());
    wxString folder(_locListBox->GetSelectedFolder());
    if (_container->AddLocation(name) >= 0)
    {
        _locListBox->InsertLocation(name, locName, folder);
        SyncWithLocationsList();
        if (_settings->GetOpenNewLoc()) ShowLocation(name);
        return _container->FindLocationIndex(name);
    }
    else
        ShowMessage(QGEN_MSG_EXISTS);
    return -1;
}

int Controls::AddLocation(const wxString &name)
{
    wxString locName(name);
    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter name for the new location:"),
            _("Add location"), locName);
        if (dlgEntry.ShowModal() == wxID_OK)
        {
            locName = dlgEntry.GetValue().Trim().Trim(false);
            int index = AddLocationByName(locName);
            if (index >= 0) return index;
        }
        else
            return -1;
    }
}

bool Controls::RenameSelectedLocation()
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) return false;

    wxString name(_container->GetLocationName(locIndex));
    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter new name of the location:"),
            _("Rename location"), name);
        if (dlgEntry.ShowModal() == wxID_OK)
        {
            name = dlgEntry.GetValue().Trim().Trim(false);
            if (RenameLocation(locIndex, name)) return true;
        }
        else
            return false;
    }
}

bool Controls::DeleteSelectedLocation()
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) return false;

    wxString locName(_container->GetLocationName(locIndex));
    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
        wxString::Format(_("Remove the location \"%s\"?"), locName),
        _("Remove location"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
    if (dlgMsg.ShowModal() == wxID_YES)
    {
        int pageIndex = _locNotebook->FindPageIndex(locName);
        if (pageIndex >= 0) _locNotebook->ClosePage(pageIndex);
        _locListBox->DeleteLocation(locName);
        _container->DeleteLocation(locIndex);
        UpdateOpenedLocationsIndexes();
        InitSearchData();
        return true;
    }
    return false;
}

bool Controls::AddActionOnSelectedLoc()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (!page) return false;

    wxString name;
    size_t locIndex = page->GetLocationIndex();
    if (_container->GetActionsCount(locIndex) >= QGEN_MAXACTIONS)
    {
        ShowMessage(QGEN_MSG_MAXACTIONSCOUNTREACHED);
        return false;
    }

    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter name for the new action:"),
            _("Add action"), name);

        if (dlgEntry.ShowModal() == wxID_OK)
        {
            name = dlgEntry.GetValue();
            if (CheckNameLength(name, QGEN_MAXACTIONNAMELEN, QGEN_MSG_TOOLONGACTIONNAME))
            {
                if (_container->AddAction(locIndex, name) >= 0)
                {
                    size_t actIndex = page->AddAction(name);
                    if (_settings->GetOpenNewAct())
                    {
                        page->SelectAction(actIndex);
                        page->SetFocusOnActionCode();
                    }
                    _locListBox->UpdateLocationActions(_container->GetLocationName(locIndex));
                    return true;
                }
                else
                    ShowMessage(QGEN_MSG_EXISTS);
            }
        }
        else
            return false;
    }
}

bool Controls::DeleteSelectedAction()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (!page) return false;

    size_t locIndex = page->GetLocationIndex();
    long actIndex = page->GetSelectedAction();
    if (actIndex < 0) return false;

    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
        wxString::Format(_("Remove the action \"%s\"?"), _container->GetActionName(locIndex, actIndex)),
        _("Remove action"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
    if (dlgMsg.ShowModal() == wxID_YES)
    {
        _container->DeleteAction(locIndex, actIndex);
        page->DeleteAction(actIndex);
        _locListBox->UpdateLocationActions(_container->GetLocationName(locIndex));
        InitSearchData();
        return true;
    }
    return false;
}

bool Controls::DeleteAllActions()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (!page) return false;

    size_t locIndex = page->GetLocationIndex();
    wxString locName(_container->GetLocationName(locIndex));

    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
        wxString::Format(_("Remove all actions at the location \"%s\"?"), locName),
        _("Remove all actions"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
    if (dlgMsg.ShowModal() == wxID_YES)
    {
        _container->DeleteAllActions(locIndex);
        page->DeleteAllActions();
        _locListBox->UpdateLocationActions(locName);
        InitSearchData();
        return true;
    }
    return false;
}

bool Controls::RenameSelectedAction()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (!page) return false;

    size_t locIndex = page->GetLocationIndex();
    long actIndex = page->GetSelectedAction();
    if (actIndex < 0) return false;

    wxString name(_container->GetActionName(locIndex, actIndex));
    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter new name of the action:"),
            _("Rename action"), name);
        if (dlgEntry.ShowModal() == wxID_OK)
        {
            name = dlgEntry.GetValue();
            if (RenameAction(locIndex, actIndex, name)) return true;
        }
        else
            return false;
    }
}

bool Controls::MoveSelectedAction(long offset)
{
    if (!CanMoveSelectedAction(offset)) return false;

    LocationPage *page = _locNotebook->GetSelectedPage();
    long actIndex = page->GetSelectedAction();
    MoveActionTo(page->GetLocationIndex(), actIndex, actIndex + offset);
    return true;
}

bool Controls::CheckNameLength(const wxString &name, size_t maxLength, long errorCode)
{
    if (name.IsEmpty())
    {
        ShowMessage(QGEN_MSG_EMPTYDATA);
        return false;
    }
    if (name.Len() > maxLength)
    {
        ShowMessage(errorCode);
        return false;
    }
    return true;
}

void Controls::ShowMessage(long errorNum)
{
    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(), GetMessageDesc(errorNum),
        _("Info"), wxOK|wxICON_INFORMATION|wxCENTRE);
    dlgMsg.ShowModal();
}

wxString Controls::GetMessageDesc(long errorNum)
{
    wxString str;
    switch (errorNum)
    {
        case QGEN_MSG_EXISTS: str = _("Such name already exists! Enter another name."); break;
        case QGEN_MSG_EXISTS_HKEY: str = _("This key combination is used already! Select another combination."); break;
        case QGEN_MSG_EXISTS_S_HKEY: str = _("This key combination is used already by the system! Select another combination."); break;
        case QGEN_MSG_EMPTYDATA: str = _("Empty values aren't allowed! Enter the value."); break;
        case QGEN_MSG_WRONGPASSWORD: str = _("Wrong password!"); break;
        case QGEN_MSG_CANTSAVEGAME: str = _("Can't save the game!"); break;
        case QGEN_MSG_CANTLOADGAME: str = _("Can't load the game!"); break;
        case QGEN_MSG_NOTFOUND: str = _("The specified text was not found"); break;
        case QGEN_MSG_SEARCHENDED: str = _("The specified text was not found anymore."); break;
        case QGEN_MSG_INVALIDREGEXP: str = _("Invalid regular expression!"); break;
        case QGEN_MSG_WRONGFORMAT: str = _("Incorrect data format!"); break;
        case QGEN_MSG_MAXACTIONSCOUNTREACHED: str = wxString::Format(_("Can't add more than %i actions."), QGEN_MAXACTIONS); break;
        case QGEN_MSG_TOOLONGLOCATIONNAME: str = wxString::Format(_("Location name can't contain more than %i characters!"), QGEN_MAXLOCATIONNAMELEN); break;
        case QGEN_MSG_TOOLONGACTIONNAME: str = wxString::Format(_("Action name can't contain more than %i characters!"), QGEN_MAXACTIONNAMELEN); break;
        case QGEN_MSG_TOOLONGFOLDERNAME: str = wxString::Format(_("Folder name can't contain more than %i characters!"), QGEN_MAXFOLDERNAMELEN); break;
        default: str = _("Unknown error!"); break;
    }
    return str;
}

LocationPage *Controls::ShowLocation(const wxString& locName)
{
    int pageIndex = _locNotebook->FindPageIndex(locName);
    if (pageIndex >= 0)
    {
        _locNotebook->SetSelection(pageIndex);
        return (LocationPage *)_locNotebook->GetPage(pageIndex);
    }
    LocationPage *page = _locNotebook->OpenLocationPage(locName, true);
    if (page && _settings->GetCollapseCode())
        page->ExpandCollapseAll(false);
    return page;
}

void Controls::SortLocations(bool isAscending)
{
    if (_container->GetLocationsCount() > 1)
    {
        ResetLocationsFilter();
        SyncWithLocationsList();
        int selFolder = GetSelectedFolderIndex();
        _container->SortLocsInFolder(selFolder, isAscending);
        UpdateOpenedLocationsIndexes();
        if (selFolder >= 0)
            _locListBox->UpdateFolderLocations(_container->GetFolderName(selFolder));
        else
            UpdateLocationsList();
        InitSearchData();
    }
}

bool Controls::IsSelectedLocationEmpty() const
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) return true;

    _locNotebook->SaveOpenPages();
    return _container->IsLocEmpty(locIndex);
}

wxString Controls::GetClipboardText()
{
    wxTextDataObject data;
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        if (wxTheClipboard->IsSupported(wxDF_TEXT))
            wxTheClipboard->GetData(data);
        wxTheClipboard->Close();
    }
    return data.GetText();
}

bool Controls::IsClipboardEmpty()
{
    return !IsCorrectDataFormat(GetClipboardText());
}

bool Controls::IsCorrectDataFormat(const wxString &str)
{
    int actsCount;
    wxArrayString lineArray = wxStringTokenize(str, wxT("\n"), wxTOKEN_RET_EMPTY_ALL);
    size_t count = lineArray.GetCount();

    if (count < 6) return false;
    if (!lineArray[0].IsSameAs(QSP_GAMEID)) return false;
    wxString actsCountString = DecodeString(lineArray[5]);
    if (!actsCountString.ToInt(&actsCount)) return false;
    if (actsCount < 0 || actsCount > QGEN_MAXACTIONS) return false;
    if (count < 6 + actsCount * 3) return false;
    return true;
}

wxString Controls::GetBufferedLocName(const wxString &buffer)
{
    if (!IsCorrectDataFormat(buffer))
    {
        ShowMessage(QGEN_MSG_WRONGFORMAT);
        return wxEmptyString;
    }
    wxStringTokenizer lines(buffer, wxT("\n"), wxTOKEN_RET_EMPTY_ALL);

    // skip game id
    lines.GetNextToken();
    // skip app name
    lines.GetNextToken();
    // get location name
    return lines.GetNextToken();
}

wxString Controls::SerializeLocData(size_t locIndex)
{
    size_t i, actsCount;
    wxString data;

    data << QSP_GAMEID << wxT('\n');
    data << wxString::Format(wxT("%s %s"), QGEN_APPNAME, QGEN_VER) << wxT('\n');
    data << _container->GetLocationName(locIndex) << wxT('\n');
    data << EncodeString(_container->GetLocationDesc(locIndex)) << wxT('\n');
    data << EncodeString(_container->GetLocationCode(locIndex)) << wxT('\n');
    actsCount = _container->GetActionsCount(locIndex);
    data << EncodeString(wxString::Format(wxT("%ld"), actsCount)) << wxT('\n');
    for (i = 0; i < actsCount; ++i)
    {
        data << EncodeString(_container->GetActionPicturePath(locIndex, i)) << wxT('\n');
        data << EncodeString(_container->GetActionName(locIndex, i)) << wxT('\n');
        data << EncodeString(_container->GetActionCode(locIndex, i)) << wxT('\n');
    }
    return data;
}

bool Controls::DeserializeLocData(size_t locIndex, const wxString &buffer)
{
    wxString str;
    wxString actImage;
    int i, actsCount, actIndex;
    if (!IsCorrectDataFormat(buffer))
    {
        ShowMessage(QGEN_MSG_WRONGFORMAT);
        return false;
    }
    _container->ClearLocation(locIndex);

    wxStringTokenizer lines(buffer, wxT("\n"), wxTOKEN_RET_EMPTY_ALL);

    // skip game id
    lines.GetNextToken();
    // skip app name
    lines.GetNextToken();
    // skip location name
    lines.GetNextToken();

    // get location desc
    str = DecodeString(lines.GetNextToken());
    _container->SetLocationDesc(locIndex, str);

    // get location code
    str = DecodeString(lines.GetNextToken());
    _container->SetLocationCode(locIndex, str);

    // get actions count
    str = DecodeString(lines.GetNextToken());
    str.ToInt(&actsCount);

    for (i = 0; i < actsCount; ++i)
    {
        // get action image
        actImage = DecodeString(lines.GetNextToken());

        // get action name
        str = DecodeString(lines.GetNextToken());
        actIndex = _container->AddAction(locIndex, str);

        // get action code
        str = DecodeString(lines.GetNextToken());
        if (actIndex >= 0)
        {
            _container->SetActionPicturePath(locIndex, actIndex, actImage);
            _container->SetActionCode(locIndex, actIndex, str);
        }
    }
    return true;
}

void Controls::CopySelectedLocToClipboard()
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) return;
    _locNotebook->SaveOpenPages();
    if (_container->IsLocEmpty(locIndex)) return;

    wxString buffer = SerializeLocData(locIndex);
    if (!wxTheClipboard->IsOpened() && wxTheClipboard->Open())
    {
        wxTheClipboard->SetData(new wxTextDataObject(buffer));
        wxTheClipboard->Close();
    }
}

void Controls::PasteLocFromClipboard(PasteType type)
{
    wxString sourceLocName, locName;
    wxString buffer(GetClipboardText());
    int locIndex = -1;

    if (!IsCorrectDataFormat(buffer)) return;

    switch (type)
    {
    case PASTE_REPLACE:
        locIndex = GetSelectedLocationIndex();
        if (locIndex >= 0)
        {
            locName = _container->GetLocationName(locIndex);
            _locNotebook->SaveOpenPages();
            if (!_container->IsLocEmpty(locIndex))
            {
                wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
                    wxString::Format(_("Replace the location \"%s\"?"), locName),
                    _("Replace location"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
                if (dlgMsg.ShowModal() == wxID_YES)
                    InitSearchData();
                else
                    locIndex = -1;
            }
        }
        break;
    case PASTE_NEW:
        locIndex = AddLocation();
        if (locIndex >= 0) locName = _container->GetLocationName(locIndex);
        break;
    case PASTE_NEW_AUTO:
        sourceLocName = GetBufferedLocName(buffer);
        if (!sourceLocName.IsEmpty())
        {
            unsigned long ind = 1;
            locName = sourceLocName;
            while (_container->FindLocationIndex(locName) >= 0)
            {
                locName = wxString::Format(wxT("%s%ld"), sourceLocName, ind);
                ++ind;
            }
            locIndex = AddLocationByName(locName);
        }
        break;
    }
    if (locIndex >= 0 && DeserializeLocData(locIndex, buffer))
    {
        _locListBox->UpdateLocationActions(locName);
        LocationPage *page = _locNotebook->GetPageByLocName(locName);
        if (page)
        {
            page->LoadPage();
            if (_settings->GetCollapseCode())
                page->ExpandCollapseAll(false);
        }
    }
}

wxString Controls::EncodeString(const wxString &str)
{
    wxString result;
    wxChar ch;
    for (size_t i = 0; i < str.Length(); i++)
    {
        ch = str[i];
        if (ch == QSP_CODREMOV)
            ch = -QSP_CODREMOV;
        else
            ch -= QSP_CODREMOV;
        result.Append(ch);
    }
    return result;
}

wxString Controls::DecodeString(const wxString &str)
{
    wxString result;
    wxChar ch;
    for (size_t i = 0; i < str.Length(); i++)
    {
        ch = str[i];
        if (ch == (wxChar)-QSP_CODREMOV)
            ch = QSP_CODREMOV;
        else
            ch += QSP_CODREMOV;
        result.Append(ch);
    }
    return result;
}

void Controls::ClearSelectedLocation()
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) return;
    _locNotebook->SaveOpenPages();
    if (_container->IsLocEmpty(locIndex)) return;

    wxString locName(_container->GetLocationName(locIndex));
    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
        wxString::Format(_("Clear the location \"%s\"?"), locName),
        _("Clear location"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
    if (dlgMsg.ShowModal() == wxID_YES)
    {
        _container->ClearLocation(locIndex);
        LocationPage *page = _locNotebook->GetPageByLocName(locName);
        if (page) page->Clear();
        _locListBox->UpdateLocationActions(locName);
        InitSearchData();
    }
}

wxTextEntryBase *Controls::GetCurrentTextBox(const wxWindow *parent)
{
    wxWindow *win = wxWindow::FindFocus();
    if (parent->IsDescendant(win))
        return dynamic_cast<wxTextEntryBase *>(win);
    return NULL;
}

bool Controls::CanUndoText() const
{
    wxTextEntryBase *txt = GetCurrentTextBox(_locNotebook);
    if (txt) return txt->CanUndo();
    return false;
}

bool Controls::CanRedoText() const
{
    wxTextEntryBase *txt = GetCurrentTextBox(_locNotebook);
    if (txt) return txt->CanRedo();
    return false;
}

bool Controls::CanCopyText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) return txt->CanCopy();
    return false;
}

bool Controls::CanPasteText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) return txt->CanPaste();
    return false;
}

bool Controls::CanSelectText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) return !txt->IsEmpty();
    return false;
}

void Controls::UndoText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_locNotebook);
    if (txt) txt->Undo();
}

void Controls::RedoText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_locNotebook);
    if (txt) txt->Redo();
}

void Controls::CopySelectedTextToClipboard()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) txt->Copy();
}

void Controls::PasteTextFromClipboard()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) txt->Paste();
}

void Controls::CutSelectedTextToClipboard()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) txt->Cut();
}

void Controls::DeleteSelectedText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt)
    {
        SyntaxTextBox *syntaxBox = dynamic_cast<SyntaxTextBox *>(txt);
        if (syntaxBox)
            syntaxBox->RemoveSelection();
        else
            txt->RemoveSelection();
    }
}

void Controls::SelectAllText()
{
    wxTextEntryBase *txt = GetCurrentTextBox(_mainFrame);
    if (txt) txt->SelectAll();
}

wxString Controls::SelectPicturePath()
{
    wxFileDialog fileDlg(GetCurrentTopLevelWindow(), _("Select image file"),
        wxEmptyString, wxEmptyString, _("Images (*.png;*.jpg;*.bmp;*.gif)|*.png;*.jpg;*.bmp;*.gif|All files (*.*)|*"), wxFD_OPEN);
    fileDlg.CentreOnParent();
    if (fileDlg.ShowModal() == wxID_OK)
    {
        wxFileName path(fileDlg.GetPath());
        path.MakeRelativeTo(wxFileName(_currentGamePath).GetPath());
        return path.GetFullPath();
    }
    return wxEmptyString;
}

bool Controls::SaveGameWithCheck()
{
    if (!_hasGameFile) return false;
    if (IsGameSaved()) return true;
    return SaveGame(_currentGamePath, _currentGamePass);
}

void Controls::SyncWithLocationsList()
{
    if (_locListBox->IsNeedForUpdate() && _locListBox->UpdateDataContainer())
    {
        UpdateOpenedLocationsIndexes();
        InitSearchData();
    }
}

bool Controls::ReplaceGameFile(const wxString &tempFile, const wxString &filename)
{
    if (wxFileExists(filename) || wxFile().Create(filename))
    {
        wxFileName(tempFile).CopyAttributesFrom(filename);
        return wxRenameFile(tempFile, filename, true);
    }
    return false;
}

bool Controls::SaveGame(const wxString &filename, const wxString &password)
{
    SyncWithLocationsList();
    _locNotebook->SaveOpenPages();

    // We save game to a temporary file & replace the target file if everything goes well
    wxString tempFile(wxFileName::CreateTempFileName(filename));

    bool wasSaved = false;
    char *buf;
    long fileSize = qspSaveQuest(password, this, &buf);
    if (fileSize > 0)
    {
        wxFile file;
        if (file.Open(tempFile, wxFile::write))
            wasSaved = (file.Write(buf, fileSize) == fileSize);
        free(buf);
    }
    if (wasSaved)
    {
        if (ReplaceGameFile(tempFile, filename))
        {
            wxFileName configFile(filename);
            configFile.SetExt("qproj");
            SaveConfigFile(_container, configFile.GetFullPath());
            _container->Save();
            _hasGameFile = true;
            _currentGamePath = filename;
            _currentGamePass = password;
            return true;
        }
    }
    wxRemoveFile(tempFile);
    return false;
}

bool Controls::LoadGame(const wxString &filename)
{
    ResetLocationsFilter();
    _locNotebook->ClosePages(CLOSE_ALL);

    bool wasOpened = false;
    char *buf = qspReadQuest(filename);
    if (buf)
    {
        if (qspOpenQuest(buf, GetCurrentTopLevelWindow(), this, _currentGamePass, false))
        {
            wxFileName configFile(filename);
            configFile.SetExt("qproj");
            OpenConfigFile(_container, configFile.GetFullPath());
            InitSearchData();
            _currentGamePath = filename;
            _locListBox->Clear();
            UpdateLocationsList();
            _container->Save();
            _hasGameFile = true;
            wasOpened = true;
        }
        free(buf);
    }
    return wasOpened;
}

bool Controls::JoinGame(const wxString &filename)
{
    SyncWithLocationsList();
    _locNotebook->ClosePages(CLOSE_ALL);

    bool wasOpened = false;
    char *buf = qspReadQuest(filename);
    if (buf)
    {
        wxString dummy;
        if (qspOpenQuest(buf, GetCurrentTopLevelWindow(), this, dummy, true))
        {
            InitSearchData();
            UpdateLocationsList();
            wasOpened = true;
        }
        free(buf);
    }
    return wasOpened;
}

void Controls::UpdateLocationsList()
{
    UpdateLocationsList(_locListBox->GetFilter());
}

void Controls::UpdateLocationsList(const wxString &filter)
{
    wxString locName(_locListBox->GetStringSelection());
    wxString folderName(_locListBox->GetSelectedFolder());
    _locListBox->Freeze();
    _locListBox->UpdateLocations(filter);
    ShowOpenedLocationsIcons();
    _locListBox->Thaw();
    if (!locName.IsEmpty())
        _locListBox->SelectLocation(locName);
    else if (!folderName.IsEmpty())
        _locListBox->SelectFolder(folderName);
}

void Controls::SetLocationsFilter(const wxString &filter)
{
    if (filter == _locListBox->GetFilter()) return;
    SyncWithLocationsList();
    UpdateLocationsList(filter);
}

void Controls::ApplyLocationsFilter()
{
    _mainFrame->GetLocFilter()->ApplyFilter();
}

void Controls::ResetLocationsFilter()
{
    _mainFrame->GetLocFilter()->Reset();
}

bool Controls::IsActionsOnSelectedLocEmpty() const
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    return (!page || page->IsActionsEmpty());
}

bool Controls::CanMoveSelectedAction(long offset) const
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (!page) return false;

    long actIndex = page->GetSelectedAction();
    if (actIndex < 0) return false;

    long moveTo = actIndex + offset;
    return moveTo >= 0 && moveTo < (long)_container->GetActionsCount(page->GetLocationIndex());
}

bool Controls::IsAllLocsClosed() const
{
    return (_locNotebook->GetPageCount() == 0);
}

bool Controls::SearchNextLoc(bool isBackward)
{
    _locNotebook->SaveOpenPages();
    if (_search->SkipLocation(isBackward))
        return true;
    ShowMessage(_search->HasFoundAny() ? QGEN_MSG_SEARCHENDED : QGEN_MSG_NOTFOUND);
    return false;
}

void Controls::JumpToSelectedLoc()
{
    wxString word = GetSelectedWord();
    if (!word.IsEmpty())
    {
        int locIndex = _container->FindLocationIndex(word);
        if (locIndex >= 0)
            ShowLocation(_container->GetLocationName(locIndex));
        else
            AddLocation(word);
    }
}

wxString Controls::GetSelectedWord() const
{
    wxTextEntryBase *txt = GetCurrentTextBox(_locNotebook);
    if (txt)
    {
        wxString selStr = txt->GetStringSelection();
        if (!selStr.IsEmpty())
            return selStr;

        wxString text = txt->GetValue();
        if (!text.IsEmpty())
            return Utils::GetWordFromPos(text, txt->GetInsertionPoint());
    }
    return wxEmptyString;
}

SearchStatus Controls::FindSearchString(const wxString &str, bool toFindAgain, bool isCaseSensitive, bool isWholeString, bool isRegExp, bool isBackward)
{
    SyncWithLocationsList();
    _locNotebook->SaveOpenPages();

    int locIndex = -1;
    if (_search->IsNewSearch(str, toFindAgain))
        locIndex = GetSelectedLocationIndex();
    if (locIndex < 0) locIndex = 0;

    return _search->Find(str, toFindAgain, isCaseSensitive, isWholeString, isRegExp, isBackward, locIndex);
}

void Controls::ShowSearchStatus(SearchStatus status)
{
    switch (status)
    {
    case SEARCH_ENDED:
        ShowMessage(_search->HasFoundAny() ? QGEN_MSG_SEARCHENDED : QGEN_MSG_NOTFOUND);
        break;
    case SEARCH_BADREGEXP:
        ShowMessage(QGEN_MSG_INVALIDREGEXP);
        break;
    default:
        break;
    }
}

bool Controls::SearchString(const wxString &str, bool toFindAgain, bool isCaseSensitive, bool isWholeString, bool isRegExp, bool isBackward)
{
    if (!_container->GetLocationsCount()) return false;

    SearchStatus status = FindSearchString(str, toFindAgain, isCaseSensitive, isWholeString, isRegExp, isBackward);
    if (status == SEARCH_FOUND)
    {
        ShowFoundString();
        return true;
    }
    ShowSearchStatus(status);
    return false;
}

void Controls::ShowFoundString()
{
    wxString locName(_container->GetLocationName(_search->GetLocIndex()));
    size_t actIndex = _search->GetActIndex();
    long startPos = _search->GetFoundPos();
    long endPos = startPos + _search->GetFoundString().length();
    bool isListed = _locListBox->SelectLocation(locName);
    LocationPage *page = ShowLocation(locName);
    if (page) page->DeselectText();
    switch (_search->GetFoundAt())
    {
    case SEARCH_LOCNAME:
        if (isListed) _locListBox->SetFocus();
        break;
    case SEARCH_LOCDESC:
        if (page) page->SelectLocDescString(startPos, endPos);
        break;
    case SEARCH_LOCCODE:
        if (page) page->SelectLocCodeString(startPos, endPos);
        break;
    case SEARCH_ACTNAME:
        if (page) page->SelectAction(actIndex);
        break;
    case SEARCH_PATHPICT:
        if (page)
        {
            page->SelectAction(actIndex);
            page->SelectPicturePathString(startPos, endPos);
        }
        break;
    case SEARCH_ACTCODE:
        if (page)
        {
            page->SelectAction(actIndex);
            page->SelectActionCodeString(startPos, endPos);
        }
        break;
    default:
        break;
    }
}

bool Controls::ReplaceFieldStrings(const TextReplacementsArray &replacements)
{
    size_t locIndex = _search->GetLocIndex();
    size_t actIndex = _search->GetActIndex();
    LocationPage *page = _locNotebook->GetPageByLocName(_container->GetLocationName(locIndex));
    bool isActionShown = page && page->GetSelectedAction() == (long)actIndex;
    wxString text(_search->GetReplacedText(replacements));

    switch (_search->GetFoundAt())
    {
    case SEARCH_LOCDESC:
        _container->SetLocationDesc(locIndex, text);
        if (page) page->ReplaceLocDescStrings(replacements);
        break;
    case SEARCH_LOCCODE:
        _container->SetLocationCode(locIndex, text);
        if (page) page->ReplaceLocCodeStrings(replacements);
        break;
    case SEARCH_ACTNAME:
        return RenameAction(locIndex, actIndex, text);
    case SEARCH_PATHPICT:
        _container->SetActionPicturePath(locIndex, actIndex, text);
        if (isActionShown) page->ReplacePicturePathStrings(replacements);
        break;
    case SEARCH_ACTCODE:
        _container->SetActionCode(locIndex, actIndex, text);
        if (isActionShown) page->ReplaceActionCodeStrings(replacements);
        break;
    default:
        break;
    }
    return true;
}

bool Controls::ReplaceSearchString(const wxString &str, const wxString &replaceString, bool isCaseSensitive, bool isWholeString, bool isRegExp)
{
    _locNotebook->SaveOpenPages();
    if (!_search->CheckFoundString(str, isCaseSensitive, isWholeString, isRegExp))
        return true;

    TextReplacementsArray replacements;
    replacements.Add(_search->GetFoundReplacement(replaceString));
    if (!ReplaceFieldStrings(replacements))
        return false;
    _search->SetReplaced(replacements[0].Text.length());
    return true;
}

void Controls::ReplaceAllSearchStrings(const wxString &str, const wxString &replaceString, bool isCaseSensitive, bool isWholeString, bool isRegExp, bool isBackward)
{
    size_t locsCount = _container->GetLocationsCount();
    if (!locsCount) return;

    FieldReplacementsArray replacements;
    wxProgressDialog *dlgProgress = NULL;
    wxStopWatch stopWatch;
    long nextUpdate = QGEN_PROGRESSDELAY;
    bool isCancelled = false;
    SearchStatus status = FindSearchString(str, true, isCaseSensitive, isWholeString, isRegExp, isBackward);
    while (status == SEARCH_FOUND)
    {
        replacements.Add(_search->GetFieldReplacement(replaceString));
        if (stopWatch.Time() >= nextUpdate)
        {
            if (!dlgProgress)
            {
                dlgProgress = new wxProgressDialog(_("Replace all"), _("Replacing text..."), locsCount,
                    GetCurrentTopLevelWindow(), wxPD_APP_MODAL|wxPD_CAN_ABORT|wxPD_AUTO_HIDE);
            }
            if (!dlgProgress->Update(_search->GetCheckedLocsCount()))
            {
                isCancelled = true;
                break;
            }
            nextUpdate = stopWatch.Time() + QGEN_PROGRESSINTERVAL;
        }
        _search->SkipField();
        status = FindSearchString(str, false, isCaseSensitive, isWholeString, isRegExp, isBackward);
    }
    delete dlgProgress;

    if (!isCancelled)
    {
        size_t i, count = replacements.GetCount();
        for (i = 0; i < count; ++i)
        {
            const FieldReplacement &replacement = replacements[i];
            _search->SelectField(replacement.LocIndex, replacement.FieldIndex);
            if (!ReplaceFieldStrings(replacement.Items))
                ShowFoundString();
        }
        ShowSearchStatus(status);
    }
    InitSearchData();
}

void Controls::InitSearchData()
{
    _search->Init();
}

void Controls::InitData()
{
    _currentGamePath = Utils::GetDocumentPath(wxEmptyString, wxT("NoName.qsp"));
    _currentGamePass = QGEN_PASSWD;
    InitSearchData();
    _hasGameFile = false;
}

void Controls::NewGame()
{
    ResetLocationsFilter();
    _locNotebook->ClosePages(CLOSE_ALL);
    _locListBox->Clear();
    _container->Clear();
    InitData();
    wxString locName = _settings->GetFirstLocName().Trim(true).Trim(false);
    if (_settings->GetCreateFirstLoc() && !locName.IsEmpty())
    {
        _container->AddLocation(locName);
        _locListBox->InsertLocation(locName, wxEmptyString, wxEmptyString);
    }
    _container->Save();
}

bool Controls::IsGameSaved()
{
    // We have to call SyncWithLocationsList because some locations could be moved in the locs list
    SyncWithLocationsList();
    _locNotebook->SaveOpenPages();
    return _container->IsSaved();
}

void Controls::UpdateOpenedLocationsIndexes()
{
    LocationPage *page;
    size_t count = _locNotebook->GetPageCount();
    for (size_t index = 0; index < count; ++index)
    {
        page = (LocationPage *)_locNotebook->GetPage(index);
        page->SetLocationIndex(_container->FindLocationIndex(_locNotebook->GetPageText(index)));
    }
}

void Controls::UpdateLocationIcon(size_t locIndex, bool isOpened)
{
    _locListBox->SetLocStatus(_container->GetLocationName(locIndex), isOpened);
}

void Controls::ShowOpenedLocationsIcons()
{
    size_t index, count = _locNotebook->GetPageCount();
    for (index = 0; index < count; ++index)
        _locListBox->SetLocStatus(_locNotebook->GetPageText(index), true);
}

bool Controls::IsCommandEnabled(int id)
{
    switch (id)
    {
    case ID_GAME_SAVE:
    case ID_GAME_SAVEAS:
    case ID_GAME_PLAY:
    case ID_GAME_EXPORTTXT:
    case ID_GAME_EXPORTTXT2GAM:
    case ID_LOC_EXPAND:
    case ID_LOC_COLLAPSE:
        return !_container->IsEmpty();
    case ID_LOC_DEL:
    case ID_LOC_RENAME:
        return GetSelectedLocationIndex() >= 0;
    case ID_FOLDER_DEL:
    case ID_FOLDER_RENAME:
        return GetSelectedFolderIndex() >= 0;
    case ID_ACTION_DEL:
    case ID_ACTION_DELALL:
    case ID_ACTION_REN:
        return !IsActionsOnSelectedLocEmpty();
    case ID_LOC_CLEAR:
    case ID_LOC_COPY:
        return !IsSelectedLocationEmpty();
    case ID_LOC_REPLACE:
        return GetSelectedLocationIndex() >= 0 && !IsClipboardEmpty();
    case ID_LOC_PASTE:
    case ID_LOC_PASTENEW:
        return !IsClipboardEmpty();
    case ID_LOC_SORTASC:
    case ID_LOC_SORTDESC:
        return _container->GetLocationsCount() > 1;
    case ID_LOC_JUMPLOC:
        return GetCurrentTextBox(_locNotebook) != NULL;
    case ID_ACTION_MOVEUP:
        return CanMoveSelectedAction(-1);
    case ID_ACTION_MOVEDOWN:
        return CanMoveSelectedAction(1);
    case ID_TEXT_UNDO:
        return CanUndoText();
    case ID_TEXT_REDO:
        return CanRedoText();
    case ID_TEXT_PASTE:
        return CanPasteText();
    case ID_TEXT_SELALL:
        return CanSelectText();
    case ID_TEXT_COPY:
    case ID_TEXT_CUT:
    case ID_TEXT_DEL:
        return CanCopyText();
    case ID_ACTION_ADD:
    case ID_TAB_CLOSEALL:
    case ID_TAB_CLOSEEXCEPTSELECTED:
    case ID_TAB_CLOSESELECTED:
    case ID_TAB_FIX:
    case ID_LOC_DESCVISIBLE:
    case ID_LOC_ACTVISIBLE:
        return !IsAllLocsClosed();
    default:
        return true;
    }
}

bool Controls::RenameFolder(size_t folderIndex, const wxString &name)
{
    wxString oldName(_container->GetFolderName(folderIndex));
    if (name == oldName) return true;
    if (!CheckNameLength(name, QGEN_MAXFOLDERNAMELEN, QGEN_MSG_TOOLONGFOLDERNAME))
        return false;
    if (_container->RenameFolder(folderIndex, name))
    {
        _locListBox->SetFolderName(oldName, name);
        return true;
    }
    else
        ShowMessage( QGEN_MSG_EXISTS );
    return false;
}

bool Controls::RenameLocation(size_t locIndex, const wxString &name)
{
    wxString oldName(_container->GetLocationName(locIndex));
    if (name == oldName) return true;
    if (!CheckNameLength(name, QGEN_MAXLOCATIONNAMELEN, QGEN_MSG_TOOLONGLOCATIONNAME))
        return false;
    if (_container->RenameLocation(locIndex, name))
    {
        _locListBox->SetLocName(oldName, name);
        int pageIndex = _locNotebook->FindPageIndex(oldName);
        if (pageIndex >= 0) _locNotebook->SetPageText(pageIndex, name);
        return true;
    }
    else
        ShowMessage( QGEN_MSG_EXISTS );
    return false;
}

bool Controls::RenameAction(size_t locIndex, size_t actIndex, const wxString &name)
{
    if (name == _container->GetActionName(locIndex, actIndex))
        return true;
    if (!CheckNameLength(name, QGEN_MAXACTIONNAMELEN, QGEN_MSG_TOOLONGACTIONNAME))
        return false;
    if (_container->RenameAction(locIndex, actIndex, name))
    {
        LocationPage *page = _locNotebook->GetPageByLocName(_container->GetLocationName(locIndex));
        if (page) page->RenameAction(actIndex, name);
        _locListBox->UpdateLocationActions(_container->GetLocationName(locIndex));
        return true;
    }
    else
        ShowMessage( QGEN_MSG_EXISTS );
    return false;
}

void Controls::MoveActionTo(size_t locIndex, size_t actIndex, size_t moveTo)
{
    _locNotebook->SaveOpenPages();
    _container->MoveActionTo(locIndex, actIndex, moveTo);
    wxString locName(_container->GetLocationName(locIndex));
    LocationPage *page = _locNotebook->GetPageByLocName(locName);
    if (page) page->MoveActionTo(actIndex, moveTo);
    _locListBox->UpdateLocationActions(locName);
    InitSearchData();
}

wxString Controls::GetGameInfo() const
{
    int totalLocsCount,
        totalEmptyDesc = 0,
        totalEmptyCode = 0,
        totalEmptyActsCode = 0,
        totalLocsSize = 0,
        totalActs = 0,
        maxLocSize = 0,
        avgLocSize = 0;
    float avgActionsPerLoc = 0.0f;
    wxString maxLocName;

    totalLocsCount = _container->GetLocationsCount();
    if (totalLocsCount > 0)
    {
        for (int i = 0; i < totalLocsCount; ++i)
        {
            int locSize = 0;
            wxString locName = _container->GetLocationName(i);
            locSize = locName.Length();
            wxString locDesc = _container->GetLocationDesc(i);
            locSize += locDesc.Length();
            if (locDesc.Trim(true).Trim(false).IsEmpty())
                ++totalEmptyDesc;
            wxString locCode = _container->GetLocationCode(i);
            locSize += locCode.Length();
            if (locCode.Trim(true).Trim(false).IsEmpty())
                ++totalEmptyCode;
            int actsCount = _container->GetActionsCount(i);
            if (actsCount)
            {
                totalActs += actsCount;
                for (int j = 0; j < actsCount; ++j)
                {
                    wxString actName = _container->GetActionName(i, j);
                    locSize += actName.Length();
                    locSize += _container->GetActionPicturePath(i, j).Length();
                    wxString actCode = _container->GetActionCode(i, j);
                    locSize += actCode.Length();
                    if (actCode.Trim(true).Trim(false).IsEmpty())
                        ++totalEmptyActsCode;
                }
            }
            if (locSize > maxLocSize)
            {
                maxLocSize = locSize;
                maxLocName = locName;
            }
            totalLocsSize += locSize;
        }
        avgActionsPerLoc = (float)((double)totalActs / totalLocsCount);
        avgLocSize = (int)((double)totalLocsSize / totalLocsCount + 0.5);
    }
    wxString message = wxString::Format(_("This game contains %i location(s)\n"), totalLocsCount);
    message += wxString::Format(_("Locations without base description: %i\n"), totalEmptyDesc);
    message += wxString::Format(_("Locations without \"on visit\" code: %i\n"), totalEmptyCode);
    message += wxString::Format(_("Average number of actions per location: %.2f\n"), avgActionsPerLoc);
    message += wxString::Format(_("Actions without code: %i\n"), totalEmptyActsCode);
    if (totalLocsCount > 0)
        message += wxString::Format(_("Largest location \"%s\": %i characters\n"), maxLocName, maxLocSize);
    else
        message += wxString::Format(_("Max location size: %i characters\n"), maxLocSize);
    message += wxString::Format(_("Average location size: %i characters\n"), avgLocSize);
    message += wxString::Format(_("Total game size: %i characters"), totalLocsSize);
    return message;
}

bool Controls::ExportTxt(const wxString &filename)
{
    SyncWithLocationsList();
    _locNotebook->SaveOpenPages();

    bool wasSaved = false;
    char *buf;
    long fileSize = qspExportTxt(this, &buf);
    if (fileSize > 0)
    {
        wxFile file;
        if (file.Open(filename, wxFile::write))
        {
            file.Write(QGEN_BOM, sizeof(QGEN_BOM) - 1);
            wasSaved = (file.Write(buf, fileSize) == fileSize);
        }
        free(buf);
    }
    return wasSaved;
}

bool Controls::ExportTxt2Gam(const wxString &filename)
{
    if (!IsGameSaved()) return false;
    return qspExportTxt2Gam(filename, this);
}

bool Controls::ImportTxt2Gam(const wxString &filename, const wxString &gamePath)
{
    // We import text to a temporary file & replace the game file if everything goes well
    wxString password(_currentGamePass);
    wxString tempFile(wxFileName::CreateTempFileName(gamePath));

    if (qspImportTxt2Gam(filename, tempFile, this) && ReplaceGameFile(tempFile, gamePath))
        return LoadGame(gamePath) && SaveGame(gamePath, password);
    wxRemoveFile(tempFile);
    return false;
}

void Controls::SwitchLocDesc()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (page) page->LocDescVisible(!page->IsDescShown());
}

void Controls::SwitchLocActs()
{
    LocationPage *page = _locNotebook->GetSelectedPage();
    if (page) page->LocActsVisible(!page->IsActsShown());
}

bool Controls::ExecuteHotkey(int keyCode, int modifiers)
{
    bool res = false;
#ifdef __WXMSW__
    ++_execHotkeyEnters;
    res = _keysParser->ExecuteHotkeyAction(keyCode, modifiers);
    --_execHotkeyEnters;
#endif
    return res;
}

void Controls::SetStatusText(const wxString &text)
{
    wxStatusBar *statusBar = _mainFrame->GetStatusBar();
    if (statusBar) statusBar->SetStatusText(text, STATUS_HINT);
}

void Controls::SelectLocation(size_t locIndex)
{
    wxString locName(_container->GetLocationName(locIndex));
    if (_locListBox->GetStringSelection() != locName)
        _locListBox->SelectLocation(locName);
}

bool Controls::AddFolder()
{
    wxString name;
    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter name for the new folder:"),
            _("Add folder"), name);
        if (dlgEntry.ShowModal() == wxID_OK)
        {
            name = dlgEntry.GetValue().Trim().Trim(false);
            if (CheckNameLength(name, QGEN_MAXFOLDERNAMELEN, QGEN_MSG_TOOLONGFOLDERNAME))
            {
                ResetLocationsFilter();
                if (_container->AddFolder(name) >= 0)
                {
                    _locListBox->AddFolder(name);
                    break;
                }
                else
                    ShowMessage(QGEN_MSG_EXISTS);
            }
        }
        else
            return false;
    }
    return true;
}

bool Controls::DeleteSelectedFolder()
{
    int folder = GetSelectedFolderIndex();
    if (folder < 0) return false;

    wxString folderName(_container->GetFolderName(folder));
    wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
        wxString::Format(_("Remove the \"%s\" folder?"), folderName),
        _("Remove folder"), wxYES_NO|wxCENTRE|wxICON_QUESTION);
    if (dlgMsg.ShowModal() == wxID_YES)
    {
        SyncWithLocationsList();
        _container->DeleteFolder(_container->FindFolderIndex(folderName));
        UpdateLocationsList();
        return true;
    }
    return false;
}

bool Controls::RenameSelectedFolder()
{
    int folder = GetSelectedFolderIndex();
    if (folder < 0) return false;

    wxString name(_container->GetFolderName(folder));
    while (true)
    {
        wxTextEntryDialog dlgEntry(GetCurrentTopLevelWindow(),
            _("Enter new name of the folder:"),
            _("Rename folder"), name);
        if (dlgEntry.ShowModal() == wxID_OK)
        {
            name = dlgEntry.GetValue().Trim().Trim(false);
            if (RenameFolder(folder, name)) break;
        }
        else
            return false;
    }
    return true;
}

int Controls::GetSelectedFolderIndex() const
{
    int locIndex = GetSelectedLocationIndex();
    if (locIndex >= 0)
        return _container->GetLocFolder(locIndex);
    else
        return _container->FindFolderIndex(_locListBox->GetSelectedFolder());
}

bool Controls::SearchHelpFile()
{
    if (!wxFile::Exists(_settings->GetCurrentHelpPath()))
    {
        wxFileDialog dialog(GetCurrentTopLevelWindow(),
            _("Select help file"), wxEmptyString, wxEmptyString,
            _("Help file (*.chm)|*.chm|All files (*.*)|*"), wxFD_OPEN);
        dialog.CenterOnParent();
        if (dialog.ShowModal() == wxID_CANCEL) return false;
        _settings->SetCurrentHelpPath(dialog.GetPath());
    }
    return true;
}

void Controls::ShowHelp(const wxString &keyword)
{
    if (!SearchHelpFile()) return;
#ifdef __WXMSW__
    DesktopWindow desktop;
    wxCHMHelpController chmHelp(&desktop);
    chmHelp.LoadFile(_settings->GetCurrentHelpPath());
    if (keyword.IsEmpty())
        chmHelp.DisplayContents();
    else
        chmHelp.KeywordSearch(keyword);
#else
    wxUnusedVar(keyword);
    wxLaunchDefaultApplication(_settings->GetCurrentHelpPath());
#endif
}

wxWindow *Controls::GetCurrentTopLevelWindow()
{
    return wxGetTopLevelParent(wxGetActiveWindow());
}

void Controls::UpdateLocale(int lang)
{
    if (_locale) delete _locale;
    _locale = new wxLocale;
    _locale->Init(lang);
    _container->UpdateUpperNames();

    wxString langCode(_locale->GetCanonicalName().BeforeFirst(wxT('_')));

    // Load general UI translations
    _locale->AddCatalogLookupPathPrefix(Utils::GetResourcePath(QGEN_TRANSLATIONS));

    wxString specificLangFile;
    specificLangFile.Printf(QGEN_LOCALEFILE, langCode.wx_str());
    if (!_locale->AddCatalog(QGEN_DEFLOCALEFILE))
        _locale->AddCatalog(specificLangFile);

    // Load keywords
    wxString specificKeywordsFile;
    specificKeywordsFile.Printf(QGEN_KEYWORDSFILE, langCode.wx_str());
    if (!_keywordsStore->Load(Utils::GetResourcePath(wxEmptyString, QGEN_DEFKEYWORDSFILE)))
    {
        if (!_keywordsStore->Load(Utils::GetResourcePath(QGEN_TRANSLATIONS, specificKeywordsFile)))
            _keywordsStore->Load(Utils::GetResourcePath(QGEN_TRANSLATIONS, QGEN_DEFKEYWORDSFILE));
    }
}

void Controls::ProcessVersionResult(const wxString &versionInfo, int type)
{
    bool isSuccess = false;

    if (!versionInfo.IsEmpty())
    {
        wxRegEx versionRegEx("\"name\"\\s*:\\s*\"((?:[^\"\\\\]|\\\\.)*)\"");
        if (versionRegEx.Matches(versionInfo))
        {
            isSuccess = true;
            wxString latestVersion = versionRegEx.GetMatch(versionInfo, 1);
            if (latestVersion > QGEN_VER)
            {
                wxString releaseNotes;
                wxRegEx releaseNotesRegEx("\"body\"\\s*:\\s*\"((?:[^\"\\\\]|\\\\.)*)\"");
                if (releaseNotesRegEx.Matches(versionInfo))
                {
                    releaseNotes = releaseNotesRegEx.GetMatch(versionInfo, 1);
                    releaseNotes.Replace("\\r\\n", "\n");
                    releaseNotes.Replace("\\n", "\n");
                }
                wxString releaseUrl(QGEN_LATESTVERPAGE);
                wxRegEx releaseUrlRegEx("\"html_url\"\\s*:\\s*\"((?:[^\"\\\\]|\\\\.)*)\"");
                if (releaseUrlRegEx.Matches(versionInfo))
                    releaseUrl = releaseUrlRegEx.GetMatch(versionInfo, 1);

                UpdateAppDialog dialog(GetCurrentTopLevelWindow(), _("Update available"),
                    latestVersion, releaseNotes, releaseUrl);
                dialog.CenterOnParent();
                if (dialog.ShowModal() == wxID_OK)
                    wxLaunchDefaultBrowser(releaseUrl);
            }
            else if (type == UPDATE_SHOW_ALL_RESULTS)
            {
                wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
                    _("Your app is already up to date."),
                    _("Info"), wxOK | wxCENTRE | wxICON_INFORMATION);
                dlgMsg.ShowModal();
            }
        }
    }

    if (!isSuccess && type == UPDATE_SHOW_ALL_RESULTS)
    {
        wxMessageDialog dlgMsg(GetCurrentTopLevelWindow(),
            _("Can't check the latest version!"),
            _("Error"), wxOK | wxCENTRE | wxICON_ERROR);
        dlgMsg.ShowModal();
    }
}
