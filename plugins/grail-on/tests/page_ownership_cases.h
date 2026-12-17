// Copyright (c) 2026 MadMike. MIT License (original regression tests).
#pragma once
namespace PageOwnershipTests {
std::vector<Items::ItemInfo> world;
unsigned creates{}, destroys{}, transactions{};
bool failCreate{}, failDestroy{};
int measuredPage=11;
std::vector<D2RL::ItemHandle> moved;
Items::ItemInfo Probe() {
    Items::ItemInfo i{.structSize=Items::ItemInfoSize};
    i.handle=i.runtimeId=500;i.code=Items::MakeItemCode("key");i.quality=Items::Quality::Normal;
    i.container=Items::ItemContainer::CustomPage;i.inventoryPage=measuredPage;
    return i;
}
Items::Result __cdecl Create(const D2RL::PluginContext*,D2RL::PlayerHandle,const Items::ItemCreateSpec* s,D2RL::ItemHandle* made) noexcept {
    ++creates;
    if(failCreate)return Items::Result::Unavailable;
    if(s->destination.customPageHandle!=44 || s->code!=Items::MakeItemCode("key"))return Items::Result::InvalidArgument;
    world.push_back(Probe());*made=500;return Items::Result::Success;
}
Items::Result __cdecl Get(const D2RL::PluginContext*,D2RL::ItemHandle h,Items::ItemInfo* out) noexcept {
    for(const auto& item:world)if(item.handle==h){*out=item;return Items::Result::Success;}
    return Items::Result::NotFound;
}
Items::Result __cdecl Edit(const D2RL::PluginContext*,D2RL::ItemHandle,Items::NativeItemEditCallback,void*) noexcept { return Items::Result::Unavailable; }
D2RL::Threads::Result __cdecl Queue(const D2RL::PluginContext*,D2RL::Threads::Callback,void*) noexcept { return D2RL::Threads::Result::Unavailable; }
Items::Result __cdecl Destroy(const D2RL::PluginContext*,D2RL::PlayerHandle,D2RL::ItemHandle h,Items::SocketedItemPolicy) noexcept {
    ++destroys;if(failDestroy)return Items::Result::Unavailable;
    const auto n=world.size();std::erase_if(world,[&](const auto& i){return i.handle==h;});
    return n!=world.size()?Items::Result::Success:Items::Result::NotFound;
}
D2RL::Inventory::Result __cdecl Enumerate(const D2RL::PluginContext* c,D2RL::PlayerHandle,const D2RL::Inventory::ItemFilter* f,D2RL::Inventory::ItemCallback fn,void* data) noexcept {
    const auto copy=world;
    for(const auto& item:copy)if(f->containerMask&Items::ContainerBit(item.container))if(fn(c,&item,data)==D2RL::Inventory::IterationAction::Stop)break;
    return D2RL::Inventory::Result::Success;
}
Items::Result __cdecl Transact(const D2RL::PluginContext*,const Items::ExistingItemTransaction* tx,Items::ExistingItemTransactionResult*) noexcept {
    ++transactions;for(unsigned n=0;n<tx->operationCount;++n)moved.push_back(tx->operations[n].item);
    return Items::Result::Success;
}
void Run() {
    D2RL::ItemService itemApi{.serviceSize=D2RL::ItemServiceSize,.serviceVersion=1};
    itemApi.createItem=Create;itemApi.getItemInfo=Get;itemApi.destroyItem=Destroy;itemApi.executeExistingItemTransaction=Transact;itemApi.editNativeItem=Edit;
    D2RL::InventoryService inv{.serviceSize=D2RL::InventoryServiceSize,.serviceVersion=1};inv.forEachInventoryItem=Enumerate;
    D2RL::ThreadService threads{.serviceSize=D2RL::ThreadServiceSize,.serviceVersion=1};threads.runOnGameThread=Queue;
    ItemApi=&itemApi;Inventory=&inv;Threads=&threads;Page=44;LocalPlayer=1;ResetPageOwnership();
    auto own=Probe();own.handle=own.runtimeId=1;world={own};
    auto unknown=own;Localize(unknown);Check(unknown.container==Items::ItemContainer::Unknown,"Unverified page cannot enter Grail collection");
    Check(EnsurePageOwnership(1)&&PageScope().page==11&&creates==1&&destroys==1&&world.size()==1,"Owned-handle probe measures the index and removes only its disposable item");
    Check(EnsurePageOwnership(1)&&creates==1,"Verified page is reused without repeated item creation");
    for(int page=6;page<=252;++page){auto i=own;i.inventoryPage=page;Localize(i);Check((i.container==Items::ItemContainer::CustomPage)==(page==11),"Every foreign page is excluded even at matching coordinates");}
    auto localized=own;GrailPage::Localize(localized,{1,11},1,{0,0,3,5});Check(localized.container==Items::ItemContainer::CustomPage,"Standalone page retains its owned item");
    for(int page:{6,8,9,12}){auto i=own;i.inventoryPage=page;i.x=7;i.y=5;GrailPage::Localize(i,{1,11},1,{7,5,3,5});Check(i.container==Items::ItemContainer::Unknown,"Host area coordinates cannot authorize a different page");}
    auto host=own;host.x=8;host.y=7;GrailPage::Localize(host,{1,11},1,{7,5,3,5});Check(host.container==Items::ItemContainer::CustomPage&&host.x==1&&host.y==2,"Verified hosted coordinates translate once");
    for(auto area:{GrailPage::Area{-1,0,3,5},GrailPage::Area{0,0,0,5},GrailPage::Area{0,0,17,5},GrailPage::Area{1,0,3,5}}){auto i=own;GrailPage::Localize(i,{1,11},1,area);Check(i.container==Items::ItemContainer::Unknown,"Unplaced, invalid or outside host areas fail closed");}
    auto foreign=own;foreign.handle=foreign.runtimeId=2;foreign.inventoryPage=9;world={own,foreign};
    std::vector<Items::ItemInfo> selected;for(const auto& i:world)Collect(Context,&i,&selected);
    Check(selected.size()==1&&selected[0].handle==1,"Cleanup collector cannot see Market escrow items with identical item identity");
    Items::ItemInfo info{.structSize=Items::ItemInfoSize};Check(GetInfo(Context,2,&info)==Items::Result::NotFound,"Direct lookup rejects a foreign page");
    Check(!DestroyItem(1,2)&&destroys==1,"Stale foreign handles cannot destroy another page's item");
    Items::ExistingItemOperation op{.structSize=Items::ExistingItemOperationSize};op.item=2;
    Items::ExistingItemTransaction tx{.structSize=Items::ExistingItemTransactionSize};tx.player=1;tx.operationCount=1;tx.operations=&op;
    Items::ExistingItemTransactionResult result{.structSize=Items::ExistingItemTransactionResultSize};
    Check(::Transact(tx,result)==Items::Result::InvalidArgument&&transactions==0,"Foreign transaction input is refused before SDK mutation");
    Records.clear();Uniques.clear();EntryById.clear();Stored.clear();TakenOut.clear();FoundIds.clear();
    StoreReady=true;StoreOwner=1;StorePath=L"ownership-test-no-write";TakenOutChecked=true;ViewIsOpen=false;PreparedView=-1;
    ClearPage(Context,nullptr);
    Check(transactions==1&&moved==std::vector<D2RL::ItemHandle>{1}&&destroys==1,"Actual ClearPage moves only its own ordinary item and leaves foreign escrow untouched");
    LocalPlayer=2;auto stale=own;Localize(stale);Check(stale.container==Items::ItemContainer::Unknown,"Previous character's verified page cannot authorize current items");
    LocalPlayer=1;ResetPageOwnership();world.clear();failCreate=true;
    Check(!EnsurePageOwnership(1)&&!GrailPage::Verified(PageScope(),1),"Full or unavailable owned page never falls back to another plugin's item");
    failCreate=false;PageProbeRetryAt=0;measuredPage=0;
    Check(!EnsurePageOwnership(1)&&world.empty(),"Unexpected native page removes the generated probe and remains unverified");
    measuredPage=11;PageProbeRetryAt=0;failDestroy=true;
    Check(!EnsurePageOwnership(1)&&PageProbeItem==500&&!GrailPage::Verified(PageScope(),1),"Failed disposable cleanup cannot authorize page operations");
    const auto made=creates;failDestroy=false;PageProbeRetryAt=0;
    Check(EnsurePageOwnership(1)&&creates==made+1&&world.empty(),"Retry first cleans its known generated probe and then verifies a new one");
    ResetPageOwnership();Check(!GrailPage::Verified(PageScope(),1),"Game lifecycle reset revokes cached page ownership");
    StorePath.clear();ItemApi=nullptr;Inventory=nullptr;Threads=nullptr;
}
} // namespace PageOwnershipTests
