#pragma once
#include "tier1/utlvector.h"

struct BModSpawnItem
{
    const char* name;
    const char* category;
    const char* model;
};

class CBModSpawnCatalog
{
public:
    void Initialize();
    int Count() const;
    const BModSpawnItem* Get(int index) const;
private:
    CUtlVector<BModSpawnItem> m_Items;
};
