#pragma once
#include "viewer_state.hpp"
#include <array>
#include <string>
#include <string_view>

namespace undorts::viewer::cab_keys {
enum Action { horn, whistle, left, right, sand, vigilance, count };
inline constexpr const char* names[] = {"Тифон", "Свисток", "Левый буферный фонарь", "Правый буферный фонарь", "Песок", "Рукоятка бдительности"};
inline constexpr const char* ids[] = {"horn","whistle","left","right","sand","vigilance"};
struct Setting { std::string key; bool remote = false; };
inline std::string prefix(int i) { return std::string("cab_bind_") + ids[i]; }
struct Profile {
    bool all = remembered("cab_remote_all") == "1";
    std::array<Setting, count> actions{};
    Profile() {
        for (int i = 0; i < count; ++i) {
            actions[i].key = remembered(prefix(i)).value_or("");
            actions[i].remote = remembered(prefix(i) + "_remote") == "1";
        }
    }
    bool used(std::string_view key) const {
        for (const auto& a : actions) if (a.key == key) return true;
        return false;
    }
};
inline Profile& profile() { static Profile p; return p; }

// Cab IDs differ across rolling stock. Match the UTF-8 labels, including
// the short БФ labels on the ЭП20. Leave unknown switches untouched.
inline Action identify(std::string_view hint) {
    while (!hint.empty() && hint.back() == ' ') hint.remove_suffix(1);
    while (!hint.empty() && hint.front() == ' ') hint.remove_prefix(1);
    const auto has = [&](std::string_view s) { return hint.find(s) != hint.npos; };
    if (has("ифон") || has("ТИФОН") || hint == "Horn") return horn;
    if (has("висток") || has("СВИСТОК") || hint == "Whistle") return whistle;
    if (has("уферн") || has("БУФЕРН") || has("БФ") || has("бф")) {
        if (has("лев") || has("Лев") || has("ЛЕВ")) return left;
        if (has("прав") || has("Прав") || has("ПРАВ")) return right;
    }
    if (hint == "Песок" || hint == "Песочница" || hint == "Sand") return sand;
    if (hint == "РБ" || hint == "Рукоятка бдительности" || hint == "Бдительность" ||
        hint == "Кнопка бдительности" || hint == "Бдительность АЛСН") return vigilance;
    return count;
}
} // namespace undorts::viewer::cab_keys
