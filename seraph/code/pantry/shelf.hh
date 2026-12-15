#pragma once
#include <initializer_list>
#include <sdk/sdk.h>

namespace pantry::detail {
    inline constexpr std::int32_t packs = 100;

    inline void stock(List<UnlockedConsumable*>* shelf, ConsumableCollectionRuntimeConfig* config) {
        std::int64_t id = 0;

        for (Array<ConsumableInfo*>* group : { config->GenericConsumables(), config->HairDyeConsumables(), config->HeadPotionConsumables() }) {
            for (ConsumableInfo* consumable : *group) {
                UnlockedConsumable* unlocked = shelf->AddNew();
                unlocked->Id() = --id;
                unlocked->Count() = consumable->LimitCount() * packs;
                unlocked->InitialCount() = consumable->LimitCount();
                il2cpp::set(unlocked, &unlocked->ConsumableItemDesc(), consumable->ConsumableItemDesc());
            }
        }
    }

    inline void on_refused(il2cpp::object*, il2cpp::string*, il2cpp::method*) {}
}
