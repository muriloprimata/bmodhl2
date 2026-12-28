#include "cbase.h"
#include "bmod_spawnmenu.h"
#include <vgui/ISurface.h>
#include <vgui_controls/Panel.h>

using namespace vgui;

static const char* CATEGORY_NAMES[] =
{
    "Construction", "Furniture", "Vehicles", "Industrial", "Containers",
    "Nature", "Characters", "Ragdolls", "HL2 Props", "BMod"
};

CBModSpawnMenu::CBModSpawnMenu(Panel* parent)
    : BaseClass(parent, "SpawnMenu")
{
    m_SelectedItem = -1;
    Q_strncpy(m_CurrentCategory, "Construction", sizeof(m_CurrentCategory));
    m_SearchText[0] = '\0';
    for (int i = 0; i < 24; i++) m_VisibleItems[i] = -1;
    m_Catalog.Initialize();
    m_Title = new Label(this, "SpawnTitle", "BMOD / SPAWN");
    m_Search = new TextEntry(this, "SpawnSearch");
    m_Search->SetText("Search props...");
    m_Search->AddActionSignalTarget(this);
    m_Details = new Label(this, "SpawnDetails", "Select an object");
    for (int i = 0; i < 10; i++)
    {
        m_Categories[i] = new Button(this, CATEGORY_NAMES[i], CATEGORY_NAMES[i], this, CATEGORY_NAMES[i]);
    }
    for (int i = 0; i < 24; i++)
    {
        char cmd[32];
        Q_snprintf(cmd, sizeof(cmd), "spawn_item_%d", i);
        m_Items[i] = new Button(this, "SpawnItem", "", this, cmd);
    }
    SetVisible(false);
    SetPaintBackgroundEnabled(true);
    RefreshItems();
}

void CBModSpawnMenu::Open()
{
    SetVisible(true);
    SetMouseInputEnabled(true);
    SetKeyBoardInputEnabled(true);
    RequestFocus();
}

void CBModSpawnMenu::Close()
{
    SetVisible(false);
    SetMouseInputEnabled(false);
    SetKeyBoardInputEnabled(false);
}

void CBModSpawnMenu::PerformLayout()
{
    BaseClass::PerformLayout();
    int w = GetWide();
    int h = GetTall();
    m_Title->SetBounds(20, 12, w - 40, 35);
    m_Search->SetBounds(20, 55, w - 40, 30);
    int categoryWidth = 145;
    for (int i = 0; i < 10; i++)
        m_Categories[i]->SetBounds(20, 100 + i * 35, categoryWidth, 29);
    int gridX = 185, gridY = 105, columns = 4, gap = 8;
    int availableWidth = w - gridX - 180;
    int itemWidth = (availableWidth - gap * (columns - 1)) / columns;
    int itemHeight = 65;
    for (int i = 0; i < 24; i++)
    {
        int col = i % columns, row = i / columns;
        m_Items[i]->SetBounds(gridX + col * (itemWidth + gap), gridY + row * (itemHeight + gap), itemWidth, itemHeight);
    }
    m_Details->SetBounds(w - 165, 100, 150, h - 120);
}

void CBModSpawnMenu::SelectCategory(const char* category)
{
    Q_strncpy(m_CurrentCategory, category, sizeof(m_CurrentCategory));
    m_SelectedItem = -1;
    RefreshItems();
}

void CBModSpawnMenu::RefreshItems()
{
    char search[128];
    m_Search->GetText(search, sizeof(search));
    Q_strncpy(m_SearchText, search, sizeof(m_SearchText));
    int visible = 0;
    for (int i = 0; i < m_Catalog.Count(); i++)
    {
        const BModSpawnItem* item = m_Catalog.Get(i);
        if (!item) continue;
        if (Q_stricmp(item->category, m_CurrentCategory)) continue;
        if (m_SearchText[0] && Q_stristr(item->name, m_SearchText) == NULL) continue;
        if (visible < 24)
        {
            m_VisibleItems[visible] = i;
            m_Items[visible]->SetText(item->name);
            m_Items[visible]->SetVisible(true);
            visible++;
        }
    }
    for (int i = visible; i < 24; i++)
    {
        m_Items[i]->SetVisible(false);
        m_VisibleItems[i] = -1;
    }
    if (visible == 0) m_Details->SetText("No objects found");
}

void CBModSpawnMenu::SpawnSelected(int index)
{
    const BModSpawnItem* item = m_Catalog.Get(index);
    if (!item) return;
    // TODO: chamar sistema real de spawn
}

void CBModSpawnMenu::OnCommand(const char* command)
{
    if (!command) return;
    for (int i = 0; i < 10; i++)
    {
        if (!Q_stricmp(command, CATEGORY_NAMES[i]))
        {
            SelectCategory(CATEGORY_NAMES[i]);
            return;
        }
    }
    if (!Q_stricmp(command, "close"))
    {
        Close();
        return;
    }
    if (!Q_strnicmp(command, "spawn_item_", 11))
    {
        int slot = Q_atoi(command + 11);
        if (slot >= 0 && slot < 24 && m_VisibleItems[slot] >= 0)
            SpawnSelected(m_VisibleItems[slot]);
    }
}

void CBModSpawnMenu::OnTextChanged(KeyValues* data)
{
    RefreshItems();
}
