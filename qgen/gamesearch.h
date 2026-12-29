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

#ifndef _QGEN_GAME_SEARCH_H_
    #define _QGEN_GAME_SEARCH_H_

    #include <wx/wx.h>
    #include <wx/regex.h>
    #include "icontrols.h"

    enum SearchStatus
    {
        SEARCH_FOUND,
        SEARCH_ENDED,
        SEARCH_BADREGEXP
    };

    struct SearchResult
    {
        int Position;
        wxString FoundString;
        wxArrayString Groups;

        SearchResult()
        {
            Position = -1;
        }

        SearchResult(int position, const wxString &foundString)
        {
            Position = position;
            FoundString = foundString;
        }
    };

    struct FieldReplacement
    {
        size_t LocIndex;
        size_t FieldIndex;
        TextReplacementsArray Items;
    };

    WX_DECLARE_OBJARRAY(FieldReplacement, FieldReplacementsArray);

    class GameSearch
    {
    private:
        DataContainer * _container;
        wxString _searchString;
        bool _isCaseSensitive;
        bool _isWholeString;
        bool _isRegExp;
        wxRegEx _regExp;
        wxRegEx _nextRegExp;
        wxString _textToFind;
        bool _isBackward;
        size_t _locIndex;
        size_t _fieldIndex;
        int _foundPos; // position of the found text
        int _forwardPos;
        wxString _foundString;
        wxArrayString _foundGroups;
        wxString _fieldText;
        SearchPlace _foundAt;
        bool _foundAny; // true if we found anything during the search session
        size_t _cycleLocIndex;
        size_t _cycleFieldIndex;
        int _cycleRestLength;
        size_t _checkedLocsCount;
        bool _isLastVisit;
        bool _isEnded;

        static SearchPlace GetFieldPlace(size_t fieldIndex);
        static size_t GetFieldActIndex(size_t fieldIndex);
        static int GetEndPos(const wxString &text);
        static size_t GetNextPos(const wxString &text, size_t pos);
        static size_t GetPrevPos(const wxString &text, size_t pos);
        static int GetForwardPos(const wxString &text, const SearchResult &res);
        static int GetMovedPos(const wxString &oldText, const wxString &newText, int pos);
        static bool IsWholeWord(const wxString &text, size_t start, size_t length);
        size_t GetFieldsCount() const;
        wxString GetFieldText() const;
        void StartCycle();
        void SetDirection(bool isBackward);
        void EnterField(size_t fieldIndex);
        void UpdatePositions();
        bool EnterNextLocation();
        bool MoveToNextField();
        bool FindInField();
        bool CompileRegExp(const wxString &expr, bool isCaseSensitive);
        const wxRegEx &GetRegExp(size_t startInd) const;
        SearchResult MatchRegExp(const wxString &text, size_t startInd) const;
        SearchResult FindFrom(const wxString &text, const wxString &source, size_t startInd) const;
        SearchResult FindFirst(const wxString &text, int fromPos) const;
        SearchResult FindLast(const wxString &text, int beforePos) const;
        wxString GetReplacement(const wxArrayString &groups, const wxString &replaceString) const;
    public:
        GameSearch(DataContainer *container);

        void Init();
        bool IsNewSearch(const wxString &str, bool toFindAgain) const;
        SearchStatus Find(const wxString &str, bool toFindAgain, bool isCaseSensitive,
            bool isWholeString, bool isRegExp, bool isBackward, size_t startLocIndex);
        bool SkipLocation(bool isBackward);
        void SkipField();
        void SelectField(size_t locIndex, size_t fieldIndex);
        bool CheckFoundString(const wxString &str, bool isCaseSensitive, bool isWholeString, bool isRegExp);
        TextReplacement GetFoundReplacement(const wxString &replaceString) const;
        FieldReplacement GetFieldReplacement(const wxString &replaceString) const;
        wxString GetReplacedText(const TextReplacementsArray &replacements) const;
        void SetReplaced(size_t length);

        SearchPlace GetFoundAt() const { return _foundAt; }
        size_t GetCheckedLocsCount() const { return _checkedLocsCount; }
        size_t GetLocIndex() const { return _locIndex; }
        size_t GetActIndex() const { return GetFieldActIndex(_fieldIndex); }
        int GetFoundPos() const { return _foundPos; }
        const wxString &GetFoundString() const { return _foundString; }
        bool HasFoundAny() const { return _foundAny; }
    };

#endif
