#pragma once
#include <cstddef>
#include <cstdint>
#include <utility>
#include <vector>

// Read-only logical view of the item stream. Loader format 6 inserts one
// presence bit after flags+format, then 32 identity bytes for a custom-page
// item. Leave stored bytes intact; hide that prefix only from legacy parsers.
// Qualified against WriteItemFormatFlags / ReadItemFormatFlags in loader 1.4.1.
struct SavedItemBits {
    const std::vector<std::uint8_t>& bytes;
    std::size_t extra{}, total{};
    bool valid{};
    explicit SavedItemBits(const std::vector<std::uint8_t>& value) : bytes(value), total(value.size()*8) {
        if(total<32)return;
        const auto flags=raw(0,32);
        if(flags & 0x80000u) {
            if(total<40)return;
            const auto format=raw(32,8);
            if(format==6) {
                if(total<41)return;
                extra=raw(40,1)?257:1;
                if(total<40+extra)return;
                total-=extra;
            } else if(format!=5) return;
        }
        valid=true;
    }
    std::uint32_t raw(std::size_t at,unsigned count) const {
        std::uint32_t v{};
        for(unsigned k=0;k<count;++k)v|=((bytes[(at+k)>>3]>>((at+k)&7))&1u)<<k;
        return v;
    }
    std::uint32_t get(std::size_t at,int count) const {
        std::uint32_t v{};
        for(int k=0;k<count;++k) {
            const auto logical=at+static_cast<std::size_t>(k);
            const auto physical=logical+(logical>=40?extra:0);
            v|=((bytes[physical>>3]>>(physical&7))&1u)<<k;
        }
        return v;
    }
};

inline bool SavedLevel(std::uint32_t saved, std::uint32_t itemLevel) { return saved == (itemLevel & 0x7F) || (itemLevel > 99 && saved == 99); }
inline std::uint32_t FingerprintInBytes(const std::vector<std::uint8_t>& bytes, std::uint32_t itemLevel, std::uint32_t quality) {
	const SavedItemBits bits(bytes);
	if (!bits.valid) return 0;
	const auto get = [&](std::size_t at, int n) { return bits.get(at,n); };
	const std::size_t total = bits.total;
	for (std::size_t at = 64 + 32; at + 11 <= total && at < 64 + 32 + 160; ++at) {
		if (!SavedLevel(get(at, 7), itemLevel) || get(at + 7, 4) != (quality & 0xF)) continue;
		return get(at - 32, 32);
	}
	return 0;
}

// The picture a ring or amulet was given (the game picks one of its base's
// for each item): saved right after the item level and quality, a bit "has
// one" then 3 bits. -1 when none.
inline int PictureInBytes(const std::vector<std::uint8_t>& bytes, std::uint32_t itemLevel, std::uint32_t quality) {
	const SavedItemBits bits(bytes);
	if (!bits.valid) return -1;
	const auto get = [&](std::size_t at, int n) { return bits.get(at,n); };
	const std::size_t total = bits.total;
	for (std::size_t at = 64 + 32; at + 15 <= total && at < 64 + 32 + 160; ++at) {
		if (!SavedLevel(get(at, 7), itemLevel) || get(at + 7, 4) != (quality & 0xF)) continue;
		return get(at + 11, 1) ? static_cast<int>(get(at + 12, 3)) : -1;
	}
	return -1;
}


inline std::vector<std::pair<int, std::uint32_t>> RunewordsInBytes(const std::vector<std::uint8_t>& bytes, std::uint32_t itemLevel, std::uint32_t quality) {
	std::vector<std::pair<int, std::uint32_t>> rows;
	const SavedItemBits bits(bytes);
	if (!bits.valid) return rows;
	const auto get = [&](std::size_t at, int n) { return bits.get(at,n); };
	const std::size_t total = bits.total;
	if (total < 32 || !get(26, 1)) return rows;
	for (std::size_t at = 64 + 32; at + 11 <= total && at < 64 + 32 + 160; ++at) {
		if (!SavedLevel(get(at, 7), itemLevel) || get(at + 7, 4) != (quality & 0xF)) continue;
		std::size_t pos = at + 11;
		if (pos + 2 > total) break;
		pos += get(pos, 1) ? 4 : 1;
		if (pos >= total) continue;
		// Class-specific items: 16 bits of class data (11 before), both tried.
		const bool classed = get(pos, 1) != 0;
		for (const int width : { 16, 11 }) {
			std::size_t at2 = pos + (classed ? 1 + width : 1);
			if (quality == 1 || quality == 3) at2 += 3;
			if (at2 + 16 > total) continue;
			const int id = static_cast<int>(get(at2, 12));
			rows.push_back({ id == 2718 ? 48 : id >= 27 ? id - 27 : -1, get(at2, 16) });
			if (!classed) break;
		}
	}
	return rows;
}


