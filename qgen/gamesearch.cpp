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

#include "gamesearch.h"
#include "game.h"

static const SearchPlace LocationFields[] = { SEARCH_LOCNAME, SEARCH_LOCDESC, SEARCH_LOCCODE };
static const SearchPlace ActionFields[] = { SEARCH_ACTNAME, SEARCH_PATHPICT, SEARCH_ACTCODE };

static int GetEndPos(const wxString &text)
{
    return text.length() + 1;
}

static size_t GetNextPos(const wxString &text, size_t pos)
{
    if (pos + 1 < text.length() && Utils::IsHighSurrogate(text[pos]) && Utils::IsLowSurrogate(text[pos + 1]))
        return pos + 2;
    return pos + 1;
}

GameSearch::GameSearch(DataContainer *container)
{
    _container = container;
    _isCaseSensitive = false;
    _isWholeString = false;
    _isRegExp = false;
    Init();
}

void GameSearch::Init()
{
    _searchString.Clear();
    _isBackward = false;
    _locIndex = 0;
    _fieldIndex = 0;
    _foundPos = -1;
    _forwardPos = 0;
    _foundString.Clear();
    _foundAt = SEARCH_NONE;
    _locsChecked = 0;
    _foundAny = false;
    _cycleFieldIndex = 0;
    _cycleEndPos = -1;
}

SearchPlace GameSearch::GetFieldPlace(size_t fieldIndex)
{
    if (fieldIndex < WXSIZEOF(LocationFields))
        return LocationFields[fieldIndex];
    return ActionFields[(fieldIndex - WXSIZEOF(LocationFields)) % WXSIZEOF(ActionFields)];
}

size_t GameSearch::GetFieldActIndex(size_t fieldIndex)
{
    if (fieldIndex < WXSIZEOF(LocationFields))
        return 0;
    return (fieldIndex - WXSIZEOF(LocationFields)) / WXSIZEOF(ActionFields);
}

size_t GameSearch::GetFieldsCount() const
{
    return WXSIZEOF(LocationFields) + WXSIZEOF(ActionFields) * _container->GetActionsCount(_locIndex);
}

wxString GameSearch::GetFieldText() const
{
    size_t actIndex = GetFieldActIndex(_fieldIndex);
    switch (GetFieldPlace(_fieldIndex))
    {
    case SEARCH_LOCNAME:
        return _container->GetLocationName(_locIndex);
    case SEARCH_LOCDESC:
        return _container->GetLocationDesc(_locIndex);
    case SEARCH_LOCCODE:
        return _container->GetLocationCode(_locIndex);
    case SEARCH_ACTNAME:
        return _container->GetActionName(_locIndex, actIndex);
    case SEARCH_PATHPICT:
        return _container->GetActionPicturePath(_locIndex, actIndex);
    case SEARCH_ACTCODE:
        return _container->GetActionCode(_locIndex, actIndex);
    default:
        return wxEmptyString;
    }
}

bool GameSearch::IsLastVisit() const
{
    return (_locsChecked == _container->GetLocationsCount());
}

bool GameSearch::IsEnded() const
{
    return (_locsChecked > _container->GetLocationsCount());
}

void GameSearch::StartCycle()
{
    _locsChecked = 0;
    _cycleFieldIndex = _fieldIndex;
    _cycleEndPos = (_isBackward ? _forwardPos : _foundPos);
}

void GameSearch::SetDirection(bool isBackward)
{
    if (isBackward == _isBackward) return;
    _isBackward = isBackward;
    StartCycle();
}

void GameSearch::EnterField(size_t fieldIndex)
{
    _fieldIndex = fieldIndex;
    if (_isBackward)
    {
        _foundPos = GetEndPos(GetFieldText());
        _forwardPos = _foundPos;
    }
    else
    {
        _foundPos = -1;
        _forwardPos = 0;
    }
}

bool GameSearch::EnterNextLocation()
{
    size_t locsCount = _container->GetLocationsCount();
    if (++_locsChecked > locsCount)
        return false;
    if (_isBackward)
    {
        if (_locIndex == 0)
            _locIndex = locsCount;
        --_locIndex;
        EnterField(GetFieldsCount() - 1);
    }
    else
    {
        if (++_locIndex >= locsCount)
            _locIndex = 0;
        EnterField(0);
    }
    return true;
}

bool GameSearch::MoveToNextField()
{
    bool isLastVisit = IsLastVisit();
    if (_isBackward)
    {
        if (_fieldIndex > 0 && (!isLastVisit || _fieldIndex > _cycleFieldIndex))
        {
            EnterField(_fieldIndex - 1);
            return true;
        }
    }
    else
    {
        if (_fieldIndex + 1 < GetFieldsCount() && (!isLastVisit || _fieldIndex < _cycleFieldIndex))
        {
            EnterField(_fieldIndex + 1);
            return true;
        }
    }
    if (isLastVisit)
    {
        ++_locsChecked;
        return false;
    }
    return EnterNextLocation();
}

bool GameSearch::FindInField()
{
    if (_fieldIndex >= GetFieldsCount())
        return false;
    wxString text(GetFieldText());
    SearchResult res(_isBackward ? FindLast(text, _foundPos) : FindFirst(text, _forwardPos));
    if (res.Position < 0)
        return false;
    if (IsLastVisit() && _fieldIndex == _cycleFieldIndex &&
        (_isBackward ? res.Position < _cycleEndPos : res.Position >= _cycleEndPos))
        return false;

    _foundAt = GetFieldPlace(_fieldIndex);
    _foundString = res.FoundString;
    _foundAny = true;
    if (_foundAt == SEARCH_LOCNAME)
    {
        _foundPos = 0;
        _forwardPos = GetEndPos(text);
    }
    else
    {
        _foundPos = res.Position;
        _forwardPos = GetNextPos(text, res.Position);
    }
    return true;
}

bool GameSearch::IsWholeWord(const wxString &text, size_t start, size_t length) const
{
    size_t end = start + length;
    return (start == 0 || QSP_STRCHR(QSP_DELIMS, text[start - 1])) &&
        (end >= text.length() || QSP_STRCHR(QSP_DELIMS, text[end]));
}

SearchResult GameSearch::FindFrom(const wxString &text, const wxString &source, size_t startInd) const
{
    size_t subStart, subLen;
    if (_isRegExp)
    {
        wxString textToSearch(text.Mid(startInd));
        while (_regExp.Matches(textToSearch, startInd > 0 ? wxRE_NOTBOL : 0))
        {
            if (!_regExp.GetMatch(&subStart, &subLen))
                break;
            startInd += subStart;

            if (!_isWholeString || IsWholeWord(text, startInd, subLen))
                return SearchResult((int)startInd, textToSearch.Mid(subStart, subLen));

            startInd = GetNextPos(text, startInd);
            if (startInd > text.length())
                break;
            textToSearch = text.Mid(startInd);
        }
    }
    else
    {
        subLen = _searchString.length();
        while ((startInd = source.find(_textToFind, startInd)) != wxString::npos)
        {
            /* We search depending on casing setting, but the found text always matches the source */
            if (!_isWholeString || IsWholeWord(text, startInd, subLen))
                return SearchResult((int)startInd, text.Mid(startInd, subLen));

            startInd = GetNextPos(text, startInd);
        }
    }
    return SearchResult();
}

SearchResult GameSearch::FindFirst(const wxString &text, int fromPos) const
{
    if (fromPos > (int)text.length())
        return SearchResult();
    if (!_isRegExp && !_isCaseSensitive)
        return FindFrom(text, text.Upper(), fromPos);
    return FindFrom(text, text, fromPos);
}

SearchResult GameSearch::FindLast(const wxString &text, int beforePos) const
{
    wxString source(!_isRegExp && !_isCaseSensitive ? text.Upper() : text);
    size_t startInd = 0, length = text.length();
    SearchResult res, lastRes;
    while (startInd <= length)
    {
        res = FindFrom(text, source, startInd);
        if (res.Position < 0 || res.Position >= beforePos)
            break;
        lastRes = res;
        startInd = GetNextPos(text, res.Position);
    }
    return lastRes;
}

SearchStatus GameSearch::Find(const wxString &str, bool toFindAgain, bool isCaseSensitive,
    bool isWholeString, bool isRegExp, bool isBackward, size_t startLocIndex)
{
    if (isRegExp)
    {
        if (!_regExp.Compile(str, isCaseSensitive ? wxRE_DEFAULT : wxRE_DEFAULT | wxRE_ICASE))
            return SEARCH_BADREGEXP;
    }
    else
        _textToFind = (isCaseSensitive ? str : str.Upper());
    _isCaseSensitive = isCaseSensitive;
    _isWholeString = isWholeString;
    _isRegExp = isRegExp;

    size_t locsCount = _container->GetLocationsCount();
    if (_locIndex >= locsCount)
        _locIndex = 0;

    if (toFindAgain || str != _searchString || IsEnded())
    {
        Init();
        _searchString = str;
        _isBackward = isBackward;
        _locIndex = startLocIndex;
        EnterField(isBackward ? GetFieldsCount() - 1 : 0);
        StartCycle();
    }
    else
        SetDirection(isBackward);

    _foundAt = SEARCH_NONE;
    while (!FindInField())
    {
        if (!MoveToNextField())
            return SEARCH_ENDED;
    }
    return SEARCH_FOUND;
}

bool GameSearch::SkipLocation(bool isBackward)
{
    if (IsEnded())
        return false;
    SetDirection(isBackward);
    _foundAt = SEARCH_NONE;
    _foundString.Clear();
    return EnterNextLocation();
}

void GameSearch::SetReplaced(size_t length)
{
    if (_foundAt != SEARCH_LOCNAME)
    {
        if ((_locsChecked == 0 || IsLastVisit()) && _fieldIndex == _cycleFieldIndex && _foundPos < _cycleEndPos)
            _cycleEndPos += (int)length - (int)_foundString.length();
        _forwardPos = _foundPos + length;
        if (_foundString.IsEmpty())
            _forwardPos = GetNextPos(GetFieldText(), _forwardPos);
    }
    _foundAt = SEARCH_NONE;
    _foundString.Clear();
}
