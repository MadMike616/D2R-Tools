#include "../src/saved_item_bits.hpp"
#include <cassert>
#include <cstdio>

struct Sample { std::uint32_t fingerprint,level,quality;const char* hex; };
const Sample Samples[]{
#include "saved_samples.inc"
};
std::vector<std::uint8_t> Bytes(const char* hex) {
    std::vector<std::uint8_t> out;
    const auto digit=[](char c){return c<='9'?c-'0':c-'a'+10;};
    for(;*hex;hex+=2)out.push_back(static_cast<std::uint8_t>((digit(hex[0])<<4)|digit(hex[1])));
    return out;
}
void Put(std::vector<std::uint8_t>& b,std::size_t at,unsigned count,std::uint32_t v) {
    for(unsigned n=0;n<count;++n) {
        const auto mask=static_cast<std::uint8_t>(1u<<((at+n)&7));
        b[(at+n)>>3]=static_cast<std::uint8_t>((b[(at+n)>>3]&~mask)|((v>>n&1)?mask:0));
    }
}
std::vector<std::uint8_t> Format6(const std::vector<std::uint8_t>& b,bool page) {
    const std::size_t extra=page?257:1;
    std::vector<std::uint8_t> out((b.size()*8+extra+7)/8);
    for(std::size_t i=0;i<b.size()*8;++i)Put(out,i+(i>=40?extra:0),1,(b[i>>3]>>(i&7))&1);
    Put(out,32,8,6);Put(out,40,1,page);
    if(page)for(std::size_t n=0;n<32;++n)Put(out,41+n*8,8,static_cast<std::uint32_t>(n*43+17)&255);
    return out;
}
int main() {
    unsigned checked{};
    for(const auto& sample:Samples) {
        const auto original=Bytes(sample.hex);const auto originalCopy=original;
        assert(FingerprintInBytes(original,sample.level,sample.quality)==sample.fingerprint);
        const auto picture=PictureInBytes(original,sample.level,sample.quality);
        const auto runewords=RunewordsInBytes(original,sample.level,sample.quality);
        for(const bool page:{false,true}) {
            const auto current=Format6(original,page);const auto copy=current;
            assert(FingerprintInBytes(current,sample.level,sample.quality)==sample.fingerprint);
            assert(PictureInBytes(current,sample.level,sample.quality)==picture);
            assert(RunewordsInBytes(current,sample.level,sample.quality)==runewords);
            assert(current==copy);
        }
        assert(original==originalCopy);++checked;
    }
    auto unknown=Bytes(Samples[0].hex);unknown[4]=7;
    assert(FingerprintInBytes(unknown,77,7)==0&&PictureInBytes(unknown,77,7)==-1&&RunewordsInBytes(unknown,77,7).empty());
    auto page=Format6(Bytes(Samples[0].hex),true);
    for(std::size_t length=0;length<38;++length) {
        const std::vector<std::uint8_t> shortBytes(page.begin(),page.begin()+length);
        assert(FingerprintInBytes(shortBytes,77,7)==0);
        assert(PictureInBytes(shortBytes,77,7)==-1);
        assert(RunewordsInBytes(shortBytes,77,7).empty());
    }
    std::printf("Verified %u stored-item samples in format 5 and both format-6 prefix forms; bytes preserved.\n",checked);
}
