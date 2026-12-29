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
#include <wx/arrimpl.cpp>

WX_DEFINE_OBJARRAY(TextReplacementsArray);
WX_DEFINE_OBJARRAY(FieldReplacementsArray);

static const SearchPlace LocationFields[] = { SEARCH_LOCNAME, SEARCH_LOCDESC, SEARCH_LOCCODE };
static const SearchPlace ActionFields[] = { SEARCH_ACTNAME, SEARCH_PATHPICT, SEARCH_ACTCODE };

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
    _foundPos = 0;
    _forwardPos = 0;
    _foundString.Clear();
    _foundGroups.Clear();
    _fieldText.Clear();
    _foundAt = SEARCH_NONE;
    _foundAny = false;
    _cycleLocIndex = 0;
    _cycleFieldIndex = 0;
    _cycleRestLength = 0;
    _checkedLocsCount = 0;
    _isLastVisit = false;
    _isEnded = true;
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

int GameSearch::GetEndPos(const wxString &text)
{
    return text.length() + 1;
}

size_t GameSearch::GetNextPos(const wxString &text, size_t pos)
{
    if (pos + 1 < text.length() && Utils::IsHighSurrogate(text[pos]) && Utils::IsLowSurrogate(text[pos + 1]))
        return pos + 2;
    return pos + 1;
}

size_t GameSearch::GetPrevPos(const wxString &text, size_t pos)
{
    if (pos == 0)
        return 0;
    if (pos > 1 && Utils::IsHighSurrogate(text[pos - 2]) && Utils::IsLowSurrogate(text[pos - 1]))
        return pos - 2;
    return pos - 1;
}

int GameSearch::GetForwardPos(const wxString &text, const SearchResult &res)
{
    int endPos = res.Position + res.FoundString.length();
    if (res.FoundString.IsEmpty())
        return GetNextPos(text, endPos);
    return endPos;
}

int GameSearch::GetMovedPos(const wxString &oldText, const wxString &newText, int pos)
{
    int oldEnd = oldText.length(), newEnd = newText.length();
    while (oldEnd > 0 && newEnd > 0 && oldText[oldEnd - 1] == newText[newEnd - 1])
    {
        --oldEnd;
        --newEnd;
    }
    if (pos >= oldEnd)
        return pos + newEnd - oldEnd;
    return wxMin(pos, newEnd);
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

void GameSearch::StartCycle()
{
    _cycleLocIndex = _locIndex;
    _cycleFieldIndex = _fieldIndex;
    _cycleRestLength = (_isBackward ? GetEndPos(_fieldText) - _forwardPos : _foundPos);
    _checkedLocsCount = 0;
    _isLastVisit = false;
    _isEnded = false;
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
    _fieldText = GetFieldText();
    _foundPos = (_isBackward ? GetEndPos(_fieldText) : 0);
    _forwardPos = _foundPos;
}

void GameSearch::UpdatePositions()
{
    wxString text(GetFieldText());
    _foundPos = GetMovedPos(_fieldText, text, _foundPos);
    _forwardPos = GetMovedPos(_fieldText, text, _forwardPos);
    _fieldText = text;
}

bool GameSearch::EnterNextLocation()
{
    if (_isLastVisit)
    {
        _isEnded = true;
        return false;
    }
    size_t locsCount = _container->GetLocationsCount();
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
    ++_checkedLocsCount;
    _isLastVisit = (_locIndex == _cycleLocIndex);
    return true;
}

bool GameSearch::MoveToNextField()
{
    if (_isBackward)
    {
        if (_fieldIndex > 0 && (!_isLastVisit || _fieldIndex > _cycleFieldIndex))
        {
            EnterField(_fieldIndex - 1);
            return true;
        }
    }
    else
    {
        if (_fieldIndex + 1 < GetFieldsCount() && (!_isLastVisit || _fieldIndex < _cycleFieldIndex))
        {
            EnterField(_fieldIndex + 1);
            return true;
        }
    }
    return EnterNextLocation();
}

bool GameSearch::FindInField()
{
    SearchResult res(_isBackward ? FindLast(_fieldText, _foundPos) : FindFirst(_fieldText, _forwardPos));
    if (res.Position < 0)
        return false;
    int forwardPos = GetForwardPos(_fieldText, res);
    if (_isLastVisit && _fieldIndex == _cycleFieldIndex &&
        (_isBackward ? res.Position < GetEndPos(_fieldText) - _cycleRestLength : forwardPos > _cycleRestLength))
        return false;

    _foundAt = GetFieldPlace(_fieldIndex);
    _foundString = res.FoundString;
    _foundGroups = res.Groups;
    _foundAny = true;
    if (_foundAt == SEARCH_LOCNAME)
        SkipField();
    else
    {
        _foundPos = res.Position;
        _forwardPos = forwardPos;
    }
    return true;
}

bool GameSearch::IsWholeWord(const wxString &text, size_t start, size_t length)
{
    size_t end = start + length;
    return (start == 0 || QSP_STRCHR(QSP_DELIMS, text[start - 1])) &&
        (end >= text.length() || QSP_STRCHR(QSP_DELIMS, text[end]));
}

bool GameSearch::CompileRegExp(const wxString &expr, bool isCaseSensitive)
{
    int flags = (isCaseSensitive ? wxRE_DEFAULT : wxRE_DEFAULT | wxRE_ICASE);
    /* (*UCP) makes \w, \d, \s and \b follow Unicode */
    wxString firstExpr(wxT("(*UCP)") + expr);
    /* The regexp has to check the previous character, but it can't be in the match */
    wxString nextExpr(wxT("(*UCP)(?<=.)(?:") + expr + wxT(")"));
    if (!wxRegEx(firstExpr, flags).IsValid() || !wxRegEx(nextExpr, flags).IsValid())
        return false;
    _regExp.Compile(firstExpr, flags);
    _nextRegExp.Compile(nextExpr, flags);
    return true;
}

const wxRegEx &GameSearch::GetRegExp(size_t startInd) const
{
    return (startInd > 0 ? _nextRegExp : _regExp);
}

SearchResult GameSearch::MatchRegExp(const wxString &text, size_t startInd) const
{
    const wxRegEx &regExp = GetRegExp(startInd);
    size_t subStart, subLen, prevInd = GetPrevPos(text, startInd);
    wxString textToSearch(text.Mid(prevInd));
    SearchResult res;
    if (regExp.Matches(textToSearch) && regExp.GetMatch(&subStart, &subLen))
    {
        res.Position = prevInd + subStart;
        res.FoundString = textToSearch.Mid(subStart, subLen);
        size_t groupsCount = regExp.GetMatchCount();
        for (size_t i = 0; i < groupsCount; ++i)
            res.Groups.Add(regExp.GetMatch(textToSearch, i));
    }
    return res;
}

SearchResult GameSearch::FindFrom(const wxString &text, const wxString &source, size_t startInd) const
{
    if (_isRegExp)
    {
        while (startInd <= text.length())
        {
            SearchResult res(MatchRegExp(text, startInd));
            if (res.Position < 0 || !_isWholeString || IsWholeWord(text, res.Position, res.FoundString.length()))
                return res;

            startInd = GetNextPos(text, res.Position);
        }
    }
    else
    {
        size_t subLen = _searchString.length();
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
        if (res.Position < 0 || GetForwardPos(text, res) > beforePos)
            break;
        lastRes = res;
        startInd = GetForwardPos(text, res);
    }
    return lastRes;
}

wxString GameSearch::GetReplacement(const wxArrayString &groups, const wxString &replaceString) const
{
    if (!_isRegExp)
        return replaceString;

    wxString res;
    size_t pos = 0, length = replaceString.length();
    while (pos < length)
    {
        size_t numEnd = pos;
        if (replaceString[pos] == wxT('\\') && pos + 1 < length)
        {
            ++pos;
            numEnd = replaceString.find_first_not_of(wxT("0123456789"), pos);
            if (numEnd == wxString::npos) numEnd = length;
        }
        if (numEnd > pos)
        {
            unsigned long groupIndex;
            if (replaceString.Mid(pos, numEnd - pos).ToULong(&groupIndex) && groupIndex < groups.GetCount())
                res += groups[groupIndex];
            pos = numEnd;
        }
        else
        {
            res += replaceString[pos];
            ++pos;
        }
    }
    return res;
}

bool GameSearch::IsNewSearch(const wxString &str, bool toFindAgain) const
{
    return toFindAgain || str != _searchString || _isEnded;
}

SearchStatus GameSearch::Find(const wxString &str, bool toFindAgain, bool isCaseSensitive,
    bool isWholeString, bool isRegExp, bool isBackward, size_t startLocIndex)
{
    if (isRegExp)
    {
        if (!CompileRegExp(str, isCaseSensitive))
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
    if (_fieldIndex >= GetFieldsCount())
        _fieldIndex = 0;

    if (IsNewSearch(str, toFindAgain))
    {
        Init();
        _searchString = str;
        _isBackward = isBackward;
        _locIndex = startLocIndex;
        EnterField(isBackward ? GetFieldsCount() - 1 : 0);
        StartCycle();
    }
    else
    {
        UpdatePositions();
        SetDirection(isBackward);
    }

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
    if (_isEnded)
        return true;
    SetDirection(isBackward);
    _foundAt = SEARCH_NONE;
    _foundString.Clear();
    return EnterNextLocation();
}

void GameSearch::SkipField()
{
    _foundPos = 0;
    _forwardPos = GetEndPos(_fieldText);
}

void GameSearch::SelectField(size_t locIndex, size_t fieldIndex)
{
    _locIndex = locIndex;
    _fieldIndex = fieldIndex;
    _foundAt = GetFieldPlace(fieldIndex);
}

bool GameSearch::CheckFoundString(const wxString &str, bool isCaseSensitive, bool isWholeString, bool isRegExp)
{
    if (_foundAt == SEARCH_NONE || _foundAt == SEARCH_LOCNAME || str != _searchString)
        return false;
    if (isCaseSensitive == _isCaseSensitive && isWholeString == _isWholeString && isRegExp == _isRegExp && GetFieldText() == _fieldText)
        return true;

    if (_isBackward)
        _foundPos = _forwardPos;
    else
        _forwardPos = _foundPos;
    _foundAt = SEARCH_NONE;
    return false;
}

TextReplacement GameSearch::GetFoundReplacement(const wxString &replaceString) const
{
    return TextReplacement(_foundPos, _foundPos + _foundString.length(), GetReplacement(_foundGroups, replaceString));
}

FieldReplacement GameSearch::GetFieldReplacement(const wxString &replaceString) const
{
    wxString source(!_isRegExp && !_isCaseSensitive ? _fieldText.Upper() : _fieldText);
    size_t startInd = 0, length = _fieldText.length();
    FieldReplacement replacement;
    replacement.LocIndex = _locIndex;
    replacement.FieldIndex = _fieldIndex;
    while (startInd <= length)
    {
        SearchResult res(FindFrom(_fieldText, source, startInd));
        if (res.Position < 0)
            break;
        int endPos = res.Position + res.FoundString.length();
        replacement.Items.Add(TextReplacement(res.Position, endPos, GetReplacement(res.Groups, replaceString)));
        startInd = GetForwardPos(_fieldText, res);
    }
    return replacement;
}

wxString GameSearch::GetReplacedText(const TextReplacementsArray &replacements) const
{
    wxString text(GetFieldText()), res;
    size_t i, copiedInd = 0, count = replacements.GetCount();
    for (i = 0; i < count; ++i)
    {
        const TextReplacement &replacement = replacements[i];
        res.append(text, copiedInd, replacement.StartPos - copiedInd);
        res.append(replacement.Text);
        copiedInd = replacement.EndPos;
    }
    res.append(text, copiedInd, text.length() - copiedInd);
    return res;
}

void GameSearch::SetReplaced(size_t length)
{
    int lengthDiff = (int)length - (int)_foundString.length();
    if (_isLastVisit && _fieldIndex == _cycleFieldIndex)
        _cycleRestLength += lengthDiff;
    _forwardPos += lengthDiff;
    _fieldText = GetFieldText();
    _foundAt = SEARCH_NONE;
    _foundString.Clear();
}
