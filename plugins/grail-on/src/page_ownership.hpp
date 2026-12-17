// Copyright (c) 2026 MadMike. MIT License (original addition).
#pragma once
#include <D2RLPlugin/api.h>
#include <cstdint>

namespace GrailPage {
struct Scope {
    D2RL::PlayerHandle player{};
    int page{-1};
};
struct Area { int x{}, y{}; unsigned width{}, height{}; };
inline bool Verified(const Scope& scope, D2RL::PlayerHandle player) noexcept {
    return player && scope.player == player && scope.page >= 6 && scope.page <= 252;
}
// CustomPage is a container category, not proof of page ownership. Do this
// before translating coordinates or consulting records/fingerprints.
inline void Localize(D2RL::Items::ItemInfo& item, const Scope& scope,
                     D2RL::PlayerHandle player, const Area& area) noexcept {
    using C = D2RL::Items::ItemContainer;
    if (item.container != C::CustomPage) return;
    if (!Verified(scope, player) || item.inventoryPage != scope.page ||
        area.x < 0 || area.y < 0 || !area.width || !area.height ||
        area.width > 16 || area.height > 16) {
        item.container = C::Unknown;
        return;
    }
    const auto x = static_cast<std::int64_t>(item.x) - area.x;
    const auto y = static_cast<std::int64_t>(item.y) - area.y;
    if (x < 0 || y < 0 || x >= area.width || y >= area.height) {
        item.container = C::Unknown;
        return;
    }
    item.x = static_cast<int>(x);
    item.y = static_cast<int>(y);
}
} // namespace GrailPage
