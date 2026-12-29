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

#include "settings.h"
#include <wx/listimpl.cpp>

WX_DEFINE_LIST(ObserversList);

struct DefaultGeneralColour
{
    GeneralColourType Type;
    wxColour Light;
    wxColour Dark;
};

static const DefaultGeneralColour DefaultGeneralColours[] =
{
    { GENERAL_BASE_BACK, wxColour(220, 220, 220), wxColour(45, 45, 48) },
    { GENERAL_BASE_FONT, wxColour(0, 0, 0), wxColour(212, 212, 212) },
    { GENERAL_TEXT_BACK, wxColour(220, 220, 220), wxColour(30, 30, 30) },
    { GENERAL_ALT_TEXT_BACK, wxColour(230, 230, 230), wxColour(37, 37, 38) }
};

struct DefaultSyntaxColour
{
    SyntaxType Type;
    wxColour Light;
    wxColour Dark;
};

static const DefaultSyntaxColour DefaultSyntaxColours[] =
{
    { SYNTAX_TEXT, wxColour(0, 0, 0), wxColour(212, 212, 212) },
    { SYNTAX_LINE_NUMBERS, wxColour(100, 100, 100), wxColour(133, 133, 133) },
    { SYNTAX_STATEMENTS, wxColour(0, 0, 255), wxColour(86, 156, 214) },
    { SYNTAX_FUNCTIONS, wxColour(0, 0, 255), wxColour(86, 156, 214) },
    { SYNTAX_SYS_VARIABLES, wxColour(0, 0, 255), wxColour(86, 156, 214) },
    { SYNTAX_LOC_CALLS, wxColour(121, 94, 38), wxColour(220, 220, 170) },
    { SYNTAX_STRINGS, wxColour(0, 120, 25), wxColour(106, 190, 106) },
    { SYNTAX_NUMBERS, wxColour(150, 0, 150), wxColour(197, 134, 192) },
    { SYNTAX_OPERATIONS, wxColour(0, 0, 140), wxColour(156, 170, 255) },
    { SYNTAX_LABELS, wxColour(255, 0, 0), wxColour(244, 112, 112) },
    { SYNTAX_COMMENTS, wxColour(130, 130, 130), wxColour(128, 128, 128) }
};

Settings::Settings()
{
    InitSettings();
    LoadSettings();
}

void Settings::InitSettings()
{
    wxString configPath = Utils::GetAppPath(wxEmptyString, QGEN_CONFIG);
    if (!wxFileExists(configPath) && !wxFileName::IsDirWritable(Utils::GetAppPath()))
        configPath = Utils::GetConfigPath(wxEmptyString, QGEN_CONFIG);

    _currentConfigPath = configPath;
    _currentPlayerPath = Utils::GetAppPath(wxEmptyString, wxT("qspgui.exe"));
    _currentHelpPath = Utils::GetAppPath(wxEmptyString, wxT("qsp.chm"));
    _currentTxt2GamPath = Utils::GetAppPath(wxEmptyString, wxT("txt2gam.exe"));
    _leftFramePos = 10;
    _topFramePos = 10;
    _frameWidth = 700;
    _frameHeight = 550;
    _optionsDialogWidth = 420;
    _optionsDialogHeight = 320;
    _isFrameMaximized = false;
    _toShowStatusBar = true;

    _panelsConfig = wxT("layout2|")\
        wxT("name=LocationNotebook;state=768;dir=5;layer=0;row=0;pos=0;prop=100000|")\
        wxT("name=Toolbar;state=2106096;dir=1;layer=10;row=0;pos=0;prop=100000;bestw=540;besth=34|")\
        wxT("name=LocationList;state=23070716;dir=4;layer=1;row=0;pos=0;prop=100000;bestw=166|")\
        wxT("dock_size(5,0,0)=186|dock_size(4,1,0)=168|dock_size(1,10,0)=28|");

    _toAutoSave = false;
    _autoSaveInterval = 5;
    _toAutoSaveOnFocusLoss = false;
    _toShowShortLocsDescs = false;
    _isLocDescVisible = true;
    _isLocActsVisible = true;
    _toWrapLines = false;
    _toOpenNewLoc = true;
    _toOpenNewAct = true;
    _toOpenLastGame = true;
    _toCheckUpdates = true;
    _toShowLinesNums = true;
    _toShowHiddenChars = false;
    _toShowCallTips = false;
    _toHighlightBrackets = true;
    _toCreateFirstLoc = false;
    _firstLocName = wxEmptyString;
    _toShowLocsIcons = true;
    _toCollapseCode = false;
    _heightsPercent = 60;
    _widthsPercent1 = 30;
    _widthsPercent2 = 30;
    _tabSize = 4;
    _idLang = wxLANGUAGE_DEFAULT;

    _font[SYNTAX_TEXT] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New"));
    _font[SYNTAX_LINE_NUMBERS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New"));
    _font[SYNTAX_STATEMENTS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_FUNCTIONS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_SYS_VARIABLES] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_LOC_CALLS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_STRINGS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New"));
    _font[SYNTAX_NUMBERS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_OPERATIONS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_LABELS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_BOLD, false, wxT("Courier New"));
    _font[SYNTAX_COMMENTS] = wxFont(10, wxFONTFAMILY_DEFAULT, wxFONTSTYLE_NORMAL, wxFONTWEIGHT_NORMAL, false, wxT("Courier New"));

    ColourScheme colours = GetDefaultColours(wxSystemSettings::GetAppearance().IsDark());
    _textBackColour = colours.General[GENERAL_TEXT_BACK];
    _altTextBackColour = colours.General[GENERAL_ALT_TEXT_BACK];
    _baseBackColour = colours.General[GENERAL_BASE_BACK];
    _baseFontColour = colours.General[GENERAL_BASE_FONT];
    for (int i = 0; i < SYNTAX_DUMMY; ++i)
        _colour[i] = colours.Syntax[i];
}

void Settings::PostInitLocaleSettings()
{
    if (_firstLocName.IsEmpty())
        _firstLocName = _("Start");
}

void Settings::LoadSettings()
{
    wxString langName;
    if (!wxFileExists(_currentConfigPath)) return;

    wxFileConfig cfg(wxEmptyString, wxEmptyString, _currentConfigPath);
    cfg.SetExpandEnvVars(false);
    cfg.Read(wxT("Paths/Player"), &_currentPlayerPath);
    cfg.Read(wxT("Paths/Help"), &_currentHelpPath);
    cfg.Read(wxT("Paths/Txt2Gam"), &_currentTxt2GamPath);
    cfg.Read(wxT("Paths/LastGame"), &_lastGamePath);
    cfg.Read(wxT("Pos/Left"), &_leftFramePos);
    cfg.Read(wxT("Pos/Top"), &_topFramePos);
    cfg.Read(wxT("Pos/Width"), &_frameWidth);
    cfg.Read(wxT("Pos/Height"), &_frameHeight);
    cfg.Read(wxT("Pos/Maximize"), &_isFrameMaximized);
    cfg.Read(wxT("Pos/ShowStatusBar"), &_toShowStatusBar);
    cfg.Read(wxT("Pos/HeightsCoef"), &_heightsPercent);
    cfg.Read(wxT("Pos/WidthsCoef1"), &_widthsPercent1);
    cfg.Read(wxT("Pos/WidthsCoef2"), &_widthsPercent2);
    cfg.Read(wxT("Pos/Panels"), &_panelsConfig);
    cfg.Read(wxT("OptionsDialog/Width"), &_optionsDialogWidth);
    cfg.Read(wxT("OptionsDialog/Height"), &_optionsDialogHeight);
    cfg.Read(wxT("General/AutoSave"), &_toAutoSave);
    cfg.Read(wxT("General/AutoSaveTimeInterval"), &_autoSaveInterval);
    cfg.Read(wxT("General/AutoSaveOnFocusLoss"), &_toAutoSaveOnFocusLoss);
    cfg.Read(wxT("General/ShowShortLocsDescs"), &_toShowShortLocsDescs);
    cfg.Read(wxT("General/LocDescVisible"), &_isLocDescVisible);
    cfg.Read(wxT("General/LocActsVisible"), &_isLocActsVisible);
    cfg.Read(wxT("General/OpenNewLoc"), &_toOpenNewLoc);
    cfg.Read(wxT("General/OpenNewAct"), &_toOpenNewAct);
    cfg.Read(wxT("General/OpenLastGame"), &_toOpenLastGame);
    cfg.Read(wxT("General/CheckUpdates"), &_toCheckUpdates);
    cfg.Read(wxT("General/CreateFirstLoc"), &_toCreateFirstLoc);
    cfg.Read(wxT("General/FirstLocName"), &_firstLocName);
    cfg.Read(wxT("General/ShowLocsIcons"), &_toShowLocsIcons);
    cfg.Read(wxT("General/Language"), &langName);
    cfg.Read(wxT("Editor/WrapLines"), &_toWrapLines);
    cfg.Read(wxT("Editor/ShowLinesNums"), &_toShowLinesNums);
    cfg.Read(wxT("Editor/CollapseCode"), &_toCollapseCode);
    cfg.Read(wxT("Editor/ShowHiddenChars"), &_toShowHiddenChars);
    cfg.Read(wxT("Editor/ShowCallTips"), &_toShowCallTips);
    cfg.Read(wxT("Editor/HighlightBrackets"), &_toHighlightBrackets);
    cfg.Read(wxT("Editor/TabSize"), &_tabSize);
    cfg.Read(wxT("Fonts/Statements"), &_font[SYNTAX_STATEMENTS]);
    cfg.Read(wxT("Fonts/Functions"), &_font[SYNTAX_FUNCTIONS]);
    cfg.Read(wxT("Fonts/SysVariables"), &_font[SYNTAX_SYS_VARIABLES]);
    cfg.Read(wxT("Fonts/LocCalls"), &_font[SYNTAX_LOC_CALLS], _font[SYNTAX_FUNCTIONS]);
    cfg.Read(wxT("Fonts/Strings"), &_font[SYNTAX_STRINGS]);
    cfg.Read(wxT("Fonts/Numbers"), &_font[SYNTAX_NUMBERS]);
    cfg.Read(wxT("Fonts/Operations"), &_font[SYNTAX_OPERATIONS]);
    cfg.Read(wxT("Fonts/Labels"), &_font[SYNTAX_LABELS]);
    cfg.Read(wxT("Fonts/Comments"), &_font[SYNTAX_COMMENTS]);
    cfg.Read(wxT("Fonts/LineNumbers"), &_font[SYNTAX_LINE_NUMBERS]);
    cfg.Read(wxT("Fonts/Base"), &_font[SYNTAX_TEXT]);
    cfg.Read(wxT("Fonts/Text"), &_font[SYNTAX_TEXT]);
    cfg.Read(wxT("Colours/Statements"), &_colour[SYNTAX_STATEMENTS]);
    cfg.Read(wxT("Colours/Functions"), &_colour[SYNTAX_FUNCTIONS]);
    cfg.Read(wxT("Colours/SysVariables"), &_colour[SYNTAX_SYS_VARIABLES]);
    cfg.Read(wxT("Colours/LocCalls"), &_colour[SYNTAX_LOC_CALLS], _colour[SYNTAX_FUNCTIONS]);
    cfg.Read(wxT("Colours/Strings"), &_colour[SYNTAX_STRINGS]);
    cfg.Read(wxT("Colours/Numbers"), &_colour[SYNTAX_NUMBERS]);
    cfg.Read(wxT("Colours/Operations"), &_colour[SYNTAX_OPERATIONS]);
    cfg.Read(wxT("Colours/Labels"), &_colour[SYNTAX_LABELS]);
    cfg.Read(wxT("Colours/Comments"), &_colour[SYNTAX_COMMENTS]);
    cfg.Read(wxT("Colours/LineNumbers"), &_colour[SYNTAX_LINE_NUMBERS]);
    cfg.Read(wxT("Colours/Base"), &_baseFontColour);
    cfg.Read(wxT("Colours/Text"), &_colour[SYNTAX_TEXT], _baseFontColour);
    cfg.Read(wxT("Colours/TextBackground"), &_textBackColour);
    cfg.Read(wxT("Colours/AltTextBackground"), &_altTextBackColour);
    cfg.Read(wxT("Colours/BaseBackground"), &_baseBackColour);
    _hotkeysStore.LoadHotkeysData(cfg);
    _searchDataStore.LoadSearchData(cfg);

    _autoSaveInterval = wxClip(_autoSaveInterval, 1, 60);
    if (langName.IsEmpty())
        _idLang = wxLANGUAGE_DEFAULT;
    else
    {
        const wxLanguageInfo *langInfo = wxLocale::FindLanguageInfo(langName);
        if (langInfo)
            _idLang = langInfo->Language;
        else
            _idLang = wxLANGUAGE_DEFAULT;
    }
}

void Settings::SaveSettings()
{
    wxString langName = wxLocale::GetLanguageCanonicalName(_idLang);

    wxFileConfig cfg(wxEmptyString, wxEmptyString, _currentConfigPath);

    cfg.Write(wxT("Paths/Player"), _currentPlayerPath);
    cfg.Write(wxT("Paths/Help"), _currentHelpPath);
    cfg.Write(wxT("Paths/Txt2Gam"), _currentTxt2GamPath);
    cfg.Write(wxT("Paths/LastGame"), _lastGamePath);
    cfg.Write(wxT("Pos/Left"), _leftFramePos);
    cfg.Write(wxT("Pos/Top"), _topFramePos);
    cfg.Write(wxT("Pos/Width"), _frameWidth);
    cfg.Write(wxT("Pos/Height"), _frameHeight);
    cfg.Write(wxT("Pos/Maximize"), _isFrameMaximized);
    cfg.Write(wxT("Pos/ShowStatusBar"), _toShowStatusBar);
    cfg.Write(wxT("Pos/HeightsCoef"), _heightsPercent);
    cfg.Write(wxT("Pos/WidthsCoef1"), _widthsPercent1);
    cfg.Write(wxT("Pos/WidthsCoef2"), _widthsPercent2);
    cfg.Write(wxT("Pos/Panels"), _panelsConfig);
    cfg.Write(wxT("OptionsDialog/Width"), _optionsDialogWidth);
    cfg.Write(wxT("OptionsDialog/Height"), _optionsDialogHeight);
    cfg.Write(wxT("General/AutoSave"), _toAutoSave);
    cfg.Write(wxT("General/AutoSaveTimeInterval"), _autoSaveInterval);
    cfg.Write(wxT("General/AutoSaveOnFocusLoss"), _toAutoSaveOnFocusLoss);
    cfg.Write(wxT("General/ShowShortLocsDescs"), _toShowShortLocsDescs);
    cfg.Write(wxT("General/LocDescVisible"), _isLocDescVisible);
    cfg.Write(wxT("General/LocActsVisible"), _isLocActsVisible);
    cfg.Write(wxT("General/OpenNewLoc"), _toOpenNewLoc);
    cfg.Write(wxT("General/OpenNewAct"), _toOpenNewAct);
    cfg.Write(wxT("General/OpenLastGame"), _toOpenLastGame);
    cfg.Write(wxT("General/CheckUpdates"), _toCheckUpdates);
    cfg.Write(wxT("General/CreateFirstLoc"), _toCreateFirstLoc);
    cfg.Write(wxT("General/FirstLocName"), _firstLocName);
    cfg.Write(wxT("General/ShowLocsIcons"), _toShowLocsIcons);
    cfg.Write(wxT("General/Language"), langName);
    cfg.Write(wxT("Editor/WrapLines"), _toWrapLines);
    cfg.Write(wxT("Editor/ShowLinesNums"), _toShowLinesNums);
    cfg.Write(wxT("Editor/CollapseCode"), _toCollapseCode);
    cfg.Write(wxT("Editor/ShowHiddenChars"), _toShowHiddenChars);
    cfg.Write(wxT("Editor/ShowCallTips"), _toShowCallTips);
    cfg.Write(wxT("Editor/HighlightBrackets"), _toHighlightBrackets);
    cfg.Write(wxT("Editor/TabSize"), _tabSize);
    cfg.Write(wxT("Fonts/Statements"), _font[SYNTAX_STATEMENTS]);
    cfg.Write(wxT("Fonts/Functions"), _font[SYNTAX_FUNCTIONS]);
    cfg.Write(wxT("Fonts/SysVariables"), _font[SYNTAX_SYS_VARIABLES]);
    cfg.Write(wxT("Fonts/LocCalls"), _font[SYNTAX_LOC_CALLS]);
    cfg.Write(wxT("Fonts/Strings"), _font[SYNTAX_STRINGS]);
    cfg.Write(wxT("Fonts/Numbers"), _font[SYNTAX_NUMBERS]);
    cfg.Write(wxT("Fonts/Operations"), _font[SYNTAX_OPERATIONS]);
    cfg.Write(wxT("Fonts/Labels"), _font[SYNTAX_LABELS]);
    cfg.Write(wxT("Fonts/Comments"), _font[SYNTAX_COMMENTS]);
    cfg.Write(wxT("Fonts/LineNumbers"), _font[SYNTAX_LINE_NUMBERS]);
    cfg.Write(wxT("Fonts/Text"), _font[SYNTAX_TEXT]);
    cfg.Write(wxT("Colours/Statements"), _colour[SYNTAX_STATEMENTS]);
    cfg.Write(wxT("Colours/Functions"), _colour[SYNTAX_FUNCTIONS]);
    cfg.Write(wxT("Colours/SysVariables"), _colour[SYNTAX_SYS_VARIABLES]);
    cfg.Write(wxT("Colours/LocCalls"), _colour[SYNTAX_LOC_CALLS]);
    cfg.Write(wxT("Colours/Strings"), _colour[SYNTAX_STRINGS]);
    cfg.Write(wxT("Colours/Numbers"), _colour[SYNTAX_NUMBERS]);
    cfg.Write(wxT("Colours/Operations"), _colour[SYNTAX_OPERATIONS]);
    cfg.Write(wxT("Colours/Labels"), _colour[SYNTAX_LABELS]);
    cfg.Write(wxT("Colours/Comments"), _colour[SYNTAX_COMMENTS]);
    cfg.Write(wxT("Colours/LineNumbers"), _colour[SYNTAX_LINE_NUMBERS]);
    cfg.Write(wxT("Colours/Base"), _baseFontColour);
    cfg.Write(wxT("Colours/Text"), _colour[SYNTAX_TEXT]);
    cfg.Write(wxT("Colours/TextBackground"), _textBackColour);
    cfg.Write(wxT("Colours/AltTextBackground"), _altTextBackColour);
    cfg.Write(wxT("Colours/BaseBackground"), _baseBackColour);
    _hotkeysStore.SaveHotkeysData(cfg);
    _searchDataStore.SaveSearchData(cfg);
}

void Settings::AddObserver(ISettingsObserver *obj)
{
    _observers.push_back(obj);
}

void Settings::RemoveObserver(ISettingsObserver *obj)
{
    _observers.remove(obj);
}

void Settings::NotifyAll()
{
    for (ObserversList::const_iterator i = _observers.begin(); i != _observers.end(); ++i)
        (*i)->OnSettingsUpdated(true);
}

ColourScheme Settings::GetDefaultColours(bool isDark)
{
    ColourScheme colours;
    for (size_t i = 0; i < WXSIZEOF(DefaultGeneralColours); ++i)
        colours.General[DefaultGeneralColours[i].Type] = isDark ? DefaultGeneralColours[i].Dark : DefaultGeneralColours[i].Light;
    for (size_t i = 0; i < WXSIZEOF(DefaultSyntaxColours); ++i)
        colours.Syntax[DefaultSyntaxColours[i].Type] = isDark ? DefaultSyntaxColours[i].Dark : DefaultSyntaxColours[i].Light;
    return colours;
}
