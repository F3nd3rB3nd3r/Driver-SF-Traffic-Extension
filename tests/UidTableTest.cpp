// Execute only the copied table methods/consumer instructions, never the game.
#define WideTestMain InheritedWideTestMain
#include "WideLimitsTest.cpp"
#undef WideTestMain
static const char* g_uidExpected=nullptr;
static U32 g_uidBefore=0;
static void UidExpectedFailure(const char*){
    CHECK(g_uidExpected && WideContains(g_uidLastFailure,g_uidExpected));
    CHECK(Read32(g_uidBase+UidValue(UidCount))==g_uidBefore);
    CHECK(g_uidFailures==1);
    Say("UID_EXPECTED_FAILURE ");Say(g_uidExpected);Say(" checks=");Number(g_checks);Say("\n");ExitProcess(0);
}
static U32 Insert(U32 a,U32 b){typedef U32 (__thiscall* F)(void*,U32,U32);return reinterpret_cast<F>(Address(0x494390u))(reinterpret_cast<void*>(g_uidBase),a,b);}
static void Remove(U32 a,U32 b){typedef void (__thiscall* F)(void*,U32,U32);reinterpret_cast<F>(Address(0x494450u))(reinterpret_cast<void*>(g_uidBase),a,b);}
static void Init(UPtr base){typedef void (__thiscall* F)(void*);reinterpret_cast<F>(Address(0x494300u))(reinterpret_cast<void*>(base));}
static void Parser(){
    const char good[]="[Limits]\nUidEntries=170000\n[Diagnostics]\nLogLevel=0\n";
    CHECK(GenericParse(good,sizeof(good)-1).valid && g_uidEntries==170000 && g_diagnosticLevel==0);
    const char* bad[]={"[Limits]\nUidEntries=0\n","[Limits]\nUidEntries=84999\n","[Limits]\nUidEntries=2147483647\n",
        "[Limits]\nUidEntries=170000\nUidEntries=170000\n","[Traffic]\nUidEntries=170000\n","[Limits]\nUidEntries=340000\nRequestCapacity=500\n"};
    for(const char* text:bad){U32 n=0;while(text[n])++n;CHECK(!GenericParse(text,n).valid && g_uidEntries==170000 && g_diagnosticLevel==0);}
    const char reset[]="[Limits]\n";CHECK(GenericParse(reset,sizeof(reset)-1).valid && g_uidEntries==340000 && g_diagnosticLevel==1);
}
static void NativeConsumers(U32 index,U32 high){
    // Execute the actual rebased high-word read, with the same EAX DWORD index.
    const UPtr fn=reinterpret_cast<UPtr>(VirtualAlloc(nullptr,128u,0x3000u,0x40u));CHECK(fn);
    U8* p=reinterpret_cast<U8*>(fn);const U8 prefix[]={0x8B,0x44,0x24,4,0xB9,0xFF,0xFF,0xFF,0xFF};memcpy(p,prefix,sizeof(prefix));
    memcpy(p+9u,reinterpret_cast<void*>(Address(0x5982ABu)),7u);p[16]=0x8B;p[17]=0xC1;p[18]=0xC3;
    typedef U32 (__cdecl* Read)(U32);CHECK(FlushInstructionCache(GetCurrentProcess(),p,128u));CHECK(reinterpret_cast<Read>(fn)(index)==high);
    // Actual auxiliary binding read and clear instructions. This array stores
    // resource pointers, not reference counts; indices remain full DWORDs.
    Write32(g_uidBase+UidValue(UidRefOffset)+index*4u,0xA1234567u);
    memcpy(p+4u,reinterpret_cast<void*>(Address(0x563A51u)),7u);p[11]=0xC3;
    CHECK(FlushInstructionCache(GetCurrentProcess(),p,128u));CHECK(reinterpret_cast<Read>(fn)(index)==0xA1234567u);
    memcpy(p+4u,reinterpret_cast<void*>(Address(0x6A5202u)),11u);p[15]=0xC3;
    CHECK(FlushInstructionCache(GetCurrentProcess(),p,128u));reinterpret_cast<Read>(fn)(index);
    CHECK(Read32(g_uidBase+UidValue(UidRefOffset)+index*4u)==0u);
    // The third consumer form caches the array pointer into an instance.
    const U8 cachePrefix[]={0x56,0x8B,0x74,0x24,8};memcpy(p,cachePrefix,5u);
    memcpy(p+5u,reinterpret_cast<void*>(Address(0x6C141Bu)),6u);p[11]=0x5E;p[12]=0xC3;
    U32 cached=0;CHECK(FlushInstructionCache(GetCurrentProcess(),p,128u));reinterpret_cast<Read>(fn)(reinterpret_cast<UPtr>(&cached));
    CHECK(cached==g_uidBase+UidValue(UidRefOffset));
}
extern "C" void UidTestMain(){
    SetErrorMode(3u);Parser();MapNativeImage();
    const char* command=GetCommandLineA();g_uidEntries=WideContains(command," stock")?85000u:340000u;
    g_capacityFile=GetStdHandle(0xFFFFFFF5u);g_capacityStart=GetTickCount();
    if(WideContains(command," parent")){
        HANDLE file=CreateFileA("dist/USERCAP_R11/DriverSF_Unlimiter.ini",0x80000000u,1u,nullptr,3u,0u,nullptr);CHECK(file!=reinterpret_cast<HANDLE>(0xFFFFFFFFu));
        static char config[4097]={};U32 read=0;CHECK(ReadFile(file,config,sizeof(config),&read,nullptr));CloseHandle(file);
        g_limits=GenericParse(config,read);CHECK(g_limits.valid && g_limits.requests==320u && g_limits.models==330u && g_limits.audioModels==448u && g_limits.retained==768u && g_uidEntries==340000u && g_diagnosticLevel==1u);
        CHECK(WideStartupStorage());FullStartup();
    }
    if(WideContains(command," initialized"))Init(Address(0xFEE178u));
    if(WideContains(command," root")){
        Write32(Address(kRootPtr),0x12340000u);CHECK(!UidInstall() && !g_uidBase && g_uidColdRoot==0x12340000u);Say("UID_ROOT_REFUSED\n");ExitProcess(0);
    }
    if(WideContains(command," active")){
        Init(Address(0xFEE178u));typedef U32 (__thiscall* F)(void*,U32,U32);
        CHECK(reinterpret_cast<F>(Address(0x494390u))(reinterpret_cast<void*>(Address(0xFEE178u)),1u,2u)==0u);
        CHECK(!UidInstall() && g_uidBase==0 && WideContains(g_uidReason,"nativeNotCold"));Say("UID_ACTIVE_REFUSED\n");ExitProcess(0);
    }
    if(WideContains(command," signature")){
        const auto& v=kUidPatches[0];*reinterpret_cast<U8*>(Address(v.address))^=1;
        CHECK(!UidInstall() && !g_uidBase && WideContains(g_uidReason,"operandSignature"));Say("UID_SIGNATURE_REFUSED\n");ExitProcess(0);
    }
    if(!UidInstall()){UidLog(true,0);CHECK(false);}CHECK(UidGuards());
    CHECK(g_uidCold==(WideContains(command," initialized")?2u:1u));
    for(const auto& p:kUidPatches){const UPtr at=Address(p.address)+p.offset;const bool hooked=(p.address==0x494350u || p.address==0x494370u || p.address==0x4943B4u || p.address==0x494412u);if(!hooked)CHECK(Read32(at)==UidValue(p.kind));}
    Init(g_uidBase);CHECK(g_uidInitializations==1);UidLog(true,0);
    typedef U32 (__thiscall* RawAlloc)(void*);typedef void (__thiscall* RawFree)(void*,U32);
    CHECK(reinterpret_cast<RawAlloc>(Address(0x494350u))(reinterpret_cast<void*>(g_uidBase))==0u);
    CHECK(Read32(g_uidBase+UidValue(UidHead))==1u);
    reinterpret_cast<RawFree>(Address(0x494370u))(reinterpret_cast<void*>(g_uidBase),0u);
    CHECK(Read32(g_uidBase+UidValue(UidHead))==0u);
    g_wideFailureSink=&UidExpectedFailure;
    if(WideContains(command," badhead")){g_uidExpected="freeHeadInvalid";Write32(g_uidBase+UidValue(UidHead),0x2D1DBFDCu);Insert(0xAF1712E0u,0x2D1DBFDCu);CHECK(false);}
    if(WideContains(command," guard")){g_uidExpected="storageGuard";Write32(g_uidBase+UidBytes(),0);Insert(1,2);CHECK(false);}
    if(WideContains(command," badlink")){g_uidExpected="freeLinkInvalid";Write32(g_uidBase+UidValue(UidLinks),g_uidEntries);Insert(1,2);CHECK(false);}
    if(WideContains(command," badbucket")){g_uidExpected="bucketIndexInvalid";Write32(g_uidBase+UidValue(UidBuckets)+3u*4u,g_uidEntries);Insert(1,2);CHECK(false);}
    const U32 count=WideContains(command," full")?g_uidEntries:85002u;
    for(U32 i=0;i<count;++i)CHECK(Insert(i,0u)==i);
    CHECK(Read32(g_uidBase+UidValue(UidCount))==count);CHECK(Insert(3u,0u)==3u && Read32(g_uidBase+UidValue(UidCount))==count);
    if(WideContains(command," full")){g_uidExpected="capacityExhausted";g_uidBefore=count;Insert(g_uidEntries+1u,0u);CHECK(false);}
    CHECK(count>85000u && g_uidStockBoundary==1);
    const U32 extra=Insert(0xAF1712E0u,0x2D1DBFDCu);CHECK(extra==count);NativeConsumers(extra,0x2D1DBFDCu);
    Remove(3u,0u);CHECK(Read32(g_uidBase+UidValue(UidCount))==count);CHECK(Insert(g_uidEntries+99u,0u)==3u);
    CHECK(UidGuards());UidLog(false,1);
    Say("UID_PASS checks=");Number(g_checks);Say("\n");ExitProcess(0);
}
