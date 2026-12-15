#pragma once
#include <cstdint>
#include <il2cpp/il2cpp.hh>
#include <il2cpp/shape.hh>

// build: 20230526 (steam, unity 2020.3.33, il2cpp metadata 27)

#pragma region collections

struct IReadOnlyCollection : il2cpp::object { // System.Collections.Generic.IReadOnlyCollection<T>
	std::int32_t get_Count() {
		return il2cpp::unbox<std::int32_t>(il2cpp::run(il2cpp::find_method(kind, "get_Count", 0), this)); // int get_Count() 
	}
};

template <typename entry>
struct Array : il2cpp::object { // T[]
	entry* begin() {
		return reinterpret_cast<entry*>(reinterpret_cast<char*>(this) + il2cpp::call<std::uint32_t>("il2cpp_array_object_header_size"));
	}

	entry* end() {
		return begin() + il2cpp::call<std::uint32_t>("il2cpp_array_length", this);
	}
};

template <typename entry>
struct List : IReadOnlyCollection { // System.Collections.Generic.List<T>
	struct Cursor {
		List* list;
		std::int32_t index;

		entry operator*() {
			return list->get_Item(index);
		}

		void operator++() {
			++index;
		}

		bool operator!=(const Cursor& other) const {
			return index != other.index;
		}
	};

	Cursor begin() {
		return { this, 0 };
	}

	Cursor end() {
		return { this, get_Count() };
	}

	entry get_Item(std::int32_t index) { // T List<T>::get_Item(int index), structs come back boxed
		return static_cast<entry>(il2cpp::run(il2cpp::find_method(kind, "get_Item", 1), this, &index));
	}

	List* MakeEmpty() { // new List<T>() 
		return il2cpp::make<List>(kind);
	}

	entry AddNew() { // void List<T>::Add(T item)
		il2cpp::method* add = il2cpp::find_method(kind, "Add", 1);
		entry item = static_cast<entry>(il2cpp::make(il2cpp::parameter_type(add)));
		il2cpp::run(add, this, item);

		return item;
	}
};

#pragma endregion

#pragma region clothing

struct AvatarItemData : il2cpp::object { // RecRoom.Avatars.Data.Shared.AvatarItemData
	il2cpp::string*& Name() {
		return il2cpp::field<il2cpp::string*>(this, "Name"); // 0x10
	}
};

struct AvatarItemVisualData : il2cpp::object { // RecRoom.Avatars.Data.Shared.AvatarItemVisualData
	il2cpp::string*& _cachedRecNetString() {
		return il2cpp::field<il2cpp::string*>(this, "_cachedRecNetString"); // 0x38
	}

	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Avatars.Data.Shared", "AvatarItemVisualData");
	}

	il2cpp::string* GetRecNetString() {
		static const std::vector<il2cpp::method*> builders = il2cpp::shape::builders(klass(), "System.String");
		for (il2cpp::method* builder : builders) il2cpp::run(builder, this); // string AvatarItemVisualData::KLLAMMBEBCA() fills _cachedRecNetString

		return _cachedRecNetString();
	}
};

struct AvatarItem : il2cpp::object { // RecRoom.Avatars.Data.Runtime.AvatarItem (struct)
	AvatarItemData*& _avatarItemData() {
		return il2cpp::field<AvatarItemData*>(this, "_avatarItemData"); // 0x0
	}

	AvatarItemVisualData*& _avatarItemVisualData() {
		return il2cpp::field<AvatarItemVisualData*>(this, "_avatarItemVisualData"); // 0x8
	}
};

struct UnlockedAvatarItem : il2cpp::object { // IJAGCJNCGHF.EHGEGDDHOHC
	il2cpp::string*& AvatarItemDesc() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 0); // 0x18 <MMIKIJPCEFG>
	}

	il2cpp::string*& FriendlyName() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 1); // 0x20 <KAPCHBLLCNO>
	}
};

struct AvatarItemWardrobeRuntimeConfig : il2cpp::object { // RecRoom.Avatars.Data.Runtime.AvatarItemWardrobeRuntimeConfig
	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Avatars.Data.Runtime", "AvatarItemWardrobeRuntimeConfig");
	}

	static AvatarItemWardrobeRuntimeConfig* get_Config() {
		return il2cpp::run<AvatarItemWardrobeRuntimeConfig>(il2cpp::find_method(klass(), "get_Config", 0), nullptr); // static AvatarItemWardrobeRuntimeConfig* get_Config() 
	}

	List<AvatarItem*>* get_AllPossibleCombinations() {
		return il2cpp::run<List<AvatarItem*>>(il2cpp::find_method(kind, "get_AllPossibleCombinations", 0), this); // IReadOnlyList<AvatarItem>* get_AllPossibleCombinations() 
	}
};

struct OutfitManager : il2cpp::object { // RecRoom.Avatars.Outfit.OutfitManager
	using ItemsDownloadedBody = void (*)(OutfitManager* manager, List<UnlockedAvatarItem*>* items, il2cpp::method* method);

	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Avatars.Outfit", "OutfitManager");
	}

	static OutfitManager* get_Instance() {
		return il2cpp::run<OutfitManager>(il2cpp::find_method(klass(), "get_Instance", 0), nullptr);  // static OutfitManager* get_Instance() 
	}

	static std::vector<il2cpp::method*> ItemsDownloaded() {
		return il2cpp::shape::receivers(klass(), il2cpp::find_method(klass(), "DownloadLockedAvatarItemDetailsByDesc", 1)); // void OutfitManager::FFECGGDNMCH(List<IJAGCJNCGHF.EHGEGDDHOHC*>* items), BDFOAHFMNEG for the default items 
	}

	IReadOnlyCollection* get_UnlockedAvatarItems() {
		return il2cpp::run<IReadOnlyCollection>(il2cpp::find_method(kind, "get_UnlockedAvatarItems", 0), this); // IReadOnlyCollection<string>* get_UnlockedAvatarItems() 
	}

	void DownloadUnlockedAvatarItems() {
		il2cpp::run(il2cpp::find_method(kind, "DownloadUnlockedAvatarItems", 0), this); // EILHPPDHBHH* DownloadUnlockedAvatarItems() 
	}
};

#pragma endregion

#pragma region skins

struct SkinData : il2cpp::object { // RecRoom.Core.Equipment.SkinData
	il2cpp::string*& skinAssetName() {
		return il2cpp::field<il2cpp::string*>(this, "skinAssetName"); // 0x10
	}

	il2cpp::string*& skinGuid() {
		return il2cpp::field<il2cpp::string*>(this, "skinGuid"); // 0x18
	}
};

struct EquipmentData : il2cpp::object { // RecRoom.Core.Equipment.EquipmentData
	il2cpp::string*& prefabName() {
		return il2cpp::field<il2cpp::string*>(this, "prefabName"); // 0x10
	}
};

struct EquipmentSkinMappingData : il2cpp::object { // RecRoom.Core.Equipment.EquipmentSkinMappingData
	EquipmentData*& equipment() {
		return il2cpp::field<EquipmentData*>(this, "equipment"); // 0x10
	}

	List<SkinData*>*& skins() {
		return il2cpp::field<List<SkinData*>*>(this, "skins"); // 0x18
	}
};

struct UnlockedEquipment : il2cpp::object { // JEABPICAKCN
	il2cpp::string*& PrefabName() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 0); // 0x10 <ECBEOGCFMLN>
	}

	il2cpp::string*& ModificationGuid() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 1); // 0x18 <JALMLPNBGCP>
	}

	il2cpp::string*& FriendlyName() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 2); // 0x20 <KAPCHBLLCNO>
	}

	il2cpp::string*& Tooltip() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 3); // 0x28 <BMDLPGPMAIN>
	}
};

struct EquipmentWardrobeRuntimeConfig : il2cpp::object { // RecRoom.Core.Equipment.EquipmentWardrobeRuntimeConfig
	List<EquipmentSkinMappingData*>*& toolSkinMaps() {
		return il2cpp::field<List<EquipmentSkinMappingData*>*>(this, "toolSkinMaps"); // 0x28
	}

	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Core.Equipment", "EquipmentWardrobeRuntimeConfig");
	}

	static EquipmentWardrobeRuntimeConfig* get_Config() {
		return il2cpp::run<EquipmentWardrobeRuntimeConfig>(il2cpp::shape::only(il2cpp::shape::loaders("Assembly-CSharp", klass())), nullptr); // static EquipmentWardrobeRuntimeConfig* PDPPBBKNJNK::LCNANBCDGMM() 
	}
};

struct EquipmentManager : il2cpp::object { // EquipmentManager
	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "", "EquipmentManager");
	}

	static EquipmentManager* get_Instance() {
		return il2cpp::run<EquipmentManager>(il2cpp::find_method(klass(), "get_Instance", 0), nullptr); // static EquipmentManager* get_Instance() 
	}

	static il2cpp::method* UnlockedEquipmentsDownloaded() {
		return il2cpp::shape::only(il2cpp::shape::receivers(klass(), il2cpp::find_method(klass(), "get_UnlockedEquipments", 0))); // void EquipmentManager::OODIJPOPIII(List<JEABPICAKCN*>* equipments) 
	}

	List<UnlockedEquipment*>* get_UnlockedEquipments() {
		return il2cpp::run<List<UnlockedEquipment*>>(il2cpp::find_method(kind, "get_UnlockedEquipments", 0), this); // List<JEABPICAKCN*>* get_UnlockedEquipments() 
	}
};

#pragma endregion

#pragma region consumables

struct ConsumableInfo : il2cpp::object { // RecRoom.Consumable.ConsumableInfo
	il2cpp::string*& ConsumableItemDesc() {
		return il2cpp::field<il2cpp::string*>(this, "ConsumableItemDesc"); // 0x18
	}

	std::int32_t& LimitCount() {
		return il2cpp::field<std::int32_t>(this, "LimitCount"); // 0x30
	}
};

struct UnlockedConsumable : il2cpp::object { // MBOIBLEIAOP
	std::int64_t& Id() {
		return il2cpp::shape::field<std::int64_t>(this, "System.Int64", 0); // 0x10 <PFHCDIOKFAK>
	}

	il2cpp::string*& ConsumableItemDesc() {
		return il2cpp::shape::field<il2cpp::string*>(this, "System.String", 0); // 0x18 <HDFDILAONLA>
	}

	std::int32_t& Count() {
		return il2cpp::shape::field<std::int32_t>(this, "System.Int32", 0); // 0x20 <KAJLGDGPBEJ>
	}

	std::int32_t& InitialCount() {
		return il2cpp::shape::field<std::int32_t>(this, "System.Int32", 1); // 0x24 <BHMGOFHFPFG>
	}
};

struct ConsumableCollectionRuntimeConfig : il2cpp::object { // RecRoom.Consumable.ConsumableCollectionRuntimeConfig
	Array<ConsumableInfo*>*& GenericConsumables() {
		return il2cpp::field<Array<ConsumableInfo*>*>(this, "GenericConsumables"); // 0x28
	}

	Array<ConsumableInfo*>*& HairDyeConsumables() {
		return il2cpp::field<Array<ConsumableInfo*>*>(this, "HairDyeConsumables"); // 0x30
	}

	Array<ConsumableInfo*>*& HeadPotionConsumables() {
		return il2cpp::field<Array<ConsumableInfo*>*>(this, "HeadPotionConsumables"); // 0x40
	}

	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Consumable", "ConsumableCollectionRuntimeConfig");
	}

	static ConsumableCollectionRuntimeConfig* get_Config() { // static ConsumableCollectionRuntimeConfig* DHHIPDOCPAF::LCNANBCDGMM() 
		return il2cpp::run<ConsumableCollectionRuntimeConfig>(il2cpp::shape::only(il2cpp::shape::loaders("Assembly-CSharp", klass())), nullptr);
	}
};

struct ConsumableManager : il2cpp::object { // RecRoom.Consumable.ConsumableManager
	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Consumable", "ConsumableManager");
	}

	static ConsumableManager* get_Instance() {
		return il2cpp::run<ConsumableManager>(il2cpp::find_method(klass(), "get_Instance", 0), nullptr);  // static ConsumableManager* get_Instance() 
	}

	static il2cpp::method* PurchasedConsumablesDownloaded() {
		return il2cpp::shape::only(il2cpp::shape::receivers(klass(), il2cpp::find_method(klass(), "get_PurchasedNonTransferableConsumables", 0))); // void ConsumableManager::OEHLPNBFMHC(List<MBOIBLEIAOP*>* consumables) 
	}

	List<UnlockedConsumable*>* get_PurchasedNonTransferableConsumables() {
		return il2cpp::run<List<UnlockedConsumable*>>(il2cpp::find_method(kind, "get_PurchasedNonTransferableConsumables", 0), this);  // List<MBOIBLEIAOP*>* get_PurchasedNonTransferableConsumables() 
	}
};

struct SpawnerConsumableTool : il2cpp::object { // RecRoom.Consumable.SpawnerConsumableTool
	using UseRefusedBody = void (*)(il2cpp::object* closure, il2cpp::string* error, il2cpp::method* method);

	static il2cpp::type* klass() {
		return il2cpp::find_type("Assembly-CSharp", "RecRoom.Consumable", "SpawnerConsumableTool");
	}

	static il2cpp::method* UseRefused() {
		return il2cpp::shape::only(il2cpp::shape::nested_receivers(klass(), "error")); // void SpawnerConsumableTool.NOAAPFAPDGF::GJBDNFGEAIA(string error 
	}
};

#pragma endregion
