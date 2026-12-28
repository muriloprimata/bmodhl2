#pragma once
#include <vgui_controls/EditablePanel.h>
#include <vgui_controls/Button.h>
#include <vgui_controls/Label.h>
#include <vgui_controls/TextEntry.h>
#include "bmod_spawn_catalog.h"

class CBModSpawnMenu : public vgui::EditablePanel
{
    DECLARE_CLASS_SIMPLE(CBModSpawnMenu, vgui::EditablePanel);
public:
    CBModSpawnMenu(vgui::Panel* parent);
    void Open();
    void Close();
    void PerformLayout();
    void OnCommand(const char* command);
    void OnTextChanged(KeyValues* data);
private:
    void RefreshItems();
    void SelectCategory(const char* category);
    void SpawnSelected(int index);
    vgui::Label* m_Title;
    vgui::Label* m_Details;
    vgui::TextEntry* m_Search;
    vgui::Button* m_Categories[10];
    vgui::Button* m_Items[24];
    int m_VisibleItems[24];
    int m_SelectedItem;
    char m_CurrentCategory[64];
    char m_SearchText[128];
    CBModSpawnCatalog m_Catalog;
};
