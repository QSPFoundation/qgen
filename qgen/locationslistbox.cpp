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

#include "locationslistbox.h"
#include "mainframe.h"

#include "bitmaps/locslist_folder_closed.xpm"
#include "bitmaps/locslist_folder_opened.xpm"
#include "bitmaps/locslist_location_ball_closed.xpm"
#include "bitmaps/locslist_location_ball_opened.xpm"
#include "bitmaps/locslist_action_ball.xpm"

IMPLEMENT_CLASS(LocationsListBox, wxTreeCtrl)

BEGIN_EVENT_TABLE(LocationsListBox, wxTreeCtrl)
    EVT_KEY_DOWN(LocationsListBox::OnKeyDown)
    EVT_RIGHT_DOWN(LocationsListBox::OnRightClick)
    EVT_LEFT_DCLICK(LocationsListBox::OnDoubleClick)
    EVT_TREE_END_LABEL_EDIT(wxID_ANY, LocationsListBox::OnEndLabelEdit)
    EVT_TREE_BEGIN_DRAG(wxID_ANY, LocationsListBox::OnBeginDrag)
    EVT_TREE_END_DRAG(wxID_ANY, LocationsListBox::OnEndDrag)
    EVT_MOTION(LocationsListBox::OnMouseMove)
    EVT_LEAVE_WINDOW(LocationsListBox::OnLeaveWindow)
    EVT_TIMER(ID_SHOW_TIMER, LocationsListBox::OnTimer)
END_EVENT_TABLE()

static bool IsMatch(const wxString &name, const wxString &upperFilter)
{
    return upperFilter.IsEmpty() || name.Upper().Find(upperFilter) != wxNOT_FOUND;
}

LocationsListBox::LocationsListBox(wxWindow *parent, wxTopLevelWindow *mainFrame, wxWindowID id, IControls *controls, long style) :
    wxTreeCtrl(parent, id, wxDefaultPosition, wxDefaultSize, style), _showTimer(this, ID_SHOW_TIMER)
{
    _controls = controls;
    _mainFrame = mainFrame;
    _needForUpdate = false;

    _statesImageList.Create(16, 16);
    _statesImageList.Add(wxIcon(locslist_folder_closed_xpm));
    _statesImageList.Add(wxIcon(locslist_folder_opened_xpm));
    _statesImageList.Add(wxIcon(locslist_location_ball_closed_xpm));
    _statesImageList.Add(wxIcon(locslist_location_ball_opened_xpm));
    _statesImageList.Add(wxIcon(locslist_action_ball_xpm));

    AddRoot(wxT("Locs"));
    Update();
    _tip = new LocationTip(_mainFrame, _controls);
    _controls->GetSettings()->AddObserver(this);
}

LocationsListBox::~LocationsListBox()
{
    if (_showTimer.IsRunning())
        _showTimer.Stop();
    Clear();
    _controls->GetSettings()->RemoveObserver(this);
}

void LocationsListBox::Update(bool isFromObservable)
{
    Settings *settings = _controls->GetSettings();
    SetFont(settings->GetFont(SYNTAX_BASE));
    SetForegroundColour(settings->GetColour(SYNTAX_BASE));
    SetBackgroundColour(settings->GetBaseBackColour());
    ApplyStatesImageList();
    if (isFromObservable)
    {
        _controls->SyncWithLocationsList();
        _controls->UpdateLocationsList();
    }
}

bool LocationsListBox::IsItemOk(wxTreeItemId id, int flags)
{
    return id.IsOk() &&
        ((flags & wxTREE_HITTEST_ONITEMINDENT) |
         (flags & wxTREE_HITTEST_ONITEMICON) |
         (flags & wxTREE_HITTEST_ONITEMLABEL) |
         (flags & wxTREE_HITTEST_ONITEMRIGHT));
}

void LocationsListBox::OnRightClick(wxMouseEvent &event)
{
    wxMenu menu;
    int flags;
    wxTreeItemId id(HitTest(event.GetPosition(), flags));
    if (IsItemOk(id, flags))
    {
        SetFocus();
        SelectItem(id);
    }
    menu.Append(ID_LOC_CREATE, _("Create..."));
    menu.Append(ID_LOC_RENAME, _("Rename..."));
    menu.Append(ID_LOC_DEL, _("Delete"));
    menu.AppendSeparator();
    menu.Append(ID_FOLDER_CREAT, _("Create folder..."));
    menu.Append(ID_FOLDER_RENAME, _("Rename folder..."));
    menu.Append(ID_FOLDER_DEL, _("Delete folder"));
    menu.AppendSeparator();
    menu.Append(ID_LOC_COPY, _("Copy"));
    menu.Append(ID_LOC_PASTE, _("Paste"));
    menu.Append(ID_LOC_REPLACE, _("Replace"));
    menu.Append(ID_LOC_PASTENEW, _("Paste in..."));
    menu.Append(ID_LOC_CLEAR, _("Clear"));
    menu.AppendSeparator();
    menu.Append(ID_LOC_SORTASC, _("Sort ascending"));
    menu.Append(ID_LOC_SORTDESC, _("Sort descending"));
    menu.AppendSeparator();
    menu.Append(ID_LOC_EXPAND, _("Expand all"));
    menu.Append(ID_LOC_COLLAPSE, _("Collapse all"));
    _controls->UpdateMenuItems(&menu);
    PopupMenu(&menu);
}

void LocationsListBox::OnDoubleClick(wxMouseEvent &event)
{
    int flags;
    wxTreeItemId id(HitTest(event.GetPosition(), flags));
    if (IsItemOk(id, flags))
    {
        switch (GetItemType(id))
        {
        case DRAG_LOCATION:
            _controls->ShowLocation(GetItemText(id));
            break;
        case DRAG_ACTION:
            wxTreeItemId parent(GetItemParent(id));
            LocationPage *page = _controls->ShowLocation(GetItemText(parent));
            if (page)
            {
                int actIndex = GetItemPos(parent, id);
                if (actIndex >= 0) page->SelectAction(actIndex);
            }
            break;
        }
    }
    else
        event.Skip();
}

void LocationsListBox::Insert(const wxString &name, const wxString &pos, const wxString &folder)
{
    int image = -1;
    wxTreeItemId parent;
    if (folder.Length() > 0)
        parent = GetFolderByName(folder);
    else
        parent = GetRootItem();
    if (!parent.IsOk()) return;
    if (_controls->GetSettings()->GetShowLocsIcons())
        image = ICON_NOTACTIVELOC;
    if (pos.Length() > 0)
    {
        wxTreeItemId itemId(GetLocByName(GetRootItem(), pos));
        if (itemId.IsOk()) InsertItem(parent, itemId, name, image);
    }
    else
        InsertItem(parent, -1, name, image);
    _needForUpdate = true;
}

wxTreeItemId LocationsListBox::GetLocByName(const wxTreeItemId &parent, const wxString &name)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId idCur(GetFirstChild(parent, cookie));
    while (idCur.IsOk())
    {
        if (IsFolderItem(idCur))
        {
            idCur = GetLocByName(idCur, name);
            if (idCur.IsOk()) return idCur;
        }
        else
        {
            if (GetItemText(idCur) == name) return idCur;
        }
        idCur = GetNextChild(parent, cookie);
    }
    return wxTreeItemId();
}

wxTreeItemId LocationsListBox::GetFolderByName(const wxString &name)
{
    wxTreeItemIdValue cookie;
    wxTreeItemId parent(GetRootItem());
    wxTreeItemId idCur(GetFirstChild(parent, cookie));
    while (idCur.IsOk())
    {
        if (IsFolderItem(idCur) && GetItemText(idCur) == name)
            break;
        idCur = GetNextChild(parent, cookie);
    }
    return idCur;
}

bool LocationsListBox::SelectLocation(const wxString &name)
{
    wxTreeItemId itemId(GetLocByName(GetRootItem(), name));
    if (itemId.IsOk())
        SelectItem(itemId);
    else
        UnselectAll();
    return itemId.IsOk();
}

void LocationsListBox::SelectFolder(const wxString &name)
{
    wxTreeItemId itemId(GetFolderByName(name));
    if (itemId.IsOk()) SelectItem(itemId);
}

wxString LocationsListBox::GetStringSelection()
{
    wxTreeItemId id(GetSelection());
    if (id.IsOk())
    {
        if (GetItemParent(id) == GetRootItem())
        {
            if (!IsFolderItem(id))
                return GetItemText(id);
        }
        else
        {
            wxTreeItemId parent(GetItemParent(id));
            if (parent.IsOk())
            {
                if (IsFolderItem(parent))
                    return GetItemText(id);
                else
                    return GetItemText(parent);
            }
        }
    }
    return wxEmptyString;
}

wxString LocationsListBox::GetSelectedFolder()
{
    wxTreeItemId id(GetSelection());
    if (id.IsOk())
    {
        if (GetItemParent(id) == GetRootItem())
        {
            if (IsFolderItem(id))
                return GetItemText(id);
        }
        else
        {
            wxTreeItemId parent(GetItemParent(id));
            if (parent.IsOk())
            {
                if (IsFolderItem(parent))
                    return GetItemText(parent);
                else
                    return GetItemText(GetItemParent(parent));
            }
        }
    }
    return wxEmptyString;
}

void LocationsListBox::Clear()
{
    Freeze();
    DeleteChildren(GetRootItem());
    Thaw();
}

wxTreeItemId LocationsListBox::AppendLocation(const wxTreeItemId &parent, size_t locIndex)
{
    DataContainer *container = _controls->GetContainer();
    bool toShowIcons = _controls->GetSettings()->GetShowLocsIcons();
    wxTreeItemId id(AppendItem(parent, container->GetLocationName(locIndex), toShowIcons ? ICON_NOTACTIVELOC : -1));
    size_t actsCount = container->GetActionsCount(locIndex);
    for (size_t i = 0; i < actsCount; ++i)
        AppendItem(id, container->GetActionName(locIndex, i), toShowIcons ? ICON_ACTION : -1);
    return id;
}

void LocationsListBox::UpdateLocations()
{
    DataContainer *container = _controls->GetContainer();
    wxString upperFilter(_filter.Upper());
    LocationsGroupArray groups;
    container->GetLocationsGroups(groups);
    DeleteChildren(GetRootItem());
    wxArrayInt locs;
    for (size_t i = 0; i < groups.GetCount(); ++i)
    {
        const LocationsGroup &group = groups[i];
        bool isFolder = (group.FolderIndex >= 0);
        bool isFolderMatch = (isFolder && IsMatch(container->GetFolderName(group.FolderIndex), upperFilter));
        locs.Clear();
        for (size_t j = 0; j < group.Locations.GetCount(); ++j)
        {
            int locIndex = group.Locations[j];
            if (isFolderMatch || IsMatch(container->GetLocationName(locIndex), upperFilter))
                locs.Add(locIndex);
        }
        wxTreeItemId parent(GetRootItem());
        if (isFolder)
        {
            if (!isFolderMatch && locs.IsEmpty()) continue;
            parent = AddFolder(container->GetFolderName(group.FolderIndex));
        }
        for (size_t j = 0; j < locs.GetCount(); ++j)
            AppendLocation(parent, locs[j]);
        if (isFolder && IsFiltered())
            Expand(parent);
    }
    if (!groups.IsEmpty()) _needForUpdate = true;
}

void LocationsListBox::SaveExpandedFolders()
{
    _expandedFolders.Clear();
    wxTreeItemIdValue cookie;
    wxTreeItemId id(GetFirstChild(GetRootItem(), cookie));
    while (id.IsOk())
    {
        if (IsFolderItem(id) && IsExpanded(id))
            _expandedFolders.Add(GetItemText(id));
        id = GetNextChild(GetRootItem(), cookie);
    }
}

void LocationsListBox::RestoreExpandedFolders()
{
    for (size_t i = 0; i < _expandedFolders.GetCount(); ++i)
    {
        wxTreeItemId id(GetFolderByName(_expandedFolders[i]));
        if (id.IsOk()) Expand(id);
    }
}

void LocationsListBox::UpdateLocationActions(const wxString &name)
{
    wxArrayString actions;
    int locIndex = _controls->GetContainer()->FindLocationIndex(name);
    if (locIndex < 0) return;
    _controls->GetContainer()->GetLocActions(locIndex, actions);
    size_t i, count = actions.GetCount();
    wxTreeItemId id(GetLocByName(GetRootItem(), name));
    if (!id.IsOk()) return;
    DeleteChildren(id);
    if (_controls->GetSettings()->GetShowLocsIcons())
        for (i = 0; i < count; ++i) AppendItem(id, actions[i], ICON_ACTION);
    else
        for (i = 0; i < count; ++i) AppendItem(id, actions[i]);
}

void LocationsListBox::Delete(const wxString &name)
{
    wxTreeItemId id(GetLocByName(GetRootItem(), name));
    if (id.IsOk())
    {
        wxTreeCtrl::Delete(id);
        _needForUpdate = true;
    }
}

void LocationsListBox::ExpandCollapseItems(bool isExpand)
{
    Freeze();
    wxTreeItemIdValue cookie;
    wxTreeItemId parent(GetRootItem());
    wxTreeItemId id(GetFirstChild(parent, cookie));
    wxTreeItemId idFirst(id);
    while (id.IsOk())
    {
        if (isExpand)
            ExpandAllChildren(id);
        else
            CollapseAllChildren(id);
        id = GetNextChild(parent, cookie);
    }
    ScrollTo(idFirst);
    Thaw();
}

void LocationsListBox::OnEndLabelEdit(wxTreeEvent &event)
{
    if (event.IsEditCancelled()) return;
    wxTreeItemId id(event.GetItem());
    wxString label(event.GetLabel());
    wxString oldLabel(GetItemText(id));
    DataContainer *container = _controls->GetContainer();
    switch (GetItemType(id))
    {
    case DRAG_FOLDER:
        label = label.Trim().Trim(false);
        if (label.IsEmpty())
            _controls->ShowMessage(QGEN_MSG_EMPTYDATA);
        else
            _controls->RenameFolder(container->FindFolderIndex(oldLabel), label);
        break;
    case DRAG_LOCATION:
        label = label.Trim().Trim(false);
        if (label.IsEmpty())
            _controls->ShowMessage(QGEN_MSG_EMPTYDATA);
        else
            _controls->RenameLocation(container->FindLocationIndex(oldLabel), label);
        break;
    case DRAG_ACTION:
        if (label.IsEmpty())
            _controls->ShowMessage(QGEN_MSG_EMPTYDATA);
        else
        {
            size_t locIndex = container->FindLocationIndex(GetItemText(GetItemParent(id)));
            _controls->RenameAction(locIndex, container->FindActionIndex(locIndex, oldLabel), label);
        }
        break;
    }
    event.Veto();
}

void LocationsListBox::OnBeginDrag(wxTreeEvent &event)
{
    if (IsFiltered()) return;
    wxTreeItemId draggedItemId(event.GetItem());
    if (draggedItemId != GetRootItem() && draggedItemId.IsOk())
    {
        _draggedId = draggedItemId;
        _draggedType = GetItemType(draggedItemId);
        SetImageList(&_statesImageList);
        event.Allow();
    }
}

void LocationsListBox::OnEndDrag(wxTreeEvent &event)
{
    ApplyStatesImageList();
    wxTreeItemId destItemId(event.GetItem());
    wxString sourceItemName(GetItemText(_draggedId));
    long sourceItemImage = GetItemImage(_draggedId);
    if (!destItemId.IsOk())
    {
        if (_draggedType == DRAG_LOCATION)
        {
            wxSize size = GetSize();
            wxPoint point = event.GetPoint();
            if (point.x >= 0 && point.y >= 0 && point.x < size.GetWidth() && point.y < size.GetHeight())
            {
                wxRect lastItemRect;
                if (GetBoundingRect(GetLastChild(GetRootItem()), lastItemRect))
                {
                    if (point.y > lastItemRect.GetBottom())
                    {
                        wxTreeCtrl::Delete(_draggedId);
                        SelectItem(AppendItem(GetRootItem(), sourceItemName, sourceItemImage));
                        UpdateLocationActions(sourceItemName);
                        _needForUpdate = true;
                    }
                }
            }
        }
        return;
    }
    long destItemPos;
    wxTreeItemId parent(GetItemParent(destItemId));
    long dropOnType = GetItemType(destItemId);
    long openImage = GetItemImage(_draggedId, wxTreeItemIcon_Expanded);
    switch (_draggedType)
    {
    case DRAG_FOLDER:
        switch (dropOnType)
        {
        case DRAG_LOCATION:
            if (parent != GetRootItem()) break;
        case DRAG_FOLDER:
            _controls->SyncWithLocationsList();
            destItemPos = GetItemPos(parent, destItemId);
            wxTreeCtrl::Delete(_draggedId);
            destItemId = InsertItem(parent, destItemPos, sourceItemName, sourceItemImage, -1, new FolderItem());
            SelectItem(destItemId);
            SetItemImage(destItemId, openImage, wxTreeItemIcon_Expanded);
            UpdateFolderLocations(sourceItemName);
            _needForUpdate = true;
            break;
        }
        break;
    case DRAG_LOCATION:
        switch (dropOnType)
        {
        case DRAG_FOLDER:
            wxTreeCtrl::Delete(_draggedId);
            SelectItem(InsertItem(destItemId, -1, sourceItemName, sourceItemImage));
            UpdateLocationActions(sourceItemName);
            _needForUpdate = true;
            break;
        case DRAG_LOCATION:
            destItemPos = GetItemPos(parent, destItemId);
            wxTreeCtrl::Delete(_draggedId);
            SelectItem(InsertItem(parent, destItemPos, sourceItemName, sourceItemImage));
            UpdateLocationActions(sourceItemName);
            _needForUpdate = true;
            break;
        }
        break;
    case DRAG_ACTION:
        switch (dropOnType)
        {
        case DRAG_ACTION:
            if (parent == GetItemParent(_draggedId))
            {
                long locIndex = _controls->GetContainer()->FindLocationIndex(GetItemText(parent));
                _controls->MoveActionTo(locIndex, GetItemPos(parent, _draggedId), GetItemPos(parent, destItemId));
            }
            break;
        }
        break;
    }
}

void LocationsListBox::SetLocStatus(const wxString &name, bool isOpened)
{
    if (_controls->GetSettings()->GetShowLocsIcons())
    {
        wxTreeItemId itemId(GetLocByName(GetRootItem(), name));
        if (itemId.IsOk()) SetItemImage(itemId, isOpened ? ICON_ACTIVELOC : ICON_NOTACTIVELOC);
    }
}

void LocationsListBox::ApplyStatesImageList()
{
    if (_controls->GetSettings()->GetShowLocsIcons())
        SetImageList(&_statesImageList);
    else
        SetImageList(NULL);
}

wxTreeItemId LocationsListBox::AddFolder(const wxString &name)
{
    wxTreeItemId id;
    if (_controls->GetSettings()->GetShowLocsIcons())
    {
        id = AppendItem(GetRootItem(), name, ICON_FOLDER, -1, new FolderItem());
        SetItemImage(id, ICON_FOLDEROPENED, wxTreeItemIcon_Expanded);
    }
    else
        id = AppendItem(GetRootItem(), name, -1, -1, new FolderItem());
    _needForUpdate = true;
    return id;
}

long LocationsListBox::GetItemType(const wxTreeItemId &id)
{
    wxTreeItemId parentId = GetItemParent(id);
    if (parentId == GetRootItem()) // location or folder
    {
        if (IsFolderItem(id))
            return DRAG_FOLDER;
        else
            return DRAG_LOCATION;
    }
    else // location or action
    {
        if (IsFolderItem(parentId))
            return DRAG_LOCATION;
        else
            return DRAG_ACTION;
    }
}

void LocationsListBox::UpdateFolderLocations(const wxString &name)
{
    wxTreeItemId parent(GetFolderByName(name));
    if (!parent.IsOk()) return;
    DeleteChildren(parent);
    DataContainer *container = _controls->GetContainer();
    int folderIndex = container->FindFolderIndex(name);
    size_t locsCount = container->GetLocationsCount();
    for (size_t i = 0; i < locsCount; ++i)
    {
        if (container->GetLocFolder(i) == folderIndex)
            AppendLocation(parent, i);
    }
    _controls->ShowOpenedLocationsIcons();
}

long LocationsListBox::GetItemPos(const wxTreeItemId &parent, const wxTreeItemId &id)
{
    long pos = 0;
    wxTreeItemIdValue cookie;
    wxTreeItemId idCur(GetFirstChild(parent, cookie));
    while (idCur.IsOk())
    {
        if (idCur == id) return pos;
        ++pos;
        idCur = GetNextChild(parent, cookie);
    }
    return -1;
}

void LocationsListBox::SetLocName(const wxString &name, const wxString &newName)
{
    wxTreeItemId id(GetLocByName(GetRootItem(), name));
    if (id.IsOk()) SetItemText(id, newName);
}

void LocationsListBox::SetFolderName(const wxString &name, const wxString &newName)
{
    wxTreeItemId id(GetFolderByName(name));
    if (id.IsOk()) SetItemText(id, newName);
}

bool LocationsListBox::UpdateDataContainer()
{
    DataContainer *container = _controls->GetContainer();
    size_t locsCount = container->GetLocationsCount();
    LocationIndexTable locIndexes;
    for (size_t i = 0; i < locsCount; ++i)
        locIndexes[container->GetLocationName(i).Upper()] = i;
    wxArrayInt locsOrder;
    long folderPos = -1, pos = -1;
    UpdateDataContainer(GetRootItem(), -1, locIndexes, locsOrder, &folderPos, &pos);
    _needForUpdate = false;
    return container->ArrangeLocations(locsOrder);
}

void LocationsListBox::UpdateDataContainer(const wxTreeItemId &parent, long folder,
    const LocationIndexTable &locIndexes, wxArrayInt &locsOrder, long *folderPos, long *pos)
{
    DataContainer *container = _controls->GetContainer();
    wxTreeItemIdValue cookie;
    wxTreeItemId idCur(GetFirstChild(parent, cookie));
    while (idCur.IsOk())
    {
        ++(*pos);
        if (IsFolderItem(idCur))
        {
            ++(*folderPos);
            long curInd = container->FindFolderIndex(GetItemText(idCur));
            container->SetFolderPos(curInd, *pos);
            container->MoveFolder(curInd, *folderPos);
            UpdateDataContainer(idCur, *folderPos, locIndexes, locsOrder, folderPos, pos);
        }
        else
        {
            LocationIndexTable::const_iterator it = locIndexes.find(GetItemText(idCur).Upper());
            if (it != locIndexes.end())
            {
                container->SetLocFolder(it->second, folder);
                locsOrder.Add(it->second);
            }
        }
        idCur = GetNextChild(parent, cookie);
    }
}

void LocationsListBox::DeleteFolder( const wxString &name)
{
    wxTreeItemId id(GetFolderByName(name));
    if (id.IsOk())
    {
        wxTreeCtrl::Delete(id);
        _needForUpdate = true;
    }
}

bool LocationsListBox::IsFolderItem( const wxTreeItemId &id)
{
    FolderItem *data = dynamic_cast<FolderItem *>(GetItemData(id));
    return (data != NULL);
}

void LocationsListBox::OnMouseMove(wxMouseEvent &event)
{
    event.Skip();

    if (!_mainFrame->IsActive() && !HasFocus())
        return;

    if (!_controls->GetSettings()->GetShowShortLocsDescs())
        return;

    int flags;
    wxPoint mousePos = event.GetPosition();
    if (_prevMousePos != mousePos)
    {
        bool hideTip = true;
        _prevMousePos = mousePos;
        wxTreeItemId id(HitTest(mousePos, flags));
        if (IsItemOk(id, flags))
        {
            if (GetItemType(id) != DRAG_FOLDER)
            {
                switch (GetItemType(id))
                {
                case DRAG_ACTION:
                    if (GetItemText(id) != _tip->GetActName())
                    {
                        _tip->HideTip();
                        _tip->SetLocName(GetItemText(GetItemParent(id)));
                        _tip->SetActName(GetItemText(id));
                        _showTimer.Start(300, true);
                    }
                    break;
                case DRAG_LOCATION:
                    if (GetItemText(id) != _tip->GetLocName() || !_tip->GetActName().IsEmpty())
                    {
                        _tip->HideTip();
                        _tip->SetLocName(GetItemText(id));
                        _showTimer.Start(300, true);
                    }
                    break;
                }
                hideTip = false;
            }
        }
        if (hideTip)
        {
            if (_showTimer.IsRunning())
                _showTimer.Stop();
            _tip->HideTip();
        }
    }
}

void LocationsListBox::OnLeaveWindow(wxMouseEvent &event)
{
    event.Skip();

    if (!_mainFrame->IsActive() && !HasFocus())
        return;

    if (!_controls->GetSettings()->GetShowShortLocsDescs())
        return;

    if (_showTimer.IsRunning())
        _showTimer.Stop();
    _tip->HideTip();
}

void LocationsListBox::OnTimer(wxTimerEvent &event)
{
    _tip->MoveTip(ClientToScreen(_prevMousePos));
}

void LocationsListBox::OnKeyDown(wxKeyEvent &event)
{
    if (!_controls->ExecuteHotkey(event.GetKeyCode(), event.GetModifiers()))
        event.Skip();
}
