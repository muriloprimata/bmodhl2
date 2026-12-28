#include "cbase.h"
#include "bmod_spawn_catalog.h"

void CBModSpawnCatalog::Initialize()
{
    m_Items.Purge();
    BModSpawnItem items[] =
    {
        { "Wooden Crate", "Construction", "models/props_junk/wood_crate001a.mdl" },
        { "Metal Barrel", "Construction", "models/props_c17/oildrum001.mdl" },
        { "Concrete Barrier", "Construction", "models/props_c17/concrete_barrier001a.mdl" },
        { "Chair", "Furniture", "models/props_c17/furniturechair001a.mdl" }
    };
    for (int i = 0; i < ARRAYSIZE(items); i++)
        m_Items.AddToTail(items[i]);
}

int CBModSpawnCatalog::Count() const
{
    return m_Items.Count();
}

const BModSpawnItem* CBModSpawnCatalog::Get(int index) const
{
    if (index < 0 || index >= m_Items.Count())
        return NULL;
    return &m_Items[index];
}
