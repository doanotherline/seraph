#pragma once
#include <sdk/sdk.h>

namespace arsenal::detail {
    inline void stock(List<UnlockedEquipment*>* rack, EquipmentWardrobeRuntimeConfig* config) {
        for (EquipmentSkinMappingData* tool : *config->toolSkinMaps()) {
            if (!tool->equipment()->prefabName()->length()) continue; // the rally buggy has an empty prefab name and it fucking freezes once u load it so keep ts

            for (SkinData* skin : *tool->skins()) {
                UnlockedEquipment* unlocked = rack->AddNew();
                il2cpp::set(unlocked, &unlocked->PrefabName(), tool->equipment()->prefabName());
                il2cpp::set(unlocked, &unlocked->ModificationGuid(), skin->skinGuid());
                il2cpp::set(unlocked, &unlocked->FriendlyName(), skin->skinAssetName());
                il2cpp::set(unlocked, &unlocked->Tooltip(), il2cpp::text(""));
            }
        }
    }
}
