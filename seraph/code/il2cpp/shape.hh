#pragma once
#include <string>
#include <vector>
#include <il2cpp/il2cpp.hh>

namespace il2cpp::shape {
#pragma region signature

    inline constexpr unsigned is_static = 0x10;
    inline constexpr unsigned is_accessor = 0x800;

    [[nodiscard]] inline std::vector<method*> methods_of(type* owner) {
        std::vector<method*> methods;
        void* cursor = nullptr;
        while (method* current = call<method*>("il2cpp_class_get_methods", owner, &cursor)) methods.push_back(current);

        return methods;
    }

    [[nodiscard]] inline std::string name_of(void* signature) {
        char* words = call<char*>("il2cpp_type_get_name", signature);
        const std::string name = words;
        call<void>("il2cpp_free", words);

        return name;
    }

    [[nodiscard]] inline void* returned(method* target) {
        return call<void*>("il2cpp_method_get_return_type", target);
    }

    [[nodiscard]] inline bool takes(method* target, unsigned parameters) {
        return call<unsigned>("il2cpp_method_get_param_count", target) == parameters;
    }

    [[nodiscard]] inline bool has(method* target, unsigned flag) {
        return call<unsigned>("il2cpp_method_get_flags", target, nullptr) & flag;
    }

#pragma endregion

#pragma region search

    [[nodiscard]] inline method* only(const std::vector<method*>& matches) {
        return matches.size() == 1 ? matches.front() : nullptr;
    }

    [[nodiscard]] inline std::vector<method*> receivers(type* owner, method* source) {
        if (!source) return {};

        const std::string delivered = name_of(returned(source));
        std::vector<method*> matches;

        for (method* current : methods_of(owner)) {
            if (!takes(current, 1) || has(current, is_accessor) || name_of(returned(current)) != "System.Void") continue;

            const std::string received = name_of(call<void*>("il2cpp_method_get_param", current, 0u));
            if (received.find("List<") != std::string::npos && delivered.find(received) != std::string::npos) matches.push_back(current);
        }

        return matches;
    }

    [[nodiscard]] inline std::vector<method*> builders(type* owner, const char* built) {
        std::vector<method*> matches;
        for (method* current : methods_of(owner))
            if (takes(current, 0) && !has(current, is_accessor | is_static) && name_of(returned(current)) == built) matches.push_back(current);

        return matches;
    }

    [[nodiscard]] inline std::vector<method*> loaders(const char* assembly, type* loaded) {
        if (!loaded) return {};

        void* image = call<void*>("il2cpp_assembly_get_image", call<void*>("il2cpp_domain_assembly_open", call<void*>("il2cpp_domain_get"), assembly));
        void* wanted = call<void*>("il2cpp_class_get_type", loaded);
        std::vector<method*> matches;

        for (std::size_t index = 0; index < call<std::size_t>("il2cpp_image_get_class_count", image); ++index)
            for (method* current : methods_of(call<type*>("il2cpp_image_get_class", image, index)))
                if (takes(current, 0) && has(current, is_static) && call<bool>("il2cpp_type_equals", returned(current), wanted)) matches.push_back(current);

        return matches;
    }

    [[nodiscard]] inline std::vector<method*> nested_receivers(type* owner, const char* parameter) {
        std::vector<method*> matches;
        void* cursor = nullptr;

        while (type* nested = call<type*>("il2cpp_class_get_nested_types", owner, &cursor))
            for (method* current : methods_of(nested))
                if (takes(current, 1) && !std::strcmp(call<const char*>("il2cpp_method_get_param_name", current, 0u), parameter)) matches.push_back(current);

        return matches;
    }

    template <typename value>
    [[nodiscard]] value& field(object* instance, const char* held, int position) {
        void* cursor = nullptr;
        while (void* current = call<void*>("il2cpp_class_get_fields", instance->kind, &cursor)) {
            if (call<unsigned>("il2cpp_field_get_flags", current) & is_static) continue;
            if (name_of(call<void*>("il2cpp_field_get_type", current)) == held && !position--) return at<value>(instance, current);
        }

        return at<value>(instance, nullptr);
    }

#pragma endregion
}
