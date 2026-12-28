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

#include "datacontainer.h"
#include <wx/arrimpl.cpp>

WX_DEFINE_OBJARRAY(ActionDataArray);
WX_DEFINE_OBJARRAY(LocationDataArray);
WX_DEFINE_OBJARRAY(FolderDataArray);
WX_DEFINE_OBJARRAY(LocationsGroupArray);
WX_DEFINE_ARRAY_PTR(LocationData *, LocationDataPtrArray);

DataContainer::DataContainer()
{
    _isSaved = true;
}

int DataContainer::CmpLocationsAsc(const wxString &first, const wxString &second)
{
    return first.CmpNoCase(second);
}

int DataContainer::CmpLocationsDesc(const wxString &first, const wxString &second)
{
    return second.CmpNoCase(first);
}

int DataContainer::FindFolderIndex(const wxString &name) const
{
    wxString upperName(name.Upper());
    int i, count = _folders.GetCount();
    for (i = 0; i < count; ++i)
        if (upperName == _folders[i].Name.Upper()) return i;
    return -1;
}

int DataContainer::FindLocationIndex(const wxString& locName) const
{
    wxString upperName(locName.Upper());
    int i, count = _locationArray.GetCount();
    for (i = 0; i < count; ++i)
        if (upperName == _locationArray[i].UpperName) return i;
    return -1;
}

int DataContainer::FindActionIndex(size_t locIndex, const wxString& actName) const
{
    wxString upperName(actName.Upper());
    LocationData &loc = _locationArray[locIndex];
    int i, count = loc.Actions.GetCount();
    for (i = 0; i < count; ++i)
        if (upperName == loc.Actions[i].Description.Upper()) return i;
    return -1;
}

int DataContainer::AddLocation(const wxString &name)
{
    if (FindLocationIndex(name) >= 0) return -1;
    LocationData *loc = new LocationData;
    loc->Name = name;
    loc->UpperName = name.Upper();
    loc->FolderIndex = -1;
    _locationArray.Add(loc);
    _isSaved = false;
    return (int)_locationArray.GetCount() - 1;
}

bool DataContainer::RenameLocation(size_t locIndex, const wxString& newName)
{
    int index = FindLocationIndex(newName);
    if (index >= 0 && index != locIndex) return false;
    _locationArray[locIndex].Name = newName;
    _locationArray[locIndex].UpperName = newName.Upper();
    _isSaved = false;
    return true;
}

void DataContainer::UpdateUpperNames()
{
    size_t i, count = _locationArray.GetCount();
    for (i = 0; i < count; ++i)
        _locationArray[i].UpperName = _locationArray[i].Name.Upper();
}

void DataContainer::DeleteLocation(size_t locIndex)
{
    int locPos = GetLocationPos(locIndex);
    if (locPos >= 0)
    {
        size_t count = _folders.GetCount();
        for (size_t i = 0; i < count; ++i)
        {
            if (_folders[i].Position > locPos)
                _folders[i].Position--;
        }
    }
    _locationArray.RemoveAt(locIndex);
    _isSaved = false;
}

void DataContainer::DeleteAction(size_t locIndex, size_t actIndex)
{
    _locationArray[locIndex].Actions.RemoveAt(actIndex);
    _isSaved = false;
}

int DataContainer::AddAction(size_t locIndex, const wxString& actName)
{
    if (FindActionIndex(locIndex, actName) >= 0) return -1;
    ActionData *act = new ActionData;
    act->Description = actName;
    _locationArray[locIndex].Actions.Add(act);
    _isSaved = false;
    return (int)_locationArray[locIndex].Actions.GetCount() - 1;
}

bool DataContainer::RenameAction(size_t locIndex, size_t actIndex, const wxString& actNewName)
{
    int index = FindActionIndex(locIndex, actNewName);
    if (index >= 0 && index != actIndex) return false;
    _locationArray[locIndex].Actions[actIndex].Description = actNewName;
    _isSaved = false;
    return true;
}

void DataContainer::SetActionCode(size_t locIndex, size_t actIndex, const wxString& actCode)
{
    _locationArray[locIndex].Actions[actIndex].Code = actCode;
    _isSaved = false;
}

wxString DataContainer::GetActionCode(size_t locIndex, size_t actIndex) const
{
    return _locationArray[locIndex].Actions[actIndex].Code;
}

size_t DataContainer::GetActionsCount(size_t locIndex) const
{
    return _locationArray[locIndex].Actions.GetCount();
}

wxString DataContainer::GetActionName(size_t locIndex, size_t actIndex) const
{
    return _locationArray[locIndex].Actions[actIndex].Description;
}

void DataContainer::SetLocationDesc(size_t locIndex, const wxString& desc)
{
    _locationArray[locIndex].Description = desc;
    _isSaved = false;
}

void DataContainer::SetLocationCode(size_t locIndex, const wxString& code)
{
    _locationArray[locIndex].Code = code;
    _isSaved = false;
}

wxString DataContainer::GetLocationDesc(size_t locIndex) const
{
    return _locationArray[locIndex].Description;
}

wxString DataContainer::GetLocationCode(size_t locIndex) const
{
    return _locationArray[locIndex].Code;
}

void DataContainer::ClearLocation(size_t locIndex)
{
    _locationArray[locIndex].Description.Clear();
    _locationArray[locIndex].Code.Clear();
    _locationArray[locIndex].Actions.Clear();
    _isSaved = false;
}

void DataContainer::DeleteAllActions(size_t locIndex)
{
    _locationArray[locIndex].Actions.Clear();
    _isSaved = false;
}

bool DataContainer::IsLocEmpty(size_t locIndex) const
{
    if (_locationArray[locIndex].Code.IsEmpty() &&
        _locationArray[locIndex].Description.IsEmpty() &&
        _locationArray[locIndex].Actions.IsEmpty()) return true;
    return false;
}

wxString DataContainer::GetLocationName(const size_t &locIndex) const
{
    return _locationArray[locIndex].Name;
}

wxString DataContainer::GetLocationUpperName(size_t locIndex) const
{
    return _locationArray[locIndex].UpperName;
}

wxString DataContainer::GetActionPicturePath(size_t locIndex, size_t actIndex) const
{
    return _locationArray[locIndex].Actions[actIndex].ImagePath;
}

bool DataContainer::SetActionPicturePath(size_t locIndex, size_t actIndex, const wxString &pathPict)
{
    _locationArray[locIndex].Actions[actIndex].ImagePath = pathPict;
    _isSaved = false;
    return true;
}

size_t DataContainer::GetLocationsCount() const
{
    return _locationArray.GetCount();
}

void DataContainer::Clear()
{
    _locationArray.Clear();
    _folders.Clear();
    _isSaved = false;
}

bool DataContainer::IsEmpty() const
{
    return _locationArray.IsEmpty();
}

bool DataContainer::GetLocActions(size_t locIndex, wxArrayString& actions) const
{
    actions.Clear();
    for (size_t i = 0; i < _locationArray[locIndex].Actions.Count(); ++i)
        actions.Add(_locationArray[locIndex].Actions[i].Description);
    return true;
}

void DataContainer::MoveLocationTo(size_t locIndex, size_t moveTo)
{
    if (locIndex == moveTo) return;
    LocationData *data = _locationArray.Detach(locIndex);
    _locationArray.Insert(data, moveTo);
    _isSaved = false;
}

bool DataContainer::ArrangeLocations(const wxArrayInt &locsOrder)
{
    bool isMoved = false;
    size_t i, count = _locationArray.GetCount();
    LocationDataPtrArray locs;
    locs.Add(NULL, count);
    for (i = count; i > 0; --i)
        locs[i - 1] = _locationArray.Detach(i - 1);
    wxArrayInt arranged(locsOrder);
    for (i = 0; i < count; ++i)
        arranged.Add(i);
    for (i = 0; i < arranged.GetCount(); ++i)
    {
        size_t index = arranged[i];
        if (index >= count || !locs[index]) continue;
        if (index != _locationArray.GetCount()) isMoved = true;
        _locationArray.Add(locs[index]);
        locs[index] = NULL;
    }
    if (isMoved) _isSaved = false;
    return isMoved;
}

void DataContainer::MoveActionTo(size_t locIndex, size_t actIndex, size_t moveTo)
{
    ActionData *data = _locationArray[locIndex].Actions.Detach(actIndex);
    _locationArray[locIndex].Actions.Insert(data, moveTo);
    _isSaved = false;
}

void DataContainer::SetLocFolder(size_t locIndex, int folderIndex)
{
    if (_locationArray[locIndex].FolderIndex == folderIndex)
        return;
    _locationArray[locIndex].FolderIndex = folderIndex;
    _isSaved = false;
}

int DataContainer::GetLocFolder(size_t locIndex) const
{
    return _locationArray[locIndex].FolderIndex;
}

int DataContainer::AddFolder(const wxString &name)
{
    if (FindFolderIndex(name) >= 0) return -1;
    FolderData *data = new FolderData;
    data->Name = name;
    data->Position = -1;
    _folders.Add(data);
    _isSaved = false;
    return (int)_folders.GetCount() - 1;
}

bool DataContainer::RenameFolder(size_t folderIndex, const wxString &newName)
{
    int index = FindFolderIndex(newName);
    if (index >= 0 && index != folderIndex) return false;
    _folders[folderIndex].Name = newName;
    _isSaved = false;
    return true;
}

void DataContainer::DeleteFolder(size_t folderIndex)
{
    int count = (int)_locationArray.GetCount();
    for (int i = count - 1; i >= 0; --i)
    {
        if (_locationArray[i].FolderIndex == folderIndex)
            _locationArray[i].FolderIndex = -1;
        else if (_locationArray[i].FolderIndex > (int)folderIndex)
            _locationArray[i].FolderIndex--;
    }
    count = (int)_folders.GetCount();
    for (int i = count - 1; i >= 0; --i)
    {
        if (i > (int)folderIndex)
            _folders[i].Position--;
    }
    _folders.RemoveAt(folderIndex);
    _isSaved = false;
}

void DataContainer::MoveFolder(size_t folderIndex, size_t moveToPos)
{
    if (folderIndex == moveToPos) return;
    FolderData *data = _folders.Detach(folderIndex);
    _folders.Insert(data, moveToPos);
    _isSaved = false;
}

void DataContainer::SetFolderPos(size_t folderIndex, long pos)
{
    if (_folders[folderIndex].Position == pos) return;
    _folders[folderIndex].Position = pos;
    _isSaved = false;
}

size_t DataContainer::GetFoldersCount() const
{
    return _folders.GetCount();
}

wxString DataContainer::GetFolderName(size_t index) const
{
    return _folders[index].Name;
}

void DataContainer::GetLocationsGroups(LocationsGroupArray &groups) const
{
    size_t i, locsCount = _locationArray.GetCount(), foldersCount = _folders.GetCount();
    LocationsGroupArray folderGroups;
    for (i = 0; i < foldersCount; ++i)
    {
        LocationsGroup *group = new LocationsGroup;
        group->FolderIndex = i;
        folderGroups.Add(group);
    }
    wxArrayInt rootLocs;
    for (i = 0; i < locsCount; ++i)
    {
        int folderIndex = _locationArray[i].FolderIndex;
        if (folderIndex < 0)
            rootLocs.Add(i);
        else if ((size_t)folderIndex < foldersCount)
            folderGroups[folderIndex].Locations.Add(i);
    }
    wxArrayInt folderAtPos;
    folderAtPos.Add(-1, locsCount + foldersCount + 1);
    for (i = 0; i < foldersCount; ++i)
    {
        int folderPos = _folders[i].Position;
        if (folderPos >= 0 && (size_t)folderPos < folderAtPos.GetCount() && folderAtPos[folderPos] < 0)
            folderAtPos[folderPos] = i;
    }
    groups.Clear();
    size_t pos = 0, rootInd = 0;
    while (folderAtPos[pos] >= 0 || rootInd < rootLocs.GetCount())
    {
        if (folderAtPos[pos] >= 0)
        {
            const LocationsGroup &folderGroup = folderGroups[folderAtPos[pos]];
            groups.Add(folderGroup);
            pos += folderGroup.Locations.GetCount() + 1;
        }
        else
        {
            LocationsGroup *rootGroup = new LocationsGroup;
            rootGroup->FolderIndex = -1;
            while (rootInd < rootLocs.GetCount() && folderAtPos[pos] < 0)
            {
                rootGroup->Locations.Add(rootLocs[rootInd++]);
                ++pos;
            }
            groups.Add(rootGroup);
        }
    }
}

int DataContainer::GetLocationPos(size_t locIndex) const
{
    LocationsGroupArray groups;
    GetLocationsGroups(groups);
    int pos = 0;
    for (size_t i = 0; i < groups.GetCount(); ++i)
    {
        if (groups[i].FolderIndex >= 0) ++pos;
        int index = groups[i].Locations.Index(locIndex);
        if (index != wxNOT_FOUND)
            return pos + index;
        pos += groups[i].Locations.GetCount();
    }
    return -1;
}

void DataContainer::SortLocsInFolder(int folderIndex, bool isAscending)
{
    wxArrayString names;
    wxArrayInt positions;
    LocationData *data = _locationArray.Detach(0);
    size_t count = _locationArray.GetCount();
    long startIndex = -1;
    for (size_t i = 0; i < count; ++i)
    {
        if (_locationArray[i].FolderIndex == folderIndex)
        {
            if (startIndex < 0) startIndex = i;
            positions.Add(startIndex);
            names.Add(_locationArray[i].Name);
        }
        else
            startIndex = -1;
    }
    if (isAscending)
        names.Sort(CmpLocationsAsc);
    else
        names.Sort(CmpLocationsDesc);
    size_t namesCount = names.GetCount();
    for (size_t i = 0; i < namesCount; ++i)
    {
        long index = FindLocationIndex(names[i]);
        long moveTo = i + positions[i];
        if (moveTo >= count)
            moveTo = count - 1;
        MoveLocationTo(index, moveTo);
    }
    _locationArray.Insert(data, 0);
}
