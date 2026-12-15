#include <arsenal/arsenal.hh>
#include <arsenal/rack.hh>

bool arsenal::open() {
    if (!EquipmentManager::klass()) return false;

    il2cpp::method* arrival = EquipmentManager::UnlockedEquipmentsDownloaded();
    if (!arrival) { return true; }

    EquipmentManager* manager = EquipmentManager::get_Instance();
    if (!manager) return false;

    List<UnlockedEquipment*>* owned = manager->get_UnlockedEquipments();
    if (!owned || !owned->get_Count()) return false;

    EquipmentWardrobeRuntimeConfig* config = EquipmentWardrobeRuntimeConfig::get_Config();
    if (!config) { return true; }

    List<UnlockedEquipment*>* rack = owned->MakeEmpty();
    detail::stock(rack, config);
    il2cpp::run(arrival, manager, rack);

    return true;
}
