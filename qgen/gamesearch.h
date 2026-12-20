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

        SearchResult()
        {
            Position = -1;
        }

        SearchResult(int position, const wxString& foundString)
        {
            Position = position;
            FoundString = foundString;
        }
    };

    class GameSearch
    {
    private:
        DataContainer * _container;
        wxString _searchString;
        bool _isCaseSensitive;
        bool _isWholeString;
        bool _isRegExp;
        wxRegEx _regExp;
        wxString _textToFind;
        bool _isBackward;
        size_t _locIndex;
        size_t _fieldIndex;
        int _foundPos; // position of the found text
        int _forwardPos;
        wxString _foundString;
        SearchPlace _foundAt;
        size_t _locsChecked;
        bool _foundAny; // true if we found anything during the search session
        size_t _cycleFieldIndex;
        int _cycleEndPos;

        static SearchPlace GetFieldPlace(size_t fieldIndex);
        static size_t GetFieldActIndex(size_t fieldIndex);
        size_t GetFieldsCount() const;
        wxString GetFieldText() const;
        bool IsLastVisit() const;
        bool IsEnded() const;
        void StartCycle();
        void SetDirection(bool isBackward);
        void EnterField(size_t fieldIndex);
        bool EnterNextLocation();
        bool MoveToNextField();
        bool FindInField();
        bool IsWholeWord(const wxString &text, size_t start, size_t length) const;
        SearchResult FindFrom(const wxString &text, const wxString &source, size_t startInd) const;
        SearchResult FindFirst(const wxString &text, int fromPos) const;
        SearchResult FindLast(const wxString &text, int beforePos) const;
    public:
        GameSearch(DataContainer *container);

        void Init();
        SearchStatus Find(const wxString &str, bool toFindAgain, bool isCaseSensitive,
            bool isWholeString, bool isRegExp, bool isBackward, size_t startLocIndex);
        bool SkipLocation(bool isBackward);
        void SetReplaced(size_t length);

        const wxString &GetSearchString() const { return _searchString; }
        SearchPlace GetFoundAt() const { return _foundAt; }
        size_t GetLocIndex() const { return _locIndex; }
        size_t GetActIndex() const { return GetFieldActIndex(_fieldIndex); }
        int GetFoundPos() const { return _foundPos; }
        const wxString &GetFoundString() const { return _foundString; }
        bool HasFoundAny() const { return _foundAny; }
    };

#endif
