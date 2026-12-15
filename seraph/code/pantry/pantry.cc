#include <pantry/pantry.hh>
#include <pantry/shelf.hh>

bool pantry::open() {
    if (!ConsumableManager::klass()) return false;

    il2cpp::method* arrival = ConsumableManager::PurchasedConsumablesDownloaded();
    if (!arrival) { return true; }

    ConsumableManager* manager = ConsumableManager::get_Instance();
    if (!manager) return false;

    List<UnlockedConsumable*>* owned = manager->get_PurchasedNonTransferableConsumables();
    if (!owned) return false;

    ConsumableCollectionRuntimeConfig* config = ConsumableCollectionRuntimeConfig::get_Config();
    if (!config) { return true; }

    il2cpp::method* refused = SpawnerConsumableTool::UseRefused();
    if (refused) refused->body = reinterpret_cast<void*>(static_cast<SpawnerConsumableTool::UseRefusedBody>(detail::on_refused));

    List<UnlockedConsumable*>* shelf = owned->MakeEmpty();
    detail::stock(shelf, config);
    il2cpp::run(arrival, manager, shelf);

    return true;
}
