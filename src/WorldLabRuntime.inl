#include "WorldLabGuards.inl"
// Isolated native experiments. Included only after the validated native functions.
struct LabPayload { worldlab::Request request{}; WeaponGraph graph{}; std::uint64_t rid=0; };
struct LabResult { int code=0; std::uint32_t item=0,handle=0; };
runtime::GameplayMailbox<LabPayload,LabResult> g_labMailbox;
runtime::OwnedAutoSpawns g_labOwned;
using LabCommand=runtime::GameplayMailbox<LabPayload,LabResult>::Command;
struct LabActive { LabCommand command{}; SpawnResult spawn{}; bool started=false; ULONGLONG until=0; };
std::optional<LabActive> g_labActive;
std::atomic<bool> g_labBusy{false};

const char* LabResultText(int code){
    switch(code){
    case 1:return "World event published once. Verify weapon on ground AND recovery in game; not yet validated.";
    case 2:return "HumanDrop request submitted once. This route may require prior unequip; verify result in game.";
    case -1:return "Rejected: player/session changed or request expired.";
    case -2:return "Rejected: experimental native preimage/owner/queue check failed.";
    case -3:return "Rejected: equipped weapon or current ownership could not be established.";
    case -4:return "Rejected: transform dirty, unreadable or outside experiment bounds.";
    case -5:return "Spawn output not confirmed before timeout. No replay; an object may exist at its source.";
    case -6:return "Native call faulted. No replay; experimental native calls disabled for this process.";
    default:return "Rejected: another native weapon operation is active, or source unavailable.";
    }
}
std::atomic<bool> g_labFault{false};

runtime::NativeItem LabRegisteredItem(std::uint32_t id,std::uint32_t mask){
    NativeMemoryReader read;return worldlab::RegisteredItem(read,g_exeBase,id,mask);
}
runtime::NativeItem LabEquipped(const PlayerContext& player,std::uint32_t mask){
    if(!player)return {};NativeMemoryReader read;
    return worldlab::EquippedItem(read,g_exeBase,mask,reinterpret_cast<std::uintptr_t>(player.character),player.snapshot.identity.player,player.playerId);
}

bool LabPacket(const PlayerContext& player,const worldlab::Request& request,worldlab::WorldPacket& packet){
    const auto character=reinterpret_cast<std::uintptr_t>(player.character);
    std::array<float,12> matrix{},after{};BYTE flags=0,finalFlags=0;
    if(!player||!SafeRead(character+0x8C,flags)||(flags&4)||!SafeRead(character+0x40,matrix)||
       !SafeRead(character+0x40,after)||after!=matrix||!SafeRead(character+0x8C,finalFlags)||finalFlags!=flags)return false;
    return worldlab::BuildPlacement(matrix,request.distance,request.lift,packet);
}

bool LabQueueBound(std::uintptr_t at,std::size_t stride){
    runtime::SpawnBatch q{};
    return SafeRead(at,q)&&q.end>=q.begin&&(q.capacity&0x7FFFFFFFFFFFFFFFull)>=q.end&&
        (q.end-q.begin)%stride==0&&q.end-q.begin<stride*4096&&(!q.end||q.begin);
}

bool LabPublishWorld(const worldlab::WorldPacket& packet){
    std::uintptr_t owner=0;
    if(!SafeRead(g_exeBase+kAmmoOwnerGlobalRva,owner)||!owner||!LabQueueBound(owner+0x1CF48,48))return false;
    using Insert=void*(__fastcall*)(void*,const worldlab::WorldPacket*);
    const auto insert=reinterpret_cast<Insert>(g_exeBase+0x0055D960);
    const auto notify=reinterpret_cast<NativeAmmoNotifyFn>(g_exeBase+kNativeAmmoNotifyRva);
    auto* cs=reinterpret_cast<LPCRITICAL_SECTION>(owner+kAmmoLockOffset);
    bool locked=false,ok=true;
    __try{EnterCriticalSection(cs);locked=true;insert(reinterpret_cast<void*>(owner+0x1CF48),&packet);
        notify(reinterpret_cast<void*>(owner),0x1A7,reinterpret_cast<void*>(owner+0x1CEA8));}
    __except(EXCEPTION_EXECUTE_HANDLER){ok=false;g_labFault.store(true);}
    if(locked){__try{LeaveCriticalSection(cs);}__except(EXCEPTION_EXECUTE_HANDLER){ok=false;g_labFault.store(true);}}
    return ok;
}

bool LabPublishDrop(std::uint32_t actor,std::uint32_t item,std::uint32_t& handle){
    std::uintptr_t owner=0;std::uint32_t stamp=0;
    if(!SafeRead(g_exeBase+0x06579180,owner)||!owner||!SafeRead(g_exeBase+0x06828E58,stamp)||
       !LabQueueBound(owner+0x8C0+0x40,20))return false;
    const worldlab::DropPacket packet{0,actor,0,item,stamp};
    using Insert=void*(__fastcall*)(void*,std::uint32_t*,const worldlab::DropPacket*);
    const auto insert=reinterpret_cast<Insert>(g_exeBase+0x01547CC0);
    __try{insert(reinterpret_cast<void*>(owner+0x8C0),&handle,&packet);return true;}
    __except(EXCEPTION_EXECUTE_HANDLER){g_labFault.store(true);return false;}
}

LabResult LabTransfer(const PlayerContext& player,const worldlab::Request& request,runtime::NativeItem item){
    if(!player)return {-1};
    if(g_labFault.load()||!ValidateWorldLabMap())return {-2};
    NativeMemoryReader read;std::uint32_t mask=0;
    if(!ReadNativeThreadMask(mask))return {-3};
    const auto again=LabRegisteredItem(item.id,mask);
    if(!again||again.created!=item.created||again.interfacePointer!=item.interfacePointer)return {-3};
    const auto attachment=runtime::ReadAttachment(read,g_exeBase,mask,player.playerId,item);
    if((request.drop&&attachment!=runtime::Attachment::Present)||(!request.drop&&attachment!=runtime::Attachment::Absent))return {-3};
    if(request.drop){const auto equipped=LabEquipped(player,mask);if(!equipped||equipped.id!=item.id||equipped.created!=item.created)return {-3};}
    worldlab::WorldPacket packet{};packet.item=item.id;
    if(!LabPacket(player,request,packet))return {-4};
    const auto fresh=ReadDispatchPlayer();
    if(!fresh||fresh.snapshot.identity!=player.snapshot.identity||fresh.snapshot.epoch!=player.snapshot.epoch||fresh.snapshot.session!=player.snapshot.session)return {-1};
    Log("[WORLD LAB] %s method=%d item=%u humanoid=%u runtimePlayer=%u pos=%.3f,%.3f,%.3f session=%llu",
        request.drop?"DROP":"GROUND",request.method+1,item.id,player.snapshot.identity.player,player.playerId,
        packet.position[0],packet.position[1],packet.position[2],player.snapshot.session);
    if(request.drop&&request.method==1){std::uint32_t handle=0;
        if(!LabPublishDrop(player.snapshot.identity.player,item.id,handle))return {g_labFault.load()?-6:-2,item.id};
        return {2,item.id,handle};}
    if(!LabPublishWorld(packet))return {g_labFault.load()?-6:-2,item.id};
    return {1,item.id};
}

bool LabOwnsCompletion(std::uintptr_t source,std::uintptr_t reference){
    NativeMemoryReader read;std::uint32_t mask=0;std::uintptr_t vtable=0;runtime::EntityReference created{};
    if(!g_labBusy.load()||!g_autoSpawnHookInstalled||!ReadNativeThreadMask(mask)||!read(source,vtable)||
       vtable!=g_exeBase+kItemEntryVtableRva||!read(reference,created))return false;
    const auto current=ReadDispatchPlayer();if(!current)return false;
    const auto item=runtime::ReadNativeItem(read,g_exeBase,mask,created);
    if(!item||runtime::ReadAttachment(read,g_exeBase,mask,current.playerId,item)!=runtime::Attachment::Absent)return false;
    return g_labOwned.Observe(read,g_exeBase,mask,source,created,current.snapshot,GetTickCount64());
}
void FinishLab(const LabResult& result){
    if(!g_labActive)return;
    Log("[WORLD LAB] result=%d item=%u handle=%08X: %s",result.code,result.item,result.handle,LabResultText(result.code));
    const auto current=ReadDispatchPlayer();
    g_labMailbox.Complete(g_labActive->command,current.snapshot,result);
    g_labActive.reset();g_labOwned.Clear();g_labBusy.store(false);
}
void TickWorldLab(){
    if(!g_labActive&&!g_labMailbox.Busy())return;
    const auto current=ReadDispatchPlayer();
    if(!g_labActive){if(auto cmd=g_labMailbox.TryTake(current.snapshot)){
        g_labActive=LabActive{*cmd,{},false,GetTickCount64()+4000};g_labBusy.store(true);
    }}
    if(!g_labActive)return;
    auto& active=*g_labActive;const auto request=active.command.payload.request;
    if(!active.command.ticket.Matches(current.snapshot)||!current||GetTickCount64()>active.until){FinishLab({active.started?-5:-1});return;}
    if(!ValidateWorldLabMap()||g_labFault.load()){FinishLab({-2});return;}
    std::uint32_t mask=0;NativeMemoryReader read;
    if(!ReadNativeThreadMask(mask)){FinishLab({-3});return;}
    if(request.drop){const auto item=LabEquipped(current,mask);if(!item){FinishLab({-3});return;}
        FinishLab(LabTransfer(current,request,item));return;}
    if(!active.started){
        active.started=true;
        active.spawn=ExecuteSpawn(SpawnPayload{active.command.payload.rid,active.command.payload.graph,false});
        if(!active.spawn.invoked||active.spawn.exception){if(active.spawn.exception)g_labFault.store(true);FinishLab({active.spawn.exception?-6:-5});return;}
        if(request.method==1){
            if(!g_autoSpawnHookInstalled||!g_labOwned.Track(active.command.ticket,active.command.payload.graph.spawner,
                active.command.payload.rid,active.spawn.token,GetTickCount64())){FinishLab({-5});return;}}
        return;
    }
    auto created=runtime::ReadSpawnOutput(read,active.command.payload.graph.spawner,active.spawn.token);
    if(auto observed=g_labOwned.Find(active.command.ticket,GetTickCount64()))created=observed->created;
    auto item=runtime::ReadNativeItem(read,g_exeBase,mask,created);
    if(!item)return;
    bool idle=false;
    if(!IsSpawnerIdle(active.command.payload.graph.spawner,idle)||!idle)return;
    FinishLab(LabTransfer(current,request,item));
}
void PollWorldLab(){
    static runtime::Ticket ticket{};static ULONGLONG next=0,submitted=0;
    if(ticket){if(auto reply=g_labMailbox.TakeReply(ticket)){worldlab::Message(LabResultText(reply->code));ticket={};}
        else if(!ticket.Matches(g_workerPlayer.snapshot)||GetTickCount64()>submitted+5500){g_labMailbox.Cancel();worldlab::Message("Experiment retired after session change/timeout. No replay; native outcome unknown.");ticket={};}}
    auto request=worldlab::Take();if(!request)return;
    const auto now=GetTickCount64();
    if(!g_workerPlayer||now<request->at||now-request->at>2000){worldlab::Message(LabResultText(-1));return;}
    if(ticket||g_labBusy.load()||now<next||g_activeWeapon.active||g_loadoutPackage.active||!g_weaponQueue.empty()||!g_weaponDeliveries.empty()){
        worldlab::Message("Experiment rejected: weapon processing busy/cooldown. Wait, then click once again.");return;}
    if(g_labFault.load()||!ValidateWorldLabMap()){worldlab::Message(LabResultText(-2));return;}
    LabPayload payload{};payload.request=*request;
    if(!request->drop){payload.rid=request->displayRid?RotateRid(request->displayRid):g_autoLoadout.qPistol;
        if(!payload.rid||!ResolveGraph(payload.rid,payload.graph)){worldlab::Message("Ground source graph unavailable; select a discovered weapon.");return;}}
    ticket=g_labMailbox.Submit(g_workerPlayer.snapshot,payload,now);
    if(!ticket){worldlab::Message("Experimental mailbox busy. No action queued.");return;}
    submitted=now;next=now+2000;worldlab::Message("Native experiment scheduled once on gameplay thread; no automatic retry.");
}
