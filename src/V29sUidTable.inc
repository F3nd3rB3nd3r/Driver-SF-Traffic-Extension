// R11: relocate every audited UID array/consumer; retain native algorithms.
#include "V29sUidContracts.inc"
static UPtr g_uidRaw=0,g_uidBase=0,g_uidTramps[7]={};
static U32 g_uidCold=0,g_uidColdCount=0,g_uidColdHead=0,g_uidColdRoot=0;
static U32 g_uidBadSite=0;static const char* g_uidLastFailure="none";
static long g_uidStatus=0;static const char* g_uidReason="notInstalled";
static volatile long g_uidAttempts=0,g_uidAllocations=0,g_uidRemoves=0,g_uidInitializations=0;
static volatile long g_uidPeak=0,g_uidFailures=0,g_uidGuardBad=0,g_uidStockBoundary=0;
static DiagFDetour g_uidDetours[7]={};
static const U32 kUidGuard=0x55494447u;
static U32 UidBytes(){return g_uidEntries*20u+8u;}
static U32 UidValue(UidPatchKind kind){
    switch(kind){
    case UidBase:return g_uidBase;case UidHigh:return g_uidBase+4u;case UidRefs:return g_uidBase+16u*g_uidEntries;
    case UidCount:return 20u*g_uidEntries+4u;case UidBuckets:return 12u*g_uidEntries;
    case UidLast:return g_uidEntries-1u;case UidLastLink:return 12u*g_uidEntries-4u;
    case UidLastBucket:return 16u*g_uidEntries-4u;case UidHead:return 20u*g_uidEntries;
    case UidLinks:return 8u*g_uidEntries;case UidCapacity:return g_uidEntries;
    case UidRefOffset:return 16u*g_uidEntries;case UidBackLinks:return 0u-4u*g_uidEntries;
    }return 0;
}
static bool UidGuards(){
    if(!g_uidBase)return false;
    for(U32 i=0;i<8u;++i)if(Read32(g_uidRaw+i*4u)!=kUidGuard || Read32(g_uidBase+UidBytes()+i*4u)!=kUidGuard)return false;
    return true;
}
static void UidLog(bool startup,U32 tick){
    char line[1200]={};char* p=line;const char* end=line+sizeof(line)-1u;
    AppendText(p,startup?"DSFV29s_UID_START revision=1":"DSFV29s_UID_STATUS",end);
    DiagFAppendKeyU(p," tick=",tick,end);AppendText(p," status=",end);AppendNumber(p,g_uidStatus,end);
    AppendText(p," reason=",end);AppendText(p,g_uidReason,end);
    DiagFAppendKeyHex(p," badSite=",g_uidBadSite,end);
    DiagFAppendKeyU(p," capacity=",g_uidEntries,end);DiagFAppendKeyHex(p," base=",g_uidBase,end);
    DiagFAppendKeyU(p," bytes=",UidBytes(),end);DiagFAppendKeyU(p," coldState=",g_uidCold,end);
    DiagFAppendKeyU(p," sourceCount=",g_uidColdCount,end);DiagFAppendKeyHex(p," sourceHead=",g_uidColdHead,end);
    DiagFAppendKeyHex(p," sourceRoot=",g_uidColdRoot,end);
    DiagFAppendKeyU(p," currentSampled=",g_uidBase?Read32(g_uidBase+UidValue(UidCount)):0u,end);
    DiagFAppendKeyHex(p," freeHeadSampled=",g_uidBase?Read32(g_uidBase+UidValue(UidHead)):0u,end);
    DiagFAppendKeyU(p," peakProjected=",static_cast<U32>(g_uidPeak),end);
    DiagFAppendKeyU(p," attempts=",static_cast<U32>(g_uidAttempts),end);DiagFAppendKeyU(p," allocations=",static_cast<U32>(g_uidAllocations),end);
    DiagFAppendKeyU(p," removeCalls=",static_cast<U32>(g_uidRemoves),end);DiagFAppendKeyU(p," nativeInitializations=",static_cast<U32>(g_uidInitializations),end);
    DiagFAppendKeyU(p," crossedStock=",static_cast<U32>(g_uidStockBoundary),end);
    DiagFAppendKeyU(p," failures=",static_cast<U32>(g_uidFailures),end);DiagFAppendKeyU(p," guardBad=",static_cast<U32>(g_uidGuardBad),end);
    AppendText(p," nativeCapacity=85000 operandPatches=128 pointerPatches=87 hooks=7 nativeAlgorithms=1 processLifetime=1 activeMigration=0\n",end);
    *p=0;CapacityWrite(line);
}
static void UidFatal(const char* reason,UPtr caller,U32 a=0u,U32 b=0u){
    g_uidLastFailure=reason;
    InterlockedIncrement(&g_uidFailures);
    char line[650]={};char* p=line;const char* end=line+sizeof(line)-1u;
    AppendText(p,"DSFV29s_UID_FATAL reason=",end);AppendText(p,reason,end);
    DiagFAppendKeyHex(p," caller=",caller,end);DiagFAppendKeyHex(p," a=",a,end);DiagFAppendKeyHex(p," b=",b,end);
    DiagFAppendKeyU(p," capacity=",g_uidEntries,end);
    DiagFAppendKeyU(p," current=",g_uidBase?Read32(g_uidBase+UidValue(UidCount)):0u,end);
    DiagFAppendKeyHex(p," freeHead=",g_uidBase?Read32(g_uidBase+UidValue(UidHead)):0u,end);
    AppendText(p," beforeNativeUnsafeAccess=1 repaired=0\n",end);*p=0;CapacityWrite(line);
    WideAllocationFailure("Unlimiter UID table integrity/capacity failure; inspect UID_FATAL.\n");
}
static bool UidIndex(U32 n){return n==0xFFFFFFFFu || n<g_uidEntries;}
static void UidRequire(UPtr self,UPtr caller){
    if(self!=g_uidBase)UidFatal("unexpectedOwner",caller,self,g_uidBase);
    if(!UidGuards()){InterlockedIncrement(&g_uidGuardBad);UidFatal("storageGuard",caller);}
    const U32 count=Read32(self+UidValue(UidCount)),head=Read32(self+UidValue(UidHead));
    if(count>g_uidEntries)UidFatal("countInvalid",caller,count);
    if(!UidIndex(head))UidFatal("freeHeadInvalid",caller,head);
}
static void UidChain(U32 a,U32 b,UPtr caller){
    const U32 bucket=(a^b)%g_uidEntries;
    U32 index=Read32(g_uidBase+UidValue(UidBuckets)+bucket*4u),steps=0;
    while(index!=0xFFFFFFFFu){
        if(index>=g_uidEntries)UidFatal("bucketIndexInvalid",caller,index,bucket);
        if(++steps>g_uidEntries)UidFatal("bucketCycle",caller,index,bucket);
        index=Read32(g_uidBase+UidValue(UidLinks)+index*4u);
    }
}
extern "C" void __cdecl UidEntry(U32 kind,CpuRegs* r){
    const UPtr sp=r->savedEsp+4u,caller=Read32(sp+((kind==2u || kind==3u)?12u:0u)),self=r->ecx;
    UidRequire(self,caller);
    if(kind==0u){
        if(Read32(self+UidValue(UidCount)))UidFatal("activeReinitialize",caller);
        InterlockedIncrement(&g_uidInitializations);return;
    }
    if(kind==1u || kind==4u){
        const U32 a=Read32(sp+4u),b=Read32(sp+8u);
        UidChain(a,b,caller);
        InterlockedIncrement(kind==1u?&g_uidAttempts:&g_uidRemoves);return;
    }
    if(kind==6u){const U32 index=Read32(sp+4u);if(index>=g_uidEntries)UidFatal("freeIndexInvalid",caller,index);return;}
    // Both native insertion branches and the exposed raw allocator are checked.
    const U32 head=Read32(self+UidValue(UidHead)),count=Read32(self+UidValue(UidCount));
    if(head==0xFFFFFFFFu)UidFatal("capacityExhausted",caller,count);
    if(count>=g_uidEntries)UidFatal("countAtCapacity",caller,count,head);
    const U32 next=Read32(self+UidValue(UidLinks)+head*4u);
    if(!UidIndex(next))UidFatal("freeLinkInvalid",caller,head,next);
    if(Read32(self+UidValue(UidRefOffset)+head*4u))UidFatal("freeSlotBound",caller,head);
    CapacityMax(g_uidPeak,count+1u);InterlockedIncrement(&g_uidAllocations);
    if(count+1u>85000u && !InterlockedCompareExchange(&g_uidStockBoundary,1,0)){
        char line[350]={};char* p=line;const char* end=line+sizeof(line)-1u;
        AppendText(p,"DSFV29s_UID_BOUNDARY",end);DiagFAppendKeyU(p," tick=",GetTickCount()-g_capacityStart,end);
        DiagFAppendKeyU(p," currentBefore=",count,end);DiagFAppendKeyU(p," projected=",count+1u,end);
        DiagFAppendKeyU(p," capacity=",g_uidEntries,end);AppendText(p," nativeCapacity=85000 beforeNativeWrite=1\n",end);*p=0;CapacityWrite(line);
    }
}
#define UID_BRIDGE(name,index) \
extern "C" __declspec(naked) void name(){ \
    __asm {pushfd} __asm {pushad} __asm {mov ebp,esp} \
    __asm {sub esp,528} __asm {and esp,0FFFFFFF0h} __asm {fxsave [esp]} __asm {cld} \
    __asm {push ebp} __asm {push index} __asm {call UidEntry} __asm {add esp,8} \
    __asm {fxrstor [esp]} __asm {mov esp,ebp} __asm {popad} __asm {popfd} \
    __asm {jmp dword ptr [g_uidTramps+index*4]} \
}
UID_BRIDGE(UidInitBridge,0)
UID_BRIDGE(UidInsertBridge,1)
UID_BRIDGE(UidAllocateEmptyBridge,2)
UID_BRIDGE(UidAllocateChainBridge,3)
UID_BRIDGE(UidRemoveBridge,4)
UID_BRIDGE(UidRawAllocateBridge,5)
UID_BRIDGE(UidRawFreeBridge,6)
#undef UID_BRIDGE
struct UidHook {U32 at,bytes;UPtr bridge;};
static const UidHook kUidHooks[]={
    {0x494300u,5u,reinterpret_cast<UPtr>(&UidInitBridge)},
    {0x494390u,6u,reinterpret_cast<UPtr>(&UidInsertBridge)},
    {0x4943B4u,6u,reinterpret_cast<UPtr>(&UidAllocateEmptyBridge)},
    {0x494412u,6u,reinterpret_cast<UPtr>(&UidAllocateChainBridge)},
    {0x494450u,5u,reinterpret_cast<UPtr>(&UidRemoveBridge)},
    {0x494350u,6u,reinterpret_cast<UPtr>(&UidRawAllocateBridge)},
    {0x494370u,6u,reinterpret_cast<UPtr>(&UidRawFreeBridge)}};
static bool UidWrite(UPtr at,const void* bytes,U32 size){
    DWORD old=0;if(!VirtualProtect(reinterpret_cast<void*>(at),size,0x40u,&old))return false;
    memcpy(reinterpret_cast<void*>(at),bytes,size);const BOOL flushed=FlushInstructionCache(GetCurrentProcess(),reinterpret_cast<void*>(at),size);
    DWORD ignored=0;const BOOL restored=VirtualProtect(reinterpret_cast<void*>(at),size,old,&ignored);return flushed && restored;
}
static U32 UidColdState(){
    const UPtr p=Address(0xFEE178u);
    // The shared Readable helper intentionally rejects spans above 1 MiB.
    // Validate this larger object in bounded chunks without relaxing it.
    for(U32 at=0;at<85000u*20u+8u;){const U32 left=85000u*20u+8u-at,part=left<65536u?left:65536u;if(!Readable(p+at,part))return 0;at+=part;}
    g_uidColdCount=Read32(p+85000u*20u+4u);g_uidColdHead=Read32(p+85000u*20u);
    // A downstream instance caches the binding-array address while obtaining
    // the global game root. Refuse after that root exists, even if no IDs yet.
    g_uidColdRoot=Read32(Address(kRootPtr));
    if(g_uidColdCount || g_uidColdHead || g_uidColdRoot)return 0;
    const U32 first=Read32(p+85000u*8u);const bool raw=first==0u;
    if(!raw && first!=1u)return 0;
    for(U32 i=0;i<85000u;++i){
        if(Read32(p+i*8u) || Read32(p+i*8u+4u) || Read32(p+85000u*16u+i*4u))return 0;
        if(Read32(p+85000u*8u+i*4u)!=(raw?0u:(i==84999u?0xFFFFFFFFu:i+1u)))return 0;
        if(Read32(p+85000u*12u+i*4u)!=(raw?0u:0xFFFFFFFFu))return 0;
    }return raw?1u:2u;
}
static bool UidInstall(){
    g_uidStatus=-1;g_uidReason="preflight";
    if(!VerifyExecutableIdentity() || !Readable(Address(0x494300u),0x200u))return false;
    for(const auto& p:kUidPatches){
        if(!Readable(Address(p.address),p.length))return false;
        for(U32 j=0;j<p.length;++j)if(Read8(Address(p.address)+j)!=p.bytes[j]){g_uidReason="operandSignature";g_uidBadSite=p.address;return false;}
    }
    // Native methods contain no unpatched layout operand; retain a full-body
    // contract in addition to the individual consumer instruction signatures.
    U32 hash=2166136261u;for(U32 i=0;i<0x200u;++i)hash=(hash^Read8(Address(0x494300u)+i))*16777619u;
    if(hash!=kUidMethodFnv){g_uidReason="methodSignature";return false;}
    g_uidCold=UidColdState();if(!g_uidCold){g_uidReason="nativeNotCold";return false;}
    g_uidRaw=reinterpret_cast<UPtr>(VirtualAlloc(nullptr,UidBytes()+64u,0x3000u,4u));
    if(!g_uidRaw){g_uidReason="allocationFailed";return false;}g_uidBase=g_uidRaw+32u;
    for(U32 i=0;i<8u;++i){Write32(g_uidRaw+i*4u,kUidGuard);Write32(g_uidBase+UidBytes()+i*4u,kUidGuard);}
    for(U32 i=0;i<g_uidEntries;++i){Write32(g_uidBase+8u*g_uidEntries+i*4u,i+1u<g_uidEntries?i+1u:0xFFFFFFFFu);Write32(g_uidBase+12u*g_uidEntries+i*4u,0xFFFFFFFFu);}
    bool okay=true;U32 patched=0;
    for(const auto& p:kUidPatches){const U32 value=UidValue(p.kind);++patched;if(!UidWrite(Address(p.address)+p.offset,&value,4u)){okay=false;break;}}
    if(okay)for(U32 i=0;i<7u;++i){
        const auto& h=kUidHooks[i];U8 signature[12]={};for(U32 j=0;j<h.bytes;++j)signature[j]=Read8(Address(h.at)+j);
        if(!DiagFInstallDetour(g_uidDetours[i],h.at,signature,h.bytes,h.bridge,g_uidTramps[i])){okay=false;break;}
    }
    if(okay){g_uidStatus=1;g_uidReason="coldRelocated";return true;}
    bool restored=true;for(U32 i=7u;i;--i)DiagFRestoreDetour(g_uidDetours[i-1u],g_uidTramps[i-1u]);
    while(patched){const auto& p=kUidPatches[--patched];restored=UidWrite(Address(p.address)+p.offset,p.bytes+p.offset,4u) && restored;}
    for(const auto& p:kUidPatches)for(U32 i=0;i<p.length;++i)if(Read8(Address(p.address)+i)!=p.bytes[i])restored=false;
    U32 check=2166136261u;for(U32 i=0;i<0x200u;++i)check=(check^Read8(Address(0x494300u)+i))*16777619u;
    restored=restored && check==kUidMethodFnv;
    g_uidStatus=restored?-1:-2;g_uidReason=restored?"installRolledBack":"rollbackFailure";return false;
}
static void UidPoll(){
    if(g_uidStatus!=1)return;
    if(!UidGuards()){InterlockedIncrement(&g_uidGuardBad);UidFatal("sampledStorageGuard",0u);}
    static U32 last=0;const U32 tick=GetTickCount()-g_capacityStart;if(last && tick-last<1000u)return;last=tick;
    UidLog(false,tick);
}
