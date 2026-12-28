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

#include "searchdialog.h"

IMPLEMENT_CLASS(SearchDialog, wxDialog)

BEGIN_EVENT_TABLE(SearchDialog, wxDialog)
    EVT_BUTTON(ID_FIND_NEXT, SearchDialog::OnFindNext)
    EVT_BUTTON(ID_FIND_ANEW, SearchDialog::OnFindAgain)
    EVT_BUTTON(ID_FIND_REPL, SearchDialog::OnFindRepl)
    EVT_BUTTON(ID_FIND_REPLALL, SearchDialog::OnFindReplAll)
    EVT_BUTTON(ID_FIND_SKIPLOC, SearchDialog::OnSkipLoc)
    EVT_TEXT(ID_TEXT_FIND, SearchDialog::OnUpdFindText)
END_EVENT_TABLE()

SearchDialog::SearchDialog(wxWindow *parent, IControls *controls, int style) :
    wxDialog(parent, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxDEFAULT_DIALOG_STYLE | style)
{
    _controls = controls;
    _parent = parent;
    wxCommandEvent dummy;
    Settings *settings = _controls->GetSettings();
    _searchDataStore = settings->GetSearchDataStore();

    wxSizer *leftSizer = new wxBoxSizer(wxVERTICAL);
    wxSizer *rightSizer = new wxBoxSizer(wxVERTICAL);
    wxSizer *topSizer = new wxBoxSizer(wxHORIZONTAL);

    _textFind = new wxComboBox(this, ID_TEXT_FIND, wxEmptyString, wxDefaultPosition,
                        wxDefaultSize, _searchDataStore->GetSearchStrings());
    _textRepl = new wxComboBox(this, ID_TEXT_REPL, wxEmptyString, wxDefaultPosition,
                        wxDefaultSize, _searchDataStore->GetReplaceStrings());
    if (_textFind->GetCount()) _textFind->Select(0);
    if (_textRepl->GetCount()) _textRepl->Select(0);
    _chkMatchCase = new wxCheckBox(this, wxID_ANY, wxEmptyString);
    _chkWholeWord = new wxCheckBox(this, wxID_ANY, wxEmptyString);
    _chkRegEx = new wxCheckBox(this, wxID_ANY, wxEmptyString);
    _chkBackward = new wxCheckBox(this, wxID_ANY, wxEmptyString);

    leftSizer->Add(_textFind, 1, wxDOWN|wxGROW, 2);
    leftSizer->Add(_textRepl, 1, wxUP|wxGROW, 2);
    leftSizer->Add(_chkMatchCase, 1, wxUP|wxGROW, 6);
    leftSizer->Add(_chkWholeWord, 1, wxUP|wxGROW, 6);
    leftSizer->Add(_chkRegEx, 1, wxUP|wxGROW, 6);
    leftSizer->Add(_chkBackward, 1, wxUP|wxGROW, 6);

    _btnSearchAgain = new wxButton(this, ID_FIND_ANEW, wxEmptyString);
    _btnNextSearch = new wxButton(this, ID_FIND_NEXT, wxEmptyString);
    _btnSkipLoc = new wxButton(this, ID_FIND_SKIPLOC, wxEmptyString);
    _btnReplace = new wxButton(this, ID_FIND_REPL, wxEmptyString);
    _btnReplaceAll = new wxButton(this, ID_FIND_REPLALL, wxEmptyString);
    _btnClose = new wxButton(this, wxID_CANCEL, wxEmptyString);

    rightSizer->Add(_btnNextSearch, 1, wxALL|wxGROW, 1);
    rightSizer->Add(_btnSearchAgain, 1, wxALL|wxGROW, 1);
    rightSizer->Add(_btnReplace, 1, wxALL|wxGROW, 1);
    rightSizer->Add(_btnReplaceAll, 1, wxALL|wxGROW, 1);
    rightSizer->Add(_btnSkipLoc, 1, wxALL|wxGROW, 1);
    rightSizer->AddSpacer(10);
    rightSizer->Add(_btnClose, 1, wxALL|wxGROW, 1);

    topSizer->Add(leftSizer, 1, wxALL, 2);
    topSizer->Add(rightSizer);

    SetSizer(topSizer);
    SetAutoLayout(true);

    OnSettingsUpdated();
    topSizer->SetSizeHints(this);

    int maxHeight = GetClientSize().GetHeight();
    SetMaxClientSize(wxSize(900, maxHeight));
    SetClientSize(350, maxHeight);

    OnUpdFindText(dummy);
    _btnNextSearch->SetDefault();
    settings->AddObserver(this);
}

SearchDialog::~SearchDialog()
{
    _controls->GetSettings()->RemoveObserver(this);
}

void SearchDialog::OnSettingsUpdated(bool isFromObservable)
{
    SetTitle(_("Find / Replace"));
    _chkMatchCase->SetLabel(_("Match case"));
    _chkWholeWord->SetLabel(_("Search only word"));
    _chkRegEx->SetLabel(_("Regular expression"));
    _chkBackward->SetLabel(_("Search backwards"));
    _btnSearchAgain->SetLabel(_("New search"));
    _btnNextSearch->SetLabel(_("Continue search"));
    _btnSkipLoc->SetLabel(_("Skip location"));
    _btnReplace->SetLabel(_("Replace"));
    _btnReplaceAll->SetLabel(_("Replace all"));
    _btnClose->SetLabel(_("Cancel"));
    GetSizer()->Layout();
}

void SearchDialog::OnFindNext(wxCommandEvent &WXUNUSED(event))
{
    if (!FindNext(_chkBackward->GetValue()))
        _textFind->SetFocus();
    _btnNextSearch->SetDefault();
}

void SearchDialog::OnFindAgain(wxCommandEvent &WXUNUSED(event))
{
    wxString searchString = _textFind->GetValue();
    AddSearchText(searchString);

    if (!_controls->SearchString(searchString, true,
        _chkMatchCase->GetValue(),
        _chkWholeWord->GetValue(),
        _chkRegEx->GetValue(),
        _chkBackward->GetValue()))
    {
        _textFind->SetFocus();
    }
    _btnNextSearch->SetDefault();
}

void SearchDialog::OnFindRepl(wxCommandEvent &WXUNUSED(event))
{
    wxString searchString = _textFind->GetValue();
    wxString replaceWithString = _textRepl->GetValue();
    AddSearchText(searchString);
    AddReplaceText(replaceWithString);

    if (_controls->ReplaceSearchString(searchString, replaceWithString,
        _chkMatchCase->GetValue(),
        _chkWholeWord->GetValue(),
        _chkRegEx->GetValue()))
    {
        if (!FindNext(_chkBackward->GetValue()))
            _textRepl->SetFocus();
    }
    else
        _textRepl->SetFocus();
    _btnNextSearch->SetDefault();
}

void SearchDialog::OnFindReplAll(wxCommandEvent &WXUNUSED(event))
{
    wxString searchString = _textFind->GetValue();
    wxString replaceWithString = _textRepl->GetValue();
    AddSearchText(searchString);
    AddReplaceText(replaceWithString);

    _controls->ReplaceAllSearchStrings(searchString, replaceWithString,
        _chkMatchCase->GetValue(),
        _chkWholeWord->GetValue(),
        _chkRegEx->GetValue(),
        _chkBackward->GetValue());
    _textRepl->SetFocus();
    _btnNextSearch->SetDefault();
}

void SearchDialog::OnUpdFindText(wxCommandEvent &WXUNUSED(event))
{
    bool hasSearchString = !_textFind->GetValue().IsEmpty();
    _btnNextSearch->Enable(hasSearchString);
    _btnSearchAgain->Enable(hasSearchString);
    _btnSkipLoc->Enable(hasSearchString);
    _btnReplace->Enable(hasSearchString);
    _btnReplaceAll->Enable(hasSearchString);
}

void SearchDialog::OnSkipLoc(wxCommandEvent &WXUNUSED(event))
{
    wxString searchString = _textFind->GetValue();
    AddSearchText(searchString);

    if (_controls->SearchNextLoc(_chkBackward->GetValue()))
    {
        if (!FindNext(_chkBackward->GetValue()))
            _textFind->SetFocus();
    }
    else
        _textFind->SetFocus();
    _btnNextSearch->SetDefault();
}

void SearchDialog::AddSearchText(const wxString &text)
{
    if (_searchDataStore->AddSearchString(text))
    {
        _textFind->Set(_searchDataStore->GetSearchStrings());
        _textFind->SetValue(text);
    }
}

void SearchDialog::AddReplaceText(const wxString &text)
{
    if (_searchDataStore->AddReplaceString(text))
    {
        _textRepl->Set(_searchDataStore->GetReplaceStrings());
        _textRepl->SetValue(text);
    }
}

bool SearchDialog::Show(bool show)
{
    if (wxDialog::Show(show))
    {
        if (show)
            _textFind->SetFocus();
        else
            _parent->SetFocus();
    }
    return true;
}

wxString SearchDialog::GetTextToSearch() const
{
    return _textFind->GetValue();
}

void SearchDialog::SetTextToSearch(const wxString &text)
{
    _textFind->SetValue(text);
}

void SearchDialog::SetFocusOnTextToSearch()
{
    _textFind->SetFocus();
}

bool SearchDialog::FindNext(bool isBackward)
{
    wxString searchString = _textFind->GetValue();
    AddSearchText(searchString);

    return _controls->SearchString(searchString, false,
        _chkMatchCase->GetValue(),
        _chkWholeWord->GetValue(),
        _chkRegEx->GetValue(),
        isBackward);
}
