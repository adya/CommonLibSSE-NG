#include "RE/B/BGSCreatedObjectManager.h"

#include "RE/E/EnchantmentItem.h"

namespace RE
{
	BGSCreatedObjectManager* BGSCreatedObjectManager::GetSingleton()
	{
		static REL::Relocation<BGSCreatedObjectManager**> singleton{ RELOCATION_ID(514172, 400320) };
		return *singleton;
	}

	EnchantmentItem* BGSCreatedObjectManager::AddArmorEnchantment(BSTArray<Effect>& a_effects)
	{
		using func_t = decltype(&BGSCreatedObjectManager::AddArmorEnchantment);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35264, 36166) };
		return func(this, a_effects);
	}

	EnchantmentItem* BGSCreatedObjectManager::AddWeaponEnchantment(BSTArray<Effect>& a_effects)
	{
		using func_t = decltype(&BGSCreatedObjectManager::AddWeaponEnchantment);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35263, 36165) };
		return func(this, a_effects);
	}

	AlchemyItem* BGSCreatedObjectManager::AddPoison(BSTSmartPointer<AlchemyItem>& a_out, BSTArray<Effect>& a_effects)
	{
		using func_t = decltype(&BGSCreatedObjectManager::AddPoison);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35266, 36168) };
		return func(this, a_out, a_effects);
	}

	namespace
	{
		EnchantmentItem* AddNewEnchantment(BGSCreatedObjectManager& a_manager, BSTArray<BGSCreatedObjectManager::CreatedMagicItemData>& a_enchantments, BSTArray<Effect>& a_effects, bool a_isWeapon)
		{
			using func_t = EnchantmentItem* (*)(BSTArray<Effect>&, bool);
			static REL::Relocation<func_t> allocate{ REL::VariantID(35276, 36178, 0x5A7E20) };

			const BSSpinLockGuard guard(a_manager.lock);

			const auto enchantment = allocate(a_effects, a_isWeapon);
			if (enchantment) {
				BGSCreatedObjectManager::CreatedMagicItemData data{};
				data.magicItem = enchantment;
				data.refCount = 1;
				a_enchantments.push_back(data);
			}
			return enchantment;
		}
	}

	EnchantmentItem* BGSCreatedObjectManager::AddNewArmorEnchantment(BSTArray<Effect>& a_effects)
	{
		return AddNewEnchantment(*this, armorEnchantments, a_effects, false);
	}

	EnchantmentItem* BGSCreatedObjectManager::AddNewWeaponEnchantment(BSTArray<Effect>& a_effects)
	{
		return AddNewEnchantment(*this, weaponEnchantments, a_effects, true);
	}

	void BGSCreatedObjectManager::DestroyEnchantment(EnchantmentItem* a_enchantment, bool a_isWeapon)
	{
		using func_t = decltype(&BGSCreatedObjectManager::DestroyEnchantment);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35267, 36169) };
		func(this, a_enchantment, a_isWeapon);
	}

	void BGSCreatedObjectManager::AddPotion(BSTSmartPointer<
												AlchemyItem,
												BSTCreatedObjectSmartPointerPolicy>& a_created,
		BSTArray<Effect>&                                                            a_effects)
	{
		using func_t = decltype(&BGSCreatedObjectManager::AddPotion);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35265, 36167) };
		func(this, a_created, a_effects);
	}

	void BGSCreatedObjectManager::DecrementRef(AlchemyItem* a_alchItem)
	{
		using func_t = decltype(&BGSCreatedObjectManager::DecrementRef);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35269, 36171) };
		func(this, a_alchItem);
	}

	void BGSCreatedObjectManager::IncrementRef(AlchemyItem* a_alchItem)
	{
		using func_t = decltype(&BGSCreatedObjectManager::IncrementRef);
		static REL::Relocation<func_t> func{ RELOCATION_ID(35268, 36170) };
		func(this, a_alchItem);
	}

	bool BGSCreatedObjectManager::IncrementEnchantmentRef(EnchantmentItem* a_enchantment, bool a_isWeapon)
	{
		const BSSpinLockGuard guard(lock);

		for (auto& data : a_isWeapon ? weaponEnchantments : armorEnchantments) {
			if (data.magicItem == a_enchantment) {
				data.refCount = data.refCount + 1;
				return true;
			}
		}
		return false;
	}
}
