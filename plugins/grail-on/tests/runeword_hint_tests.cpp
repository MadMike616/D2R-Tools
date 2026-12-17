// Copyright (c) 2026 MadMike. MIT License (original test).
#include "../src/plugin.cpp"
#include <iostream>
#include <cstdlib>
#include <filesystem>
#include <fstream>
namespace {
unsigned checks{};
void Check(bool ok,const char* text){++checks;if(!ok){std::cerr<<text<<'\n';std::exit(1);}}
D2RL::PlayerHandle testPlayer = 1;
D2RL::Inventory::Result __cdecl Player(const D2RL::PluginContext*,D2RL::PlayerHandle* p) noexcept {*p=testPlayer;return D2RL::Inventory::Result::Success;}
std::vector<HintSnapshot> results;
bool __cdecl CollectHint(const HintApi::Entry* e,void*) noexcept {
    results.push_back({e->key,e->name,e->runes,e->recipeRow,(e->flags&HintApi::Stored)!=0}); return true;
}
HintApi::Result Query(unsigned sockets=2){results.clear();return EnumerateRunewordHints(Items::MakeItemCode("crs"),sockets,CollectHint,nullptr);}
}
#include "page_ownership_cases.h"
int main(int argc, char** argv){
    D2RL::PluginApi api{.apiSize=D2RL::PluginApiSize};
    D2RL::PluginContext context{.contextSize=sizeof(context),.abiVersion=D2RL_PLUGIN_ABI_VERSION,.api=&api};Context=&context;
    D2RL::InventoryService inventory{.serviceSize=D2RL::InventoryServiceSize,.serviceVersion=1,.getLocalPlayer=Player};
    Inventory=&inventory;UiThread=GetCurrentThreadId();ListsReady=true;StoreReady=true;StorePath=L"not opened by test";StoreOwner=1;
    Config.language=0;
    BaseInfo sword;sword.types={"swor","mele","weap"};sword.kind=0;Bases["crs"]=sword;
    BaseInfo rune;rune.name="El Rune";Bases["r01"]=rune;rune.name="Eld Rune";Bases["r02"]=rune;
    UniqueEntry word;word.runeword=true;word.row=5;word.id="r:Test/swor";word.name="Test";word.types={"weap"};word.runes={"r01","r02"};word.rule=0;
    Uniques.push_back(word);EntryById[word.id]=0;
    auto other=word;other.id="r:Test/tors";other.rule=2;Uniques.push_back(other);EntryById[other.id]=1;
    Check(Query()==HintApi::Result::Success&&results.size()==1&&results[0].key==word.id&&!results[0].stored,"Recipe dedup and preferred Grail kind");
    Check(results[0].runes=="El Rune + Eld Rune","Rune order and names preserved");
    Stored[{0,false}]=10;FoundIds.insert(word.id);Check(Query()==HintApi::Result::Success&&!results[0].stored,"Found/checkbox without record remains red");
    Record record;record.id=word.id;record.fingerprint=123;Records[123]=record;
    Check(Query()==HintApi::Result::Success&&results[0].stored,"Physical stored runeword is green");
    Records[123].base=true;BaseTiles.insert({0,false});Query();Check(!results[0].stored,"Stored empty base remains red");
    Records[123].base=false;BaseTiles.clear();TakenOut[123]={Records[123],"Player"};Records.clear();Stored.clear();Query();Check(!results[0].stored,"Withdrawn/OUT1 record remains red");
    Records[123]=record;Stored[{0,false}]=10;LostOf[123]=1;Query();Check(!results[0].stored,"Lost item record cannot color normal tile green");LostOf.clear();
    Uniques[0].excluded={"swor"};Uniques[1].excluded={"swor"};Query();Check(results.empty(),"Excluded subtype vetoes parent match");Uniques[0].excluded.clear();Uniques[1].excluded.clear();
    Query(3);Check(results.empty(),"Exact socket count required");
    testPlayer=2;Check(Query()==HintApi::Result::Unavailable,"Previous character storage refused");testPlayer=1;
    UiThread=0;Check(Query()==HintApi::Result::Unavailable,"Non-UI query refused");UiThread=GetCurrentThreadId();
    ListsReady=false;Check(Query()==HintApi::Result::Unavailable,"Unavailable catalog refused");ListsReady=true;
    Check(EnumerateRunewordHints(1,0,CollectHint,nullptr)==HintApi::Result::InvalidArgument,"Invalid socket request refused");
    Check(Records.size()==1&&TakenOut.size()==1&&FoundIds.count(word.id)&&StorePath==L"not opened by test","Queries preserve storage and history");
    if(argc==2){
        const auto read=[&](const char* file){
            std::ifstream input(std::filesystem::path(argv[1])/file,std::ios::binary);
            Check(input.good(),"Compiled table fixture must exist");
            return std::vector<unsigned char>(std::istreambuf_iterator<char>(input),{});
        };
        const auto types=read("grail-on-itemtypes.bin"),items=read("grail-on-items.bin"),runes=read("grail-on-runes.bin"),props=read("grail-on-properties.bin");
        Check(types.size()%232==0&&items.size()%448==0&&runes.size()%232==0&&props.size()%48==0,"Compiled fixture row sizes");
        Records.clear();TakenOut.clear();FoundIds.clear();Stored.clear();LostOf.clear();Uniques.clear();EntryById.clear();BaseTiles.clear();
        SetTables data;data.runes={runes.data(),static_cast<unsigned>(runes.size()/232)};data.runeSize=232;
        data.props={props.data(),static_cast<unsigned>(props.size()/48)};data.propSize=48;
        const auto names=+[](std::uint16_t id){return "String "+std::to_string(id);};
        BuildLists({types.data(),static_cast<unsigned>(types.size()/232)},{items.data(),static_cast<unsigned>(items.size()/448)},{},{},names,{},data);
        Check(!Uniques.empty()&&RuneFields.found(),"Production catalog reads actual compiled recipe data");
        std::size_t largest{};std::string largestBase;unsigned largestSockets{};
        for(const auto* code:{"crs","7cr","hax","clb","scp","wnd","7wa","spr","mpi","lbb","sbb","cap","dr1","ba1","gth","buc","pa1","ne1","lgl","lbt","lbl"}){
            for(unsigned sockets=1;sockets<=6;++sockets){
                results.clear();Check(EnumerateRunewordHints(Items::MakeItemCode(code[0],code[1],code[2]),sockets,CollectHint,nullptr)==HintApi::Result::Success,"Compiled catalog query");
                std::map<int,int> expected;
                for(int u=0;u<UniqueCount();++u)if(Uniques[u].runeword&&Uniques[u].runes.size()==sockets){const auto selected=RunewordEntry(Uniques[u].row,code);if(selected>=0)expected[Uniques[u].row]=selected;}
                Check(results.size()==expected.size(),"Provider counts equal authoritative per-row Grail matcher");
                for(const auto& hint:results)Check(expected.count(hint.row)&&Uniques[expected[hint.row]].id==hint.key,"Provider category equals authoritative Grail matcher");
                if(results.size()>largest){largest=results.size();largestBase=code;largestSockets=sockets;}
            }
        }
        std::cout<<"Largest fixture list: "<<largestBase<<", "<<largestSockets<<" sockets, "<<largest<<" runewords\n";
        Check(largest>0,"Supplied compiled catalog produces at least one match");
    }
    PageOwnershipTests::Run();
    std::cout<<checks<<" Grail service/ownership checks passed\n";
}
