#include "Papyrus/Util/Script.h"

namespace SCRIPT
{
	struct detail
	{
		static bool check_script(const VM& a_vm, const RE::VMHandle a_handle, const RE::BSFixedString& a_scriptName)
		{
			auto& vm = const_cast<VM&>(a_vm);
			if (!a_scriptName.empty()) {
				RE::BSTSmartPointer<RE::BSScript::Object> object;
				return vm.FindBoundObject(a_handle, a_scriptName.c_str(), object) && static_cast<bool>(object);
			}
			const auto names = vm.GetAttachedScriptNames(a_handle);
			return std::ranges::any_of(names, [&](const auto& name) {
				return std::find(baseScripts.begin(), baseScripts.end(), name) == baseScripts.end();  // is not a base script
			});
		}

		static void get_all_scripts(const VM& a_vm, const RE::VMHandle a_handle, std::vector<RE::BSFixedString>& a_vec)
		{
			auto& vm = const_cast<VM&>(a_vm);
			for (auto& name : vm.GetAttachedScriptNames(a_handle)) {
				a_vec.push_back(std::move(name));
			}
		}
	};

	std::vector<RE::BSFixedString> get_all_scripts(const RE::TESForm* a_form)
	{
		std::vector<RE::BSFixedString> vec;

		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return vec;
		}

		const auto handle = policy->GetHandleForObject(a_form->GetFormType(), a_form);
		if (handle != policy->EmptyHandle()) {
			detail::get_all_scripts(*vm, handle, vec);
		}

		return vec;
	}

	std::vector<RE::BSFixedString> get_all_scripts(const RE::BGSBaseAlias* a_alias)
	{
		std::vector<RE::BSFixedString> vec;

		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return vec;
		}

		const auto handle = policy->GetHandleForObject(a_alias->GetVMTypeID(), a_alias);
		if (handle != policy->EmptyHandle()) {
			detail::get_all_scripts(*vm, handle, vec);
		}

		return vec;
	}

	std::vector<RE::BSFixedString> get_all_scripts(const RE::ActiveEffect* a_activeEffect)
	{
		std::vector<RE::BSFixedString> vec;

		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return vec;
		}

		const auto handle = policy->GetHandleForObject(RE::ActiveEffect::VMTYPEID, a_activeEffect);
		if (handle != policy->EmptyHandle()) {
			detail::get_all_scripts(*vm, handle, vec);
		}

		return vec;
	}

	bool is_script_attached(const RE::TESForm* a_form, const RE::BSFixedString& a_scriptName)
	{
		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return false;
		}

		const auto check_script = [&](const RE::TESForm* b_form) {
			const auto handle = policy->GetHandleForObject(b_form->GetFormType(), b_form);
			if (handle == policy->EmptyHandle()) {
				return false;
			}
			return detail::check_script(*vm, handle, a_scriptName);
		};

		auto result = check_script(a_form);
		if (!result) {
			const auto ref = a_form->As<RE::TESObjectREFR>();
			const auto base = ref ?
			                      ref->GetObjectReference() :
			                      nullptr;
			if (base) {
				result = check_script(base);
			}
		}

		return result;
	}

	bool is_script_attached(const RE::BGSBaseAlias* a_alias, const RE::BSFixedString& a_scriptName)
	{
		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return false;
		}

		const auto handle = policy->GetHandleForObject(a_alias->GetVMTypeID(), a_alias);
		if (handle == policy->EmptyHandle()) {
			return false;
		}

		return detail::check_script(*vm, handle, a_scriptName);
	}

	bool is_script_attached(const RE::ActiveEffect* a_activeEffect, const RE::BSFixedString& a_scriptName)
	{
		const auto vm = RE::BSScript::Internal::VirtualMachine::GetSingleton();
		const auto policy = vm ? vm->GetObjectHandlePolicy() : nullptr;

		if (!policy) {
			return false;
		}

		const auto handle = policy->GetHandleForObject(RE::ActiveEffect::VMTYPEID, a_activeEffect);
		if (handle == policy->EmptyHandle()) {
			return false;
		}

		return detail::check_script(*vm, handle, a_scriptName);
	}
}
