#include <wardrobe/wardrobe.hh>
#include <wardrobe/stock.hh>

bool wardrobe::open() {
    if (!OutfitManager::klass()) return false;

    for (il2cpp::method* arrival : OutfitManager::ItemsDownloaded()) {
        detail::originals[arrival] = reinterpret_cast<OutfitManager::ItemsDownloadedBody>(arrival->body);
        arrival->body = reinterpret_cast<void*>(detail::on_owned);
    }

    OutfitManager* manager = OutfitManager::get_Instance();
    if (detail::has_owned_list(manager)) manager->DownloadUnlockedAvatarItems();

    return true;
}
