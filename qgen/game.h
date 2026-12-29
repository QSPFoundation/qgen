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

#ifndef _QGEN_GAME_H_
    #define _QGEN_GAME_H_

    #include <wx/wx.h>
    #include <wx/xml/xml.h>
    #include "datacontainer.h"
    #include "utils.h"

    typedef wchar_t QSP_CHAR;
    #define QSP_FMT2(x) L##x
    #define QSP_FMT(x) QSP_FMT2(x)

    #define QSP_STRLEN wcslen
    #define QSP_STRCHR wcschr
    #define QSP_STRTOL wcstol
    #define QSP_STRCMP wcscmp
    #define QSP_FROM_OS_CHAR(a) qspReverseConvertUC(a, qspCP1251ToUnicodeTable)
    #define QSP_TO_OS_CHAR(a) qspDirectConvertUC(a, qspCP1251ToUnicodeTable)
    #define QSP_WCTOB
    #define QSP_BTOWC

    #define QSP_LEN(x) (sizeof(x) / sizeof(QSP_CHAR) - 1)

    #define QSP_CODREMOV 5
    #define QSP_SPACES QSP_FMT(" \t")
    #define QSP_STRSDELIM QSP_FMT("\r\n")
    #define QSP_DELIMS QSP_FMT("():;=+-*/<>!&,[] \t'\"{}^.?~\\|@\r\n")

    #define QSP_GAMEID QSP_FMT("QSPGAME")
    #define QGEN_PASSWD QSP_FMT("No")
    #define QGEN_MAXACTIONS 50
    #define QGEN_MAXFOLDERNAMELEN 100
    #define QGEN_MAXLOCATIONNAMELEN 100
    #define QGEN_MAXACTIONNAMELEN 500
    #define QGEN_BOM "\xFF\xFE"

    class Controls;

    char *qspReadQuest(const wxString &fileName);
    bool qspOpenQuest(char *buf, wxWindow *parent, Controls *controls, wxString &password, bool merge);
    long qspSaveQuest(const wxString &passwd, Controls *controls, char **buf);
    long qspExportTxt(Controls *controls, char **buf);
    bool qspExportTxt2Gam(const wxString &fileName, Controls *controls);
    bool qspImportTxt2Gam(const wxString &fileName, const wxString &gamePath, Controls *controls);

    bool OpenConfigFile(DataContainer *container, const wxString &file);
    bool SaveConfigFile(DataContainer *container, const wxString &file);

#endif
