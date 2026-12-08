// Copyright (c) 2026 MadMike. MIT License (original addition).
// Included inside plugin.cpp's namespace after the authoritative Grail helpers.
namespace HintApi = MadMike::GrailRunewords;
struct HintSnapshot {
    std::string key, name, runes;
    int row{};
    bool stored{};
};

HintApi::Result __cdecl EnumerateRunewordHints(std::uint32_t baseCode, std::uint32_t sockets, HintApi::Visitor visitor, void* user) noexcept {
    if (!visitor || !baseCode || !sockets || sockets > 6) return HintApi::Result::InvalidArgument;
    if (GetCurrentThreadId() != UiThread.load()) return HintApi::Result::Unavailable;
    try {
        D2RL::PlayerHandle player{};
        if (!Inventory || Inventory->getLocalPlayer(Context, &player) != D2RL::Inventory::Result::Success || !player)
            return HintApi::Result::Unavailable;
        std::vector<HintSnapshot> snapshot;
        {
            std::lock_guard guard(Lock);
            // Stale storage from another character/session must never supply colors.
            if (!ListsReady || !StoreReady || StorePath.empty() || StoreOwner != player) return HintApi::Result::Unavailable;
            const auto code = CodeText(baseCode);
            const auto base = Bases.find(code);
            if (base == Bases.end() || base->second.quest || base->second.kind == 2) return HintApi::Result::Success;
            const auto has = [&](const std::vector<std::string>& list) {
                return std::any_of(list.begin(), list.end(), [&](const std::string& type) {
                    return std::find(base->second.types.begin(), base->second.types.end(), type) != base->second.types.end();
                });
            };
            if (has({"tpot"})) return HintApi::Result::Success;
            // One candidate per actual recipe row. Use the same preferred-kind and
            // fallback ordering as RunewordEntry, without rescanning the catalog per row.
            struct Pick { int preferred = -1, fallback = -1; };
            std::map<int, Pick> rows;
            for (int u = 0; u < UniqueCount(); ++u) {
                const auto& entry = Uniques[u];
                if (!entry.runeword || entry.lost || entry.row < 0 || entry.runes.size() != sockets
                    || !has(entry.types) || has(entry.excluded)) continue;
                auto& pick = rows[entry.row];
                if (pick.fallback < 0) pick.fallback = u;
                if (pick.preferred < 0 && RuleTakes(entry.rule, base->second)) pick.preferred = u;
            }
            snapshot.reserve(rows.size());
            for (const auto& [row, pick] : rows) {
                const int u = pick.preferred >= 0 ? pick.preferred : pick.fallback;
                const auto& entry = Uniques[u];
                HintSnapshot hint{entry.id, Tr(entry.name), {}, row};
                bool complete = true;
                for (const auto& runeCode : entry.runes) {
                    const auto rune = Bases.find(runeCode);
                    if (rune == Bases.end()) { complete = false; break; }
                    if (!hint.runes.empty()) hint.runes += " + ";
                    hint.runes += Tr(rune->second.name);
                }
                if (!complete) continue;
                // A ticked checkbox/ever-found entry is not a physically stored
                // runeword. RecordAt excludes withdrawn and Lost items records.
                const auto* record = RecordAt(u, false);
                hint.stored = Stored.count({u, false}) && !BaseTiles.count({u, false}) && record && !record->base;
                snapshot.push_back(std::move(hint));
            }
        }
        // Consumer callbacks execute outside the Grail lock against owned copies.
        for (const auto& hint : snapshot) {
            const HintApi::Entry entry{sizeof(HintApi::Entry), hint.stored ? HintApi::Stored : 0U,
                hint.row, 0, hint.key.c_str(), hint.name.c_str(), hint.runes.c_str()};
            if (!visitor(&entry, user)) break;
        }
        return HintApi::Result::Success;
    } catch (...) { return HintApi::Result::Failed; }
}

void PublishRunewordHints() {
    const D2RL::PluginCommunicationService* api{};
    if (Context->QueryService(&api) != D2RL::ServiceQueryResult::Success
        || !D2RL::HasPluginCommunicationServiceField(api, D2RL::PluginCommunicationServiceRequiredSize) || !api->publishService) {
        Context->LogWarn("Grail On: runeword hint service unavailable; the loader lacks plugin communication.");
        return;
    }
    static const HintApi::Service service{sizeof(HintApi::Service), HintApi::Version, EnumerateRunewordHints};
    const D2RL::PluginCommunication::PublishServiceRequest request{
        .structSize = D2RL::PluginCommunication::PublishServiceRequestSize,
        .name = HintApi::ServiceName, .serviceVersion = HintApi::Version,
        .tableSize = sizeof(service), .table = &service,
    };
    if (api->publishService(Context, &request) != D2RL::PluginCommunication::Result::Success)
        Context->LogWarn("Grail On: could not publish the read-only runeword hint service.");
}
