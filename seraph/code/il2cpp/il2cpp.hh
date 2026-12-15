#pragma once
#include <Windows.h>
#include <cstdint>
#include <cstring>
#include <type_traits>

namespace il2cpp {
#pragma region handles

    struct type;

    struct object {
        type* kind;
        void* monitor;
    };

    struct method {
        void* body = nullptr;
    };

#pragma endregion

#pragma region lookup

    template <typename returned, typename... arguments>
    returned call(const char* name, arguments... values) {
        const FARPROC address = GetProcAddress(GetModuleHandleW(L"GameAssembly.dll"), name);
        if (!address) {
            if constexpr (!std::is_void_v<returned>) return returned{};
            else return;
        }

        return reinterpret_cast<returned (*)(arguments...)>(address)(values...);
    }

    [[nodiscard]] inline type* find_type(const char* assembly, const char* space, const char* name) {
        void* opened = call<void*>("il2cpp_domain_assembly_open", call<void*>("il2cpp_domain_get"), assembly);

        return opened ? call<type*>("il2cpp_class_from_name", call<void*>("il2cpp_assembly_get_image", opened), space, name) : nullptr;
    }

    [[nodiscard]] inline type* parameter_type(method* target) {
        return call<type*>("il2cpp_class_from_type", call<void*>("il2cpp_method_get_param", target, 0u));
    }

    [[nodiscard]] inline method* find_method(type* owner, const char* name, int parameters) {
        return owner ? call<method*>("il2cpp_class_get_method_from_name", owner, name, parameters) : nullptr;
    }

#pragma endregion

#pragma region objects

    struct string : object {
        std::int32_t length() {
            return call<std::int32_t>("il2cpp_string_length", this);
        }
    };

    template <typename value>
    [[nodiscard]] value& at(object* instance, void* field) {
        static value missing{};
        if (!field) return missing = value{};

        return *reinterpret_cast<value*>(reinterpret_cast<char*>(instance) + call<std::size_t>("il2cpp_field_get_offset", field));
    }

    template <typename value>
    [[nodiscard]] value& field(object* instance, const char* name) {
        return at<value>(instance, call<void*>("il2cpp_class_get_field_from_name", instance->kind, name));
    }

    template <typename made = object>
    [[nodiscard]] made* make(type* blueprint) {
        object* instance = call<object*>("il2cpp_object_new", blueprint);
        call<void>("il2cpp_runtime_object_init", instance);

        return static_cast<made*>(instance);
    }

    [[nodiscard]] inline string* text(const char* words) {
        return call<string*>("il2cpp_string_new", words);
    }

    template <typename held>
    void set(object* owner, held** field, held* value) {
        call<void>("il2cpp_gc_wbarrier_set_field", owner, field, value);
    }

    template <typename returned = object>
    returned* run(method* target, object* instance, void* argument = nullptr) {
        if (!target) return nullptr;

        object* exception = nullptr;
        void* arguments[] = { argument };

        return static_cast<returned*>(call<object*>("il2cpp_runtime_invoke", target, instance, arguments, &exception));
    }

    template <typename value>
    [[nodiscard]] value unbox(object* boxed) {
        return boxed ? *call<value*>("il2cpp_object_unbox", boxed) : value{};
    }

#pragma endregion
}
