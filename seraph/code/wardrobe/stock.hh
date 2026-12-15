#pragma once
#include <unordered_map>
#include <sdk/sdk.h>

namespace wardrobe::detail {
    inline std::unordered_map<il2cpp::method*, OutfitManager::ItemsDownloadedBody> originals;

    inline void stock(List<UnlockedAvatarItem*>* owned) {
        AvatarItemWardrobeRuntimeConfig* config = AvatarItemWardrobeRuntimeConfig::get_Config();
        if (!config) { return; }

        List<AvatarItem*>* garments = config->get_AllPossibleCombinations();
        for (AvatarItem* garment : *garments) {
            if (!garment->_avatarItemData() || !garment->_avatarItemVisualData()) continue;

            UnlockedAvatarItem* unlocked = owned->AddNew();
            il2cpp::set(unlocked, &unlocked->AvatarItemDesc(), garment->_avatarItemVisualData()->GetRecNetString());
            il2cpp::set(unlocked, &unlocked->FriendlyName(), garment->_avatarItemData()->Name());
        }
    }

    inline void on_owned(OutfitManager* manager, List<UnlockedAvatarItem*>* owned, il2cpp::method* arrival) {
        if (owned) stock(owned);

        originals[arrival](manager, owned, arrival);
    }

    [[nodiscard]] inline bool has_owned_list(OutfitManager* manager) {
        IReadOnlyCollection* owned = manager ? manager->get_UnlockedAvatarItems() : nullptr;

        return owned && owned->get_Count() > 0;
    }
}
