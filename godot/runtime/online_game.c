#include "overlays/menu/start/08/start_08.h"
#include "hooks/online.h"
#define g_SaveCardDirectory Online_UnusedSaveDirectoryDeclaration
#include "overlays/menu/start/09/start_09.h"
#undef g_SaveCardDirectory
#include "online_wire.h"
#include "realtime_profile.h"
#include "overlays/battle/battle/03/battle_03.h"
#include "engine/area/map/map.h"
#include "engine/game/00/game_00.h"
#include "engine/party/item/item.h"
#include "game/gene.h"
#include "audio/bank.h"
#include "engine/slus/slus.h"

/* Resident formation offset table used by the native encounter builder. */
extern const Offset2 g_FormationPartyOffsets[FORMATION_COUNT * PARTY_SLOT_COUNT];

#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* The scheduler and the provider exchange copies at VBlank boundaries. */
static Bof3OnlineOutput online;
static Bof3OnlineInput inbound;
static SaveData debug_travel_save;
static int debug_travel_destination=-1;
static int debug_scene_entry=-1;
static Actor remote_actor;
static int remote_id, remote_character;
extern const u8 g_CharFootprintFlags[CHAR_ID_SLOT_COUNT];
/* Module-owned storage is stable and PSX_PACK_ADDR can represent the
 * registered native image. Never store a pointer into a temporary host vector. */
#define ONLINE_ASSET_BYTES 0x60000
__declspec(align(16)) static u8 online_assets[3][4][ONLINE_ASSET_BYTES];
static size_t online_asset_sizes[3][4];
static const u8 asset_group[7] = {0,0,0,1,1,2,3};
static const u8 asset_index[7] = {0,1,2,1,2,2,2};
extern const u8 g_PartyArchiveMembers[PARTY_ARCHIVE_COUNT][PARTY_SLOT_COUNT];
extern EMIBank g_EmiBanks[SND_BANK_COUNT];
extern u32 g_SndBankSPUAddress[SND_LAYOUT_COUNT][SND_BANK_COUNT];
extern u32 g_SndBankHeaderSize[SND_LAYOUT_COUNT][SND_BANK_COUNT];
typedef struct OnlineCharacterSound {
    u8 header[0x1020], se[24], body[0x7920];
    size_t body_bytes;
} OnlineCharacterSound;
static OnlineCharacterSound online_sounds[2][4][3];
static int guest_sound_section;
__declspec(dllexport) MOD_HELPER int bof3_online_install_sound_v1(int family, int group, int index,
        const u8* header, size_t header_bytes, const u8* se, size_t se_bytes,
        const u8* body, size_t body_bytes) {
    OnlineCharacterSound* s;
    if (family < 1 || family > 2 || group < 0 || group > 3 || index < 0 || index > 2 ||
        !header || !se || !body || header_bytes != 0x1020 || se_bytes != 24 ||
        !body_bytes || body_bytes > 0x7920) return 0;
    s = &online_sounds[family - 1][group][index];
    memcpy(s->header, header, header_bytes);
    memcpy(s->se, se, se_bytes);
    memcpy(s->body, body, body_bytes);
    s->body_bytes = body_bytes;
    return 1;
}

/* Use one of the two native character banks not occupied by the host.
 * The original battle layout reserves exactly 0x7920 bytes for each. */
static MOD_HELPER int Online_MountGuestSound(int family, int character, int section) {
    OnlineCharacterSound* s = &online_sounds[family - 1][asset_group[character]][asset_index[character]];
    int bank = section + 3;
    EMIBank* b = &g_EmiBanks[bank];
    s16 result;
    if (!s->body_bytes || s->body_bytes > g_SndBankSPUAddress[1][bank+1] - g_SndBankSPUAddress[1][bank] ||
        g_SndBankHeaderSize[1][bank] < sizeof(s->header) || b->spu_address != g_SndBankSPUAddress[1][bank]) return 0;
    SpuSetTransferMode(SPU_TRANSFER_BY_DMA);
    SsVabClose(b->vab_id);
    memcpy(MEM_PTR(u8, b->vab_header), s->header, sizeof(s->header));
    memcpy(PSX_UNPACK_ADDR(u8, b->se_records), s->se, sizeof(s->se));
    if (SsVabOpenHeadSticky(MEM_PTR(u8, b->vab_header), b->vab_id, b->spu_address) == -1) return 0;
    result = SsVabTransBodyPartly(s->body, (u32)s->body_bytes, b->vab_id);
    if (result != b->vab_id) return 0;
    while ((s16)SsVabTransCompleted(SS_IMMEDIATE) == 0) {}
    return 1;
}

__declspec(dllexport) MOD_HELPER int bof3_online_install_asset_v1(int family, int group, const u8* data, size_t bytes) {
    int i;
    u32 offset, palette;
    if (family < 0 || family >= 3 || group < 0 || group >= 4 ||
        !data || bytes < 12 || bytes > ONLINE_ASSET_BYTES) return 0;
    for (i = 0; i < 3; ++i) {
        memcpy(&offset, data + i * 4, 4);
        if (offset < 12 || offset > bytes - 8) return 0;
        memcpy(&palette, data + offset + 4, 4);
        if (palette > bytes - offset - 4) return 0;
    }
    memcpy(online_assets[family][group], data, bytes);
    online_asset_sizes[family][group] = bytes;
    return 1;
}

static MOD_HELPER u8* Online_AssetSection(int family, int character) {
    int group;
    u8* base;
    if (family < 0 || family >= 3 || character < 0 || character >= 7) return 0;
    group = asset_group[character];
    if (!online_asset_sizes[family][group]) return 0;
    base = online_assets[family][group];
    return base + ((CharacterSprites*)base)->section_offset[asset_index[character]];
}
static int enabled;
#define ONLINE_AREA_BYTES 0x28000
/* No map file paths or executable data reach this native boundary. */
#define ONLINE_CUSTOM_AREA 200
#define ONLINE_CUSTOM_CARRIER AREA_ID_CEDAR_WOODS_BEFORE_NUE
static MOD_HELPER int Online_AreaIndex(int id) { return id==0?0:id==9?1:id==23?2:id==ONLINE_CUSTOM_AREA?3:-1; }
static MOD_HELPER int Online_PhysicalArea(int id) {return id==ONLINE_CUSTOM_AREA?ONLINE_CUSTOM_CARRIER:id;}
static MOD_HELPER unsigned Online_SetupSize(int id) { return id==0?2180:id==9?328:id==23?304:0; }
#define ONLINE_MAP_SLOTS 4
static u8 online_original_area[ONLINE_MAP_SLOTS][ONLINE_AREA_BYTES];
static u8 online_modified_area[ONLINE_MAP_SLOTS][ONLINE_AREA_BYTES];
static size_t online_area_size[ONLINE_MAP_SLOTS], online_area_modified_size[ONLINE_MAP_SLOTS];
static int online_area_failed, online_area_current = -1, online_area_applied;
/* Per-cell hosted floor material IDs, never inserted into the native grid or
 * shared descriptor chains. Only the independently validated auth installer
 * writes these. The retail tile word still determines ordering and wall links. */
static u16 online_floor_material[ONLINE_MAP_SLOTS][256*256];
static u16 online_wall_material[ONLINE_MAP_SLOTS][2][256*256];
static unsigned online_floor_count[ONLINE_MAP_SLOTS];
/* Private editor entry only: derive anchor/facing from the original
 * unconditional Nue Cave -> Mount Glaus GameLocale, never Cedar defaults. */
static MOD_HELPER const GameLocale* Online_PrivateMountEntry(void) {
    const char* private_mode=getenv("BOF3_ONLINE_PLAYTEST");
    const char* selected=getenv("BOF3_ONLINE_PLAYTEST_AREA");
    const AreaLoad* bank=((AreaLoad**)g_AreaLoads)[AREA_ID_NUE_CAVE];
    int i;
    if(!private_mode||strcmp(private_mode,"1")||!selected||strcmp(selected,"23")||
       !online_area_size[Online_AreaIndex(AREA_ID_MOUNT_GLAUS)]||!bank||!bank->exits)return NULL;
    for(i=bank->last_exit;i>=0;--i){
        const GameLocale* row=&((const GameLocale*)bank->exits)[i];
        if(row->key==AREA_ID_MOUNT_GLAUS)return row;
    }
    return NULL;
}
static unsigned online_setup_counts[ONLINE_MAP_SLOTS], online_setup_sizes[ONLINE_MAP_SLOTS];
#define ONLINE_EXIT_EDITS 128
typedef struct OnlineExitEdit { u32 row,choice,area,x2,y2,facing; } OnlineExitEdit;
static OnlineExitEdit online_exit_edits[ONLINE_MAP_SLOTS][ONLINE_EXIT_EDITS];
static unsigned online_exit_counts[ONLINE_MAP_SLOTS];
typedef struct OnlineInboundEdit { u32 source,row,original,target,x2,y2,facing,threshold; } OnlineInboundEdit;
static OnlineInboundEdit online_inbound[ONLINE_EXIT_EDITS];
static unsigned online_inbound_count;
static unsigned blank_count;
static int blank_area_id=-1;
static int destination;
static u32 blank_spawn[3];
static OnlineExitEdit blank_links[ONLINE_EXIT_EDITS];
/* 4800 bytes for 9600 authored cells, below the 0x1800-byte width arena. */
static u8 blank_width[(BOF3_CUSTOM_MAX_CELLS+1)/2];
static size_t blank_width_size;
static int blank_camera_enabled;
static u32 blank_camera_bounds[4];
static int blank_settings_enabled,blank_default_rate,blank_music_cue=-1,blank_rate_seen=-1;
static unsigned blank_zone_count;
static u32 blank_zones[16][5];
typedef struct BlankSign {
    u32 x,y;
    u16 condition;
    u8 lengths[3],lines[3][30];
} BlankSign;
static BlankSign blank_signs[32];
static unsigned blank_sign_count;
static int blank_sign_prompt=-1,blank_sign_released;
static int online_exit_pending=-1;
static int online_exit_threshold=0;
static u32 online_exit_x,online_exit_y;
/* Logical IDs are used only at the ONLINE boundary. Native scenario,
 * archive slots, encounter tables and live SaveData use physical 0..199.
 * A pending authorized destination wins over the resident carrier identity. */
static MOD_HELPER int Online_LogicalCurrent(void) {
    if(g_GameAreaId==ONLINE_CUSTOM_CARRIER&&online_area_current==ONLINE_CUSTOM_AREA&&online_area_applied)return ONLINE_CUSTOM_AREA;
    return g_GameAreaId;
}
static MOD_HELPER int Online_LogicalTarget(int physical) {
    if(physical!=ONLINE_CUSTOM_CARRIER||!Online_InField())return physical;
    if(online_exit_pending>=0)return online_exit_pending==ONLINE_CUSTOM_AREA?ONLINE_CUSTOM_AREA:physical;
    if(online.phase==BOF3_ONLINE_LOADING)return destination==ONLINE_CUSTOM_AREA?ONLINE_CUSTOM_AREA:physical;
    return online.area==ONLINE_CUSTOM_AREA&&online_area_current==ONLINE_CUSTOM_AREA?ONLINE_CUSTOM_AREA:physical;
}
static MOD_HELPER int Online_CustomAreaInstalled(int id) {
    return id==ONLINE_CUSTOM_AREA&&blank_area_id==id&&blank_count&&online_area_size[3];
}
MOD_HELPER int Online_ForceCarrierReload(u16 physical) {
    return Online_InField()&&physical==ONLINE_CUSTOM_CARRIER&&Online_LogicalTarget(physical)!=online_area_current;
}
static MOD_HELPER void Online_ClearExitEdits(void) {
    blank_count=0;blank_width_size=0;blank_area_id=-1;blank_camera_enabled=0;blank_settings_enabled=0;blank_zone_count=0;blank_music_cue=-1;blank_rate_seen=-1;blank_sign_count=0;blank_sign_prompt=-1;blank_sign_released=0;
    memset(online_exit_counts,0,sizeof(online_exit_counts));online_inbound_count=0;
    online_exit_pending=-1;online_exit_threshold=0;
}
__declspec(dllexport) MOD_HELPER int bof3_online_install_area_v2(int id,const u8* original,size_t size,const u8* modified,size_t modified_size) {
    int index;
    if(online.phase!=BOF3_ONLINE_AUTH)return 0;
    if(id==-1){memset(online_floor_count,0,sizeof(online_floor_count));memset(online_floor_material,0,sizeof(online_floor_material));memset(online_wall_material,0,sizeof(online_wall_material));memset(online_area_size,0,sizeof(online_area_size));memset(online_area_modified_size,0,sizeof(online_area_modified_size));memset(online_setup_counts,0,sizeof(online_setup_counts));memset(online_setup_sizes,0,sizeof(online_setup_sizes));Online_ClearExitEdits();online_area_failed=0;online_area_current=-1;online_area_applied=0;return 1;}
    if(Online_AreaIndex(id)<0||!original||!modified||size<0x30||size>ONLINE_AREA_BYTES||modified_size<size||modified_size>ONLINE_AREA_BYTES)return 0;
    index=Online_AreaIndex(id);
    memcpy(online_original_area[index],original,size);
    memcpy(online_modified_area[index],modified,modified_size);
    online_area_modified_size[index]=modified_size;
    online_area_size[index]=size;
    return 1;
}

__declspec(dllexport) MOD_HELPER int bof3_online_install_floor_v1(int area,const u32* edits,size_t count) {
    const int index=Online_AreaIndex(area);
    unsigned i,w,h,x,y,material,side,raw;
    if(online.phase!=BOF3_ONLINE_AUTH||index<0||!online_area_size[index]||!edits||!count||count>(area==ONLINE_CUSTOM_AREA?3*BOF3_CUSTOM_MAX_CELLS:4096))return 0;
    w=online_modified_area[index][0];h=online_modified_area[index][1];
    if(w<3||h<3||count>3u*(w-2)*(h-2))return 0;
    memset(online_floor_material[index],0,sizeof(online_floor_material[index]));
    memset(online_wall_material[index],0,sizeof(online_wall_material[index]));
    for(i=0;i<count;++i){
        u16* dest;
        x=edits[i*3]&255u;side=edits[i*3]>>8;y=edits[i*3+1];raw=edits[i*3+2];material=raw&0x7ffu;
        if(x<1||x>=w-1||y<1||y>=h-1||material<1u+128u*index||material>(area==ONLINE_CUSTOM_AREA?2047u:128u+128u*index)||side>2||(raw&~(0x7ffu|0x40004000u|BOF3_WALL_SUPPRESS_FLAG))||(side&&(raw&0x4000u))||((raw&BOF3_WALL_SUPPRESS_FLAG)&&(side!=2||area!=ONLINE_CUSTOM_AREA||(raw&0x40004000u))))return 0;
        dest=side?&online_wall_material[index][side-1][y*w+x]:&online_floor_material[index][y*w+x];
        if(*dest)return 0;
        *dest=(u16)(material|((raw&0x40000000u)?(side?0x4000u:0x8000u):0)|(side?0:(raw&0x4000u))|((raw&BOF3_WALL_SUPPRESS_FLAG)?0x8000u:0));
    }
    online_floor_count[index]=(unsigned)count;
    return 1;
}
/* Source-verified setup array bounds in mcneil.c and payload.c. All bytes
 * must agree with the local disc before any edited record can be selected. */
#define ONLINE_SETUP_BYTES 2180
#define ONLINE_SETUP_EDITS 128
typedef struct OnlineSetupEdit { u32 offset,x2,y2; } OnlineSetupEdit;
static OnlineSetupEdit online_setup_edits[ONLINE_MAP_SLOTS][ONLINE_SETUP_EDITS];
static const u8* online_setup_active;
static unsigned online_setup_active_size;
__declspec(dllexport) MOD_HELPER int bof3_online_install_setup_v1(int id,const u8* source,size_t bytes,const u32* edits,size_t count) {
    unsigned i,j,index,n;
    if(online.phase!=BOF3_ONLINE_AUTH || Online_AreaIndex(id)<0 || count>ONLINE_SETUP_EDITS)return 0;
    index=Online_AreaIndex(id);
    online_setup_counts[index]=online_setup_sizes[index]=0;
    if(!bytes&&!count)return 1;
    if(id<0||id>=AREA_COUNT)return 0; // No native setup stream exists for logical AREA200.
    n=Online_SetupSize(id);
    if(bytes!=n || !source || (count&&!edits) || !g_AreaLoads[id] || !((AreaLoad**)g_AreaLoads)[id]->setup_stream ||
       memcmp(((AreaLoad**)g_AreaLoads)[id]->setup_stream,source,n))return 0;
    for(i=0;i<count;i++){
        u32 offset=edits[3*i],x2=edits[3*i+1],y2=edits[3*i+2];
        unsigned type;
        if(offset>=n)return 0;
        type=source[offset]>>4;
        if((type!=1&&type!=9)||offset+(type==1?16:13)>n||x2<2||y2<2||
           x2>2u*(online_original_area[index][0]-2)||y2>2u*(online_original_area[index][1]-2))return 0;
        for(j=0;j<i;j++)if(online_setup_edits[index][j].offset==offset)return 0;
        online_setup_edits[index][i]=(OnlineSetupEdit){offset,x2,y2};
    }
    online_setup_sizes[index]=n;
    online_setup_counts[index]=(unsigned)count;
    return 1;
}
/* The worker independently derived the expected original link/choice words
 * from its local disc. Verify the compiled native row before installation.
 * Stored destinations are semantic half-cell coordinates only. */
__declspec(dllexport) MOD_HELPER int bof3_online_install_exit_v1(int id,const u32* edits,size_t count) {
    int index=Online_AreaIndex(id);
    const AreaLoad* bank;
    unsigned i,j;
    if(online.phase!=BOF3_ONLINE_AUTH||index<0||id<0||id>=AREA_COUNT||!online_area_size[index]||!edits||!count||count>ONLINE_EXIT_EDITS)return 0;
    bank=((AreaLoad**)g_AreaLoads)[id];
    online_exit_counts[index]=0;
    if(!bank||!bank->exits)return 0;
    for(i=0;i<count;++i){
        const u32* e=edits+13*i;
        const GameLocale* link;
        unsigned facing;
        if(e[0]>bank->last_exit||Online_AreaIndex(e[2])<0||e[3]<2||e[3]>509||e[4]<2||e[4]>509||e[5]>7)return 0;
        link=&((const GameLocale*)bank->exits)[e[0]];
        if(memcmp(link,e+7,sizeof(*link)))return 0;
        facing=link->type;
        if(link->key==0xffff){
            const GameLocaleChoice* choice;
            if(!bank->exit_counts||!bank->exit_lists||e[6]!=bank->exit_counts[link->index]||e[1]>e[6])return 0;
            choice=&((const GameLocaleChoice**)bank->exit_lists)[link->index][e[1]];
            if(memcmp(choice,e+10,sizeof(*choice)))return 0;
            facing=choice->facing;
        }else if(e[1]!=0xffffffffu)return 0;
        if(facing>7)return 0;
        for(j=0;j<i;++j)if(online_exit_edits[index][j].row==e[0]&&online_exit_edits[index][j].choice==e[1])return 0;
        online_exit_edits[index][i]=(OnlineExitEdit){e[0],e[1],e[2],e[3],e[4],e[5]};
    }
    online_exit_counts[index]=(unsigned)count;
    return 1;
}

/* The worker independently verified the native source row from the local
 * archive and the effective destination. Keep separate from hosted slots. */
__declspec(dllexport) MOD_HELPER int bof3_online_install_inbound_v1(const u32* edits,size_t count) {
    unsigned i,j;
    if(online.phase!=BOF3_ONLINE_AUTH||!edits||!count||count>ONLINE_EXIT_EDITS||!Online_CustomAreaInstalled(ONLINE_CUSTOM_AREA))return 0;
    online_inbound_count=0;
    for(i=0;i<count;++i){
        const u32* e=edits+8*i;
        int index=Online_AreaIndex(e[0]);
        if(e[0]>=AREA_COUNT||e[1]>255||e[2]>=AREA_COUNT||e[3]!=ONLINE_CUSTOM_AREA||
           (index>=0&&online_area_size[index])||e[4]<2||e[4]>509||e[5]<2||e[5]>509||e[6]>7||e[7]>1)return 0;
        for(j=0;j<i;++j)if(online_inbound[j].source==e[0]&&online_inbound[j].row==e[1])return 0;
        online_inbound[i]=(OnlineInboundEdit){e[0],e[1],e[2],e[3],e[4],e[5],e[6],e[7]};
    }
    online_inbound_count=(unsigned)count;
    return 1;
}

__declspec(dllexport) MOD_HELPER int bof3_online_install_blank_v1(int id,const u32* spawn,const u32* links,size_t count,const u8* width,size_t size) {
    unsigned i,j,pending=0xffffffffu,alternatives=0;
    const int index=Online_AreaIndex(id);
    if(online.phase!=BOF3_ONLINE_AUTH||(id!=9&&id!=ONLINE_CUSTOM_AREA)||(blank_count&&blank_area_id!=id)||index<0||!online_area_size[index]||!spawn||!links||!width||
       !count||count>ONLINE_EXIT_EDITS||size!=((size_t)online_modified_area[index][0]*online_modified_area[index][1]+1)/2||size>sizeof(blank_width)||spawn[2]>7)return 0;
    memcpy(blank_spawn,spawn,sizeof(blank_spawn));
    memset(blank_width,0,sizeof(blank_width));
    memcpy(blank_width,width,size);blank_width_size=size;
    for(i=0;i<count;i++){
        const u32* e=links+6*i;
        unsigned x=e[0]&255u,encoded=e[0]>>8,cell=(e[1]<<8)|x,tag;
        if(x<1||x>=online_modified_area[index][0]-1u||e[1]<1||e[1]>=online_modified_area[index][1]-1u||(e[2]>=AREA_COUNT&&e[2]!=ONLINE_CUSTOM_AREA)||(e[5]&~0x137u)||((e[5]&0x30u)&&id!=ONLINE_CUSTOM_AREA)||((e[5]&0x100u)&&((e[2]>=AREA_COUNT&&!(id==ONLINE_CUSTOM_AREA&&e[2]==ONLINE_CUSTOM_AREA))||(!(e[5]&1)&&!(id==ONLINE_CUSTOM_AREA&&e[2]<AREA_COUNT)))))return 0;
        if(pending!=0xffffffffu&&pending!=cell)return 0;
        for(j=0;j<i;++j)if((blank_links[j].row&255u)==x&&blank_links[j].choice==e[1]&&
            ((blank_links[j].row>>8)==0||blank_links[j].row==e[0]))return 0;
        if(encoded){
            tag=encoded-1;
            if(tag>=0x4000u||((tag>>8)&31)>=20||(tag&255)>=64||++alternatives>8)return 0;
            pending=cell;
        }else{pending=0xffffffffu;alternatives=0;}
        blank_links[i]=(OnlineExitEdit){e[0],e[1],e[2],e[3],e[4],e[5]};
    }
    if(pending!=0xffffffffu)return 0;
    blank_count=(unsigned)count;blank_area_id=id;
    return 1;
}
__declspec(dllexport) MOD_HELPER int bof3_online_install_blank_settings_v1(int id,const u32* config,size_t words) {
    unsigned i,j,count,music;
    int cue=-1,index=Online_AreaIndex(id);
    if(online.phase!=BOF3_ONLINE_AUTH||id!=blank_area_id||index<0||!blank_count||!config||words<2||(words-2)%5||words>82||config[0]>6)return 0;
    music=config[1];
    if(music!=0xffffffffu){
        const EncounterZone* original;
        if(music!=1&&music!=9&&music!=10&&music!=23)return 0;
        original=(const EncounterZone*)g_EncounterZones[music];
        if(original->pick||original->seed>=BGM_TRACK_COUNT)return 0;
        cue=original->seed;
    }
    count=(unsigned)(words-2)/5;
    for(i=0;i<count;++i){
        const u32* z=config+2+5*i;
        if(!z[0]||!z[1]||z[0]>z[2]||z[1]>z[3]||z[2]>=online_modified_area[index][0]-1u||z[3]>=online_modified_area[index][1]-1u||z[4]>6)return 0;
        for(j=0;j<i;++j){
            const u32* t=config+2+5*j;
            if(z[0]<=t[2]&&z[2]>=t[0]&&z[1]<=t[3]&&z[3]>=t[1])return 0;
        }
    }
    for(i=0;i<count;++i)memcpy(blank_zones[i],config+2+5*i,5*sizeof(u32));
    blank_default_rate=(int)config[0];blank_music_cue=cue;blank_zone_count=count;blank_rate_seen=-1;blank_settings_enabled=1;
    return 1;
}
/* DrawOTag presents the previously built frame after the boot-loop serial
 * increments. This also works for cached floor primitives, not just quads
 * constructed on every tick. */
__declspec(dllexport) MOD_HELPER u32 bof3_online_palette_tick_v1(void) {
    return g_FrameCount ? (u32)g_FrameCount-1u : 0u;
}
__declspec(dllexport) MOD_HELPER int bof3_online_install_blank_signs_v1(int id,const u8* records,size_t bytes) {
    unsigned count,i,j;
    const int index=Online_AreaIndex(id);
    if(online.phase!=BOF3_ONLINE_AUTH||id!=blank_area_id||index<0||!blank_count||!records||!bytes||bytes%108||bytes>32*108)return 0;
    count=(unsigned)bytes/108;
    memset(blank_signs,0,sizeof(blank_signs));
    for(i=0;i<count;++i){
        const u8* r=records+108*i;
        BlankSign* sign=&blank_signs[i];
        u32 len,condition;
        unsigned line=0,col=0,visible=0;
        memcpy(&sign->x,r,4);memcpy(&sign->y,r+4,4);memcpy(&len,r+8,4);memcpy(&condition,r+104,4);
        if(condition>0x4002u)return 0;
        sign->condition=condition?(u16)(condition-1u):0x4001u;
        if(sign->condition!=0x4000u&&sign->condition!=0x4001u&&
           (sign->condition>=0x4000u||((sign->condition>>8)&31)>=20||(sign->condition&255)>=64))return 0;
        if(!sign->x||sign->x>=online_modified_area[index][0]-1u||!sign->y||sign->y>=online_modified_area[index][1]-1u||!len||len>92)return 0;
        for(j=0;j<i;++j)if(blank_signs[j].x==sign->x&&blank_signs[j].y==sign->y)return 0;
        for(j=0;j<len;++j){
            u8 ch=r[12+j],glyph=ch;
            if(ch==10){if(!visible||line>=2)return 0;sign->lengths[line++]=(u8)col;col=0;visible=0;continue;}
            if(col>=30||ch<32||ch>126||!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789 ?!.,-:'()",ch))return 0;
            if(ch!=32)visible=1;
            switch(ch){
                case ' ':glyph=STRING_SPACE;break;
                case '?':glyph=STRING_QUESTION;break;
                case '!':glyph=STRING_EXCLAMATION;break;
                case '.':glyph=STRING_PERIOD;break;
                case ',':glyph=STRING_COMMA;break;
                case '-':glyph=STRING_HYPHEN;break;
                case ':':glyph=STRING_FULLWIDTH_COLON;break;
                case 39:glyph=STRING_APOSTROPHE;break;
                case '(':glyph=STRING_LPAREN;break;
                case ')':glyph=STRING_RPAREN;break;
            }
            sign->lines[line][col++]=glyph;
        }
        if(!visible)return 0;
        sign->lengths[line]=(u8)col;
        for(j=len;j<92;++j)if(r[12+j])return 0;
    }
    blank_sign_count=count;blank_sign_prompt=-1;blank_sign_released=0;
    return 1;
}
MOD_HELPER int Online_BlankActive(void) {
    return blank_count&&Online_InField()&&g_GameAreaId==Online_PhysicalArea(blank_area_id)&&online_area_current==blank_area_id&&online_area_applied;
}
MOD_HELPER void Online_SourceEffectReceipt(const u8* record) {
    static u32 seen[128];static unsigned count;
    const uintptr_t address=(uintptr_t)record,base=(uintptr_t)AREA_MAP_BYTES;
    if(blank_area_id!=ONLINE_CUSTOM_AREA||!Online_BlankActive()||!getenv("BOF3_M5_AREA_AUDIT")||address<base||address-base>=0x28000u)return;
    const u32 offset=(u32)(address-base);unsigned i;
    for(i=0;i<count;++i)if(seen[i]==offset)return;
    if(count>=128)return;
    seen[count++]=offset;
    printf("M5_SOURCE_EFFECT_DRAW offset=%u op=%u count=%u color=%u\n",(unsigned)offset,(unsigned)record[3],(unsigned)record[2],record[3]==33?0u:(unsigned)(record[4]|(record[5]<<8)));fflush(stdout);
}
__declspec(dllexport) MOD_HELPER int bof3_online_install_camera_v1(int id,const u32* bounds,size_t words) {
    const int index=Online_AreaIndex(id);
    if(online.phase!=BOF3_ONLINE_AUTH||id!=blank_area_id||index<0||!blank_count||!bounds||words!=4||
       !bounds[0]||!bounds[1]||bounds[0]>bounds[2]||bounds[1]>bounds[3]||
       bounds[2]>=online_modified_area[index][0]-1u||bounds[3]>=online_modified_area[index][1]-1u)return 0;
    memcpy(blank_camera_bounds,bounds,sizeof(blank_camera_bounds));blank_camera_enabled=1;return 1;
}
MOD_HELPER int Online_CameraTarget(s32* x,s32* y,int init) {
    s32 lx,ly,hx,hy;
    if(!blank_camera_enabled||!Online_BlankActive()||(!init&&g_GameMode==GAME_MODE_BATTLE))return 0;
    lx=(s32)blank_camera_bounds[0]<<16;ly=(s32)blank_camera_bounds[1]<<16;
    hx=(s32)blank_camera_bounds[2]<<16;hy=(s32)blank_camera_bounds[3]<<16;
    if(*x<lx)*x=lx;else if(*x>hx)*x=hx;
    if(*y<ly)*y=ly;else if(*y>hy)*y=hy;
    return 1;
}
MOD_HELPER int Online_CameraHeight(s16* height) {
    s32 x=(0x7fff-(s32)g_AreaCameraX)*256,y=(0x8000-(s32)g_AreaCameraY)*256;
    if(!Online_CameraTarget(&x,&y,0))return 0;
    *height=Area_HeightSample(x,y);return 1;
}
MOD_HELPER void Online_CameraReceipt(void) {
    static s32 last_px=-1,last_py=-1,last_x=-1,last_y=-1;
    s32 x=(0x7fff-(s32)g_AreaCameraX)*256,y=(0x8000-(s32)g_AreaCameraY)*256;
    s32 target_x=g_AreaScrollTargetX,target_y=g_AreaScrollTargetY;
    if(!getenv("BOF3_M5_CAMERA_AUDIT")||!Online_BlankActive()||g_GameMode==GAME_MODE_BATTLE)return;
    Online_CameraTarget(&target_x,&target_y,0);
    if(last_px==g_AreaScrollTargetX&&last_py==g_AreaScrollTargetY&&last_x==x&&last_y==y)return;
    last_px=g_AreaScrollTargetX;last_py=g_AreaScrollTargetY;last_x=x;last_y=y;
    printf("M5_CAMERA_CENTER target=%d,%d limited=%d,%d center=%d,%d height=%d\n",
           last_px,last_py,target_x,target_y,x,y,(int)g_AreaCameraHeight);
    fflush(stdout);
}
MOD_HELPER int Online_BlankEncounterRate(s32 x,s32 y) {
    unsigned i;
    if(!Online_BlankActive()){blank_rate_seen=-1;return -1;}
    if(!blank_settings_enabled)return g_EncounterZones[9][0].rate;
    for(i=0;i<blank_zone_count;++i){
        const u32* z=blank_zones[i];
        if((u32)x>=z[0]&&(u32)x<=z[2]&&(u32)y>=z[1]&&(u32)y<=z[3])return (int)z[4];
    }
    return blank_default_rate;
}
MOD_HELPER int Online_BlankEncounterChanged(s32 rate) {
    if(!blank_settings_enabled||rate<0||rate==blank_rate_seen)return 0;
    blank_rate_seen=rate;
    printf("M5_ENCOUNTER_RATE %d\n",rate);
    return 1;
}
MOD_HELPER int Online_BlankMusic(s32 area) {
    if(!Online_InField()||!blank_count||Online_LogicalTarget(area)!=blank_area_id)return -1;
    if(!blank_settings_enabled||blank_music_cue<0)return g_EncounterZones[9][0].seed;
    if(blank_music_cue>=0)printf("M5_FIELD_CUE_REFERENCE %d\n",blank_music_cue);
    return blank_music_cue;
}
MOD_HELPER int Online_BlankLink(s32 x,s32 y) {
    unsigned i;
    if(!Online_BlankActive())return 0;
    for(i=0;i<blank_count;++i){
        const OnlineExitEdit* e=&blank_links[i];
        if((e->row&255u)!=(u32)x||e->choice!=(u32)y)continue;
        if((e->row>>8)&&!Area_TestCondition((s32)((e->row>>8)-1)))continue;
        g_GameEntryAreaId=(u16)Online_PhysicalArea(e->area);
        g_GameEntryPosX=e->x2<<15;g_GameEntryPosY=e->y2<<15;g_GameEntryFacing=(u8)(e->facing&0x37u);
        online_exit_threshold=(e->facing&0x100u)!=0;
        online_exit_pending=(int)e->area;online_exit_x=g_GameEntryPosX;online_exit_y=g_GameEntryPosY;
        printf("M5_BLANK_LINK source=%d x=%d y=%d target=%u x2=%u y2=%u\n",blank_area_id,x,y,e->area,e->x2,e->y2);fflush(stdout);
        return 1;
    }
    return 0;
}
/* Called only after the native scanner selected the original trigger and
 * first matching flag branch (or its actual fallback). Change its destination,
 * not trigger matching, script conditions, entry music or request sequencing. */
MOD_HELPER void Online_OverrideAreaExit(int row,int choice) {
    const int logical=Online_LogicalCurrent(),index=Online_AreaIndex(logical);
    unsigned i;
    if(online.phase!=BOF3_ONLINE_READY)return;
    for(i=0;i<online_inbound_count;++i){
        const OnlineInboundEdit* e=&online_inbound[i];
        if(e->source!=(u32)logical||e->row!=(u32)row||choice!=-1)continue;
        /* Only redirect the actual resolved original entry; never shadow
         * another source row, flag branch, scenario or offline travel. */
        if(g_GameEntryAreaId!=e->original||g_GameEntryPosX!=(e->x2<<15)||g_GameEntryPosY!=(e->y2<<15)||g_GameEntryFacing!=e->facing)return;
        g_GameEntryAreaId=(u16)Online_PhysicalArea(e->target);
        online_exit_pending=(int)e->target;online_exit_threshold=(int)e->threshold;
        online_exit_x=g_GameEntryPosX;online_exit_y=g_GameEntryPosY;
        if(getenv("BOF3_M5_AREA_AUDIT")){
            printf("M5_INBOUND_LINK source=%u row=%d original=%u target=%u x2=%u y2=%u facing=%u\n",e->source,row,e->original,e->target,e->x2,e->y2,e->facing);fflush(stdout);
        }
        return;
    }
    if(index<0||!online_area_applied||online_area_current!=logical)return;
    for(i=0;i<online_exit_counts[index];++i){
        const OnlineExitEdit* e=&online_exit_edits[index][i];
        if(e->row!=(u32)row||e->choice!=(u32)choice)continue;
        g_GameEntryAreaId=(u16)Online_PhysicalArea(e->area);
        g_GameEntryPosX=e->x2<<15;
        g_GameEntryPosY=e->y2<<15;
        g_GameEntryFacing=(u8)e->facing;
        online_exit_threshold=0;
        online_exit_pending=(int)e->area;online_exit_x=g_GameEntryPosX;online_exit_y=g_GameEntryPosY;
        if(getenv("BOF3_M5_AREA_AUDIT")){
            printf("M5_EXIT_OVERRIDE source=%u row=%d branch=%d target=%u x2=%u y2=%u facing=%u\n",
                   (unsigned)g_GameAreaId,row,choice,(unsigned)e->area,(unsigned)e->x2,(unsigned)e->y2,(unsigned)e->facing);
            fflush(stdout);
        }
        return;
    }
}
MOD_HELPER void Online_SetupStreamBegin(const u8* script) {
    unsigned id=g_GameAreaId;
    online_setup_active=NULL;online_setup_active_size=0;
    if(!Online_InField()||Online_AreaIndex(id)<0||!script||!g_AreaLoads[id]||
       ((AreaLoad**)g_AreaLoads)[id]->setup_stream!=script)return;
    online_setup_active=script;
    online_setup_active_size=Online_SetupSize(id);
}
MOD_HELPER void Online_SetupStreamEnd(void) {online_setup_active=NULL;online_setup_active_size=0;}
MOD_HELPER u8* Online_OverrideSetupRecord(u8* script,u8* scratch) {
    int index=Online_AreaIndex(Online_LogicalCurrent()); unsigned i,offset,type,n,xfield,yfield;
    uintptr_t p=(uintptr_t)script,b=(uintptr_t)online_setup_active;
    if(index<0||!b||p<b||p-b>=online_setup_active_size)return script;
    offset=(unsigned)(p-b);type=script[0]>>4;
    if(type!=1&&type!=9)return script;
    n=type==1?16:13;
    if(offset+n>online_setup_active_size)return script;
    if(getenv("BOF3_M5_SETUP_AUDIT"))
        fprintf(stderr,"M5_SETUP_NATIVE area=%u scenario=%u offset=%u type=%u scene=%u x2=%u y2=%u\n",
          g_GameAreaId,(unsigned)g_ScenarioState.scenario_id,offset,type,(script[1]<<8)|script[2],
          2u*script[type==1?7:5]+(script[type==1?6:4]!=0),2u*script[type==1?9:7]+(script[type==1?8:6]!=0));
    if(!online_area_applied||online_setup_sizes[index]!=online_setup_active_size)return script;
    for(i=0;i<online_setup_counts[index];i++){
        const OnlineSetupEdit* e=&online_setup_edits[index][i];
        if(e->offset!=offset)continue;
        xfield=type==1?7:5;yfield=type==1?9:7;
        memcpy(scratch,script,n);
        scratch[xfield]=(u8)(e->x2/2);scratch[xfield-1]=(u8)((e->x2&1)?1:0);
        scratch[yfield]=(u8)(e->y2/2);scratch[yfield-1]=(u8)((e->y2&1)?1:0);
        return scratch;
    }
    return script;
}
MOD_HELPER void Online_SetupRecordDone(const u8* original,const u8* actual,int slot) {
    if(original==actual||!getenv("BOF3_M5_SETUP_AUDIT")||slot<0||slot>=ACTOR_COUNT)return;
    const Actor* a=&g_Actors[slot];
    fprintf(stderr,"M5_SETUP_MOVED area=%u offset=%u slot=%d present=%u x2=%u y2=%u\n",
      g_GameAreaId,(unsigned)((uintptr_t)original-(uintptr_t)online_setup_active),slot,
      !!(a->header.flags&ACTOR_FLAG_IN_USE),(unsigned)a->pos.x.fixed>>15,(unsigned)a->pos.y.fixed>>15);
}

static int setup_stage, setup_character, setup_release, setup_preview_loading;
static int reset_requested;
static int32_t spawn_x, spawn_y;
static int travel_authorized;
static int prompt_peer;
static int prompt_battle;
static int input_released;
static u16 field_pad;
static int field_pad_suppressed;
static int battle_saved, battle_had_guest;
static SaveData before_battle, last_complete_battle, pending_battle_save;
static int save_wait_sequence, save_ack_sequence, last_saved_round, final_save_published, defeat_recovery;
static int rt_intro_legacy;
static u8 guest_item_ids[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static u8 guest_item_counts[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static u8 host_item_ids[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static u8 host_item_counts[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static int guest_inventory_active, round_applying;
static void EncodeOnlineSave(SaveData* data,int kind,int round,int shared);
static void PublishBattleSave(int final);

static int guest_offer, guest_joined, guest_departed;
static int guest_spawned, battle_revision, battle_template_ready;
static int battle_pad_overridden, private_auto_attack, private_gene_reload;
static int resolved_round;
static Bof3OnlineChoice resolved_choices[2];
static u32 round_random_events[ONLINE_BATTLE_RANDOM_EVENT_COUNT];
static u8 round_item_ids[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static u8 round_item_counts[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
static Equipment round_equipment[2];
static PadState starter_pad;
static u16 replica_previous_pad;
static u16 replica_local_masks[INPUT_SLOT_COUNT];
static u8 replica_local_message_speed;
static PartyMember guest_template;
static Character guest_profile;
static u32 guest_genes;
static u32 guest_learned[ABILITY_FLAG_WORDS],host_learned[ABILITY_FLAG_WORDS];
static u8 guest_stock[ABILITY_STOCK_SLOT_COUNT],host_stock[ABILITY_STOCK_SLOT_COUNT];
static BattleEffect guest_effect_template;
static WorldPos solo_battle_anchor;
static FormationPos guest_formation[2];
static int guest_admission_rejected;
static Bof3OnlinePose battle_origin;
static int enemy_ids[BATTLE_ENEMY_SLOT_COUNT];

typedef struct OnlineEnemyCheckpoint {
    Stats stats;
    BattleTurn turn;
    WorldPos pos;
    u16 hp, ap, status;
    u8 active, identified, choice_ai, triggered_events;
    s8 multipliers[ENEMY_STAT_MULTIPLIER_COUNT];
    u8 berserk, focus, meditation;
} OnlineEnemyCheckpoint;

/* The native loader reconstructs sprites, scripts and pointers from local media.
 * The checkpoint contains only encounter records and live combat values. */
typedef struct OnlineBattleCheckpoint {
    s32 revision, area, realtime_mode;
    Bof3OnlinePose origin;
    AreaEncounterPlacement placement;
    FormationPos formation[2];
    EncounterEnemy roster[BATTLE_ENEMY_SLOT_COUNT];
    s32 camera_x, camera_y, camera_height, encounter_height;
    u32 round;
    BattleOutcome outcome;
    u8 scroll, preemptive, action_lock, host_archive;
    Character leader, guest;
    BattleTurn leader_turn;
    s8 leader_multipliers[BATTLER_STAT_MULTIPLIER_COUNT];
    u8 leader_charge, leader_status, leader_focus, leader_meditation;
    OnlineEnemyCheckpoint enemies[BATTLE_ENEMY_SLOT_COUNT];
    u8 item_ids[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
    u8 item_counts[ITEM_STANDARD_CATEGORY_COUNT][INV_SLOTS_PER_CATEGORY];
    u32 found_genes, guest_genes;
    u32 host_learned[ABILITY_FLAG_WORDS],guest_learned[ABILITY_FLAG_WORDS];
    u8 host_stock[ABILITY_STOCK_SLOT_COUNT],guest_stock[ABILITY_STOCK_SLOT_COUNT];
    u8 ability_cursors[PARTY_SLOT_COUNT][BATTLE_ABILITY_CURSOR_COLS];
    u8 item_category, item_page, item_cursor;
    u8 host_message_speed;
    u16 host_input_masks[INPUT_SLOT_COUNT];
    u32 rt_state_count,rt_state[BOF3_ONLINE_REPLAY_SETUP_WORDS-1024];
} OnlineBattleCheckpoint;

DECOMP_STATIC_ASSERT(OnlineBattleCheckpoint_fits_wire,
    sizeof(OnlineBattleCheckpoint) <= BOF3_ONLINE_REPLAY_SETUP_WORDS * sizeof(int32_t));

enum {
    ONLINE_FRAME_EMI_READY = 1,
    ONLINE_FRAME_DISPATCH = 2,
    ONLINE_FRAME_VOICE_BUSY = 4,
    ONLINE_FRAME_ROUND_START = 8,
    ONLINE_FRAME_ROUND_END = 16,
    ONLINE_FRAME_RESULT = 32,
    ONLINE_FRAME_REALTIME = 64
};

static OnlineBattleCheckpoint checkpoint;
static Bof3OnlineBattleFrame recorded_frame;
static Bof3OnlineBattleFrame replica_frames[BOF3_ONLINE_REPLAY_WINDOW];
static int replica_pending, replica_running, replica_ready, replica_abort, replica_outcome;
static int replica_received, recording_frame, replica_frame_active;
static int hold_battle_presentation;
static unsigned held_battle_presentations;
static int rt_snapshot_pending,rt_trace_running;
static int rt_save_sequence;
static u32 rt_save_hash,rt_last_save_tick,rt_journal_hash;
static SaveData rt_pending_save;
static MOD_HELPER void PublishRealtimeCheckpoint(void);
static u32 rt_guest_command[BOF3_ONLINE_RT_INTENT_WORDS],rt_sent_sequence;
static u32 rt_replica_actions[2][4],rt_replica_enemy[BOF3_ONLINE_RT_ENEMIES],rt_expected_hash;
extern int OnlineRt_ApplyIntent(u32 actor_id,u32 key,u32 target_id,u32 selector);
extern u32 OnlineRt_ActorId(unsigned slot);
extern u32 OnlineRt_Tick(void);
extern int OnlineRt_BindRemote(u32 epoch,u32 peer);
extern int OnlineRt_RemoteIntent(u32 peer,const u32 words[7]);

static u32 replica_frame_flags;
static u32 replica_round_boundary;
static EncounterEnemy encounter_roster[BATTLE_ENEMY_SLOT_COUNT];
static AreaEncounterPlacement encounter_placement;

DECOMP_STATIC_ASSERT(OnlineCharacterProfile_fits_wire,
    sizeof(Character) + sizeof(u32) + 2*sizeof(guest_item_ids) + sizeof(guest_learned) + sizeof(guest_stock) == BOF3_ONLINE_PROFILE_WORDS * sizeof(int32_t));

static MOD_HELPER int ReadGuestProfile(const int32_t* profile) {
    const u8* ability;
    int i;
    memcpy(&guest_profile, profile, sizeof(guest_profile));
    memcpy(&guest_genes, profile + sizeof(Character) / sizeof(int32_t), sizeof(guest_genes));
    guest_genes &= (1u << GENE_ID_COUNT) - 1;
    memcpy(guest_item_ids,profile+42,sizeof(guest_item_ids));
    memcpy(guest_item_counts,profile+42+sizeof(guest_item_ids)/4,sizeof(guest_item_counts));
    memcpy(guest_learned,profile+298,sizeof(guest_learned));
    memcpy(guest_stock,profile+298+ABILITY_FLAG_WORDS,sizeof(guest_stock));
    if (guest_profile.character_id > CHAR_ID_PECO || !Online_AssetSection(1, guest_profile.character_id) ||
        !Online_AssetSection(2, guest_profile.character_id) ||
        guest_profile.level == 0 || guest_profile.level > 99 ||
        guest_profile.hp > guest_profile.stats.max_hp || guest_profile.ap > guest_profile.stats.max_ap ||
        (guest_profile.master_id >= MASTER_COUNT && guest_profile.master_id != GAME_NONE) ||
        guest_profile.equip.weapon >= WEAPON_COUNT || guest_profile.equip.shield >= ARMOR_COUNT ||
        guest_profile.equip.helmet >= ARMOR_COUNT || guest_profile.equip.armor >= ARMOR_COUNT) return 0;
    for (i = 0; i < CHARACTER_ACCESSORY_COUNT; ++i)
        if (guest_profile.equip.accessories[i] >= ACCESSORY_COUNT) return 0;
    ability = (const u8*)&guest_profile.abilities;
    for (i = 0; i < (int)sizeof(AbilitySet); ++i)
        if (ability[i] >= ABILITY_COUNT && ability[i] != GAME_NONE) return 0;
    return 1;
}

static void StartTravel(int area);
static int StartBattleReplica(void);
void Battle_ClearMenuPanels(void);

void Online_LoginWindowFrame(s16 x,s16 y,u8 w,u8 h);
enum AuthPanel { AUTH_MAIN, AUTH_RECENT, AUTH_LOGIN, AUTH_CREATE };
static int auth_panel, auth_main, auth_row, auth_grid, auth_cell, auth_pending;
static int auth_counter, auth_release, resume_pending, resume_spawn, field_committed;
static unsigned resume_x, resume_y;
static unsigned char auth_user[33], auth_password[129], auth_message[96];
static SaveData resume_data;
static void LoadOnlineFieldArchive(int archive);
static const char auth_glyphs[]="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!?-+., ";
static MOD_HELPER void AuthClear(void) {
    memset(auth_user,0,sizeof(auth_user)); memset(auth_password,0,sizeof(auth_password));
    memset(auth_message,0,sizeof(auth_message)); memset(online.auth_secret,0,sizeof(online.auth_secret));
    auth_panel=AUTH_MAIN; auth_main=1; auth_row=1; auth_grid=auth_cell=auth_pending=0; auth_release=1;
    online.auth_op=0;inbound.auth_key_count=0;
}
static MOD_HELPER void AuthText(int x,int y,int color,const char* text) {
    u8 glyphs[96];int i,n=(int)strlen(text);if(n>34)n=34;if(!n)return;memset(glyphs,0,sizeof(glyphs));
    for(i=0;i<n;i++){
        int c=(u8)text[i];
        switch(c){case ' ':c=0xff;break;case ':':c=0x8f;break;case '-':c=0x3d;break;case '.':c=0x3e;break;case ',':c=0x3c;break;case '?':c=0x5c;break;case '!':c=0x5d;break;case '+':c=0x8b;break;case '*':c=0x3e;break;}
        glyphs[i]=(u8)c;
    }
    UI_TextDraw(x,y,color,n,glyphs);
}
static MOD_HELPER int AuthForm(void) {
    return auth_panel==AUTH_LOGIN || auth_panel==AUTH_CREATE;
}
static MOD_HELPER int AuthRows(void) {
    return auth_panel==AUTH_MAIN?3:auth_panel==AUTH_RECENT?5:4;
}
static MOD_HELPER void AuthEdit(int code) {
    unsigned char* field;
    int n,limit;
    if(!AuthForm() || auth_row>1) return;
    field=auth_row==0?auth_user:auth_password;
    n=(int)strlen((const char*)field);limit=auth_row==0?32:128;
    if(code==8) { if(n) field[n-1]=0; }
    else if(code>=32 && code<=126 && n<limit) { field[n]=(u8)code; field[n+1]=0; }
}
static MOD_HELPER void AuthSubmit(int op) {
    if(auth_pending) return;
    if(op!=3 && (strlen((char*)auth_user)<3 || strlen((char*)auth_password)<6)) {
        strcpy((char*)auth_message,"Username 3+, password 6+"); return;
    }
    memset(online.auth_secret,0,sizeof(online.auth_secret));
    memcpy(online.auth_user,auth_user,sizeof(auth_user));
    if(op!=3) memcpy(online.auth_secret,auth_password,sizeof(auth_password));
    online.auth_serial=++auth_counter; online.auth_op=op; auth_pending=1;
    strcpy((char*)auth_message,"Connecting...");
}
static MOD_HELPER void AuthSelectRecent(int index) {
    if(!inbound.recent_name[index][0]) return;
    memcpy(auth_user,inbound.recent_name[index],33);
    memset(auth_password,0,sizeof(auth_password));
    if(inbound.recent_token[index]) AuthSubmit(3);
    else {auth_panel=AUTH_LOGIN;auth_main=0;auth_row=1;strcpy((char*)auth_message,"Enter your password");}
}
static MOD_HELPER void AuthBack(void) {
    if(auth_grid){auth_grid=0;return;}
    if(auth_panel!=AUTH_MAIN){
        auth_panel=AUTH_MAIN;auth_row=auth_main;
        memset(auth_user,0,sizeof(auth_user));memset(auth_password,0,sizeof(auth_password));
        memset(auth_message,0,sizeof(auth_message));return;
    }
    AuthClear();online.phase=BOF3_ONLINE_MENU;g_TitleChoiceCursor=2;
}
static MOD_HELPER void AuthActivate(void) {
    int index;
    if(auth_panel==AUTH_MAIN){
        auth_main=auth_row;
        auth_panel=auth_row==0?AUTH_RECENT:auth_row==1?AUTH_LOGIN:AUTH_CREATE;
        auth_row=0;auth_grid=0;
        memset(auth_user,0,sizeof(auth_user));memset(auth_password,0,sizeof(auth_password));
        memset(auth_message,0,sizeof(auth_message));
        if(AuthForm())strcpy((char*)auth_message,"Username 3+, password 6+");
        return;
    }
    if(auth_panel==AUTH_RECENT){
        if(auth_row<2)AuthSelectRecent(auth_row);
        else if(auth_row==4)AuthBack();
        else{
            index=auth_row-2;
            if(inbound.recent_name[index][0]){
                memcpy(online.auth_user,inbound.recent_name[index],33);
                online.auth_op=4;online.auth_serial=++auth_counter;
                strcpy((char*)auth_message,"Shortcut forgotten");
            }
        }
        return;
    }
    if(auth_row<2){auth_grid=1;auth_cell=0;}
    else if(auth_row==2)AuthSubmit(auth_panel==AUTH_CREATE?2:1);
    else AuthBack();
}
static MOD_HELPER void AuthMove(int delta) {
    auth_row=(auth_row+AuthRows()+delta)%AuthRows();
    if(auth_panel==AUTH_MAIN)auth_main=auth_row;
}
static MOD_HELPER void AuthKeyboard(int code) {
    if(code==9){auth_grid=0;AuthMove(1);}
    else if(code==27)AuthBack();
    /* The title keyboard binds Triangle/Cancel to S. Keep S printable
     * in credentials, but interpret it as Back when navigating menus. */
    else if((code=='s' || code=='S') && (!AuthForm() || auth_row>=2))AuthBack();
    else if(code==13){
        if(auth_grid)auth_grid=0;
        else if(AuthForm() && auth_row==0)auth_row=1;
        else if(AuthForm() && auth_row==1)AuthSubmit(auth_panel==AUTH_CREATE?2:1);
        else AuthActivate();
    }else AuthEdit(code);
}
static MOD_HELPER void AuthWindow(int x,int y,int w,int h) {
    Online_LoginWindowFrame(x,y,w,h);
    UI_WindowDraw(x+6,y+6,w*8-12,h*8-12,UI_WINDOW_STYLE_PLAIN,g_SaveData.window_style);
}
static MOD_HELPER void AuthDraw(void) {
    static const int main_x[]={36,112,188};
    int i,n,x,y;
    char user_view[23],pass_view[23],recent_view[33],glyph[2]={0,0};
    const char* title;
    /* Camp-style horizontal parent choices and separately framed popup below.
     * Full-width form avoids squeezing names or overlapping the parent menu. */
    AuthWindow(12,14,37,7);
    AuthText(24,24,UI_TEXT_NORMAL,"ONLINE");
    AuthText(main_x[0],48,auth_main==0?UI_TEXT_NORMAL:UI_TEXT_DIM,"Recent");
    AuthText(main_x[1],48,auth_main==1?UI_TEXT_NORMAL:UI_TEXT_DIM,"Log In");
    AuthText(main_x[2],48,auth_main==2?UI_TEXT_NORMAL:UI_TEXT_DIM,"Create Account");
    if(auth_panel==AUTH_MAIN){
        UI_CursorDraw(main_x[auth_row]-7,48,0);
        AuthText(24,78,UI_TEXT_NORMAL,"Cancel: Back");
    }else if(auth_panel==AUTH_RECENT){
        AuthWindow(18,72,35,14);
        AuthText(36,81,UI_TEXT_NORMAL,"Recent accounts");
        for(i=0;i<2;i++){
            n=(int)strlen((char*)inbound.recent_name[i]);
            strncpy(recent_view,n?(char*)inbound.recent_name[i]:"- Empty -",32);recent_view[32]=0;
            AuthText(40,99+i*16,n?UI_TEXT_NORMAL:UI_TEXT_DIM,recent_view);
        }
        AuthText(40,131,inbound.recent_name[0][0]?UI_TEXT_NORMAL:UI_TEXT_DIM,"Forget recent 1");
        AuthText(40,147,inbound.recent_name[1][0]?UI_TEXT_NORMAL:UI_TEXT_DIM,"Forget recent 2");
        AuthText(40,163,UI_TEXT_NORMAL,"Back");
        UI_CursorDraw(31,99+auth_row*16,0);
    }else{
        AuthWindow(18,72,35,14);
        title=auth_panel==AUTH_CREATE?"Create Account":"Log In";
        AuthText(36,81,UI_TEXT_NORMAL,title);
        n=(int)strlen((char*)auth_user);
        strncpy(user_view,(char*)auth_user+(n>22?n-22:0),22);user_view[22]=0;
        n=(int)strlen((char*)auth_password);if(n>22)n=22;memset(pass_view,'*',n);pass_view[n]=0;
        AuthText(42,100,UI_TEXT_NORMAL,"Username:");
        AuthText(122,100,UI_TEXT_NORMAL,user_view[0]?user_view:"-");
        AuthText(42,122,UI_TEXT_NORMAL,"Password:");
        AuthText(122,122,UI_TEXT_NORMAL,pass_view[0]?pass_view:"-");
        AuthText(42,148,UI_TEXT_NORMAL,auth_panel==AUTH_CREATE?"Create":"Log In");
        AuthText(193,148,UI_TEXT_NORMAL,"Back");
        if(!auth_grid){y=auth_row==0?100:auth_row==1?122:148;UI_CursorDraw(auth_row==3?184:33,y,0);}
    }
    if(auth_message[0] && !auth_grid){
        AuthWindow(12,184,37,6);
        AuthText(24,194,UI_TEXT_NORMAL,(char*)auth_message);
        if(strlen((char*)auth_message)>34)AuthText(24,209,UI_TEXT_NORMAL,(char*)auth_message+34);
    }
    if(auth_grid){
        AuthWindow(18,102,35,16);
        AuthText(36,110,UI_TEXT_NORMAL,auth_row==0?"Username:":"Password:");
        AuthText(116,110,UI_TEXT_NORMAL,auth_row==0?user_view:pass_view);
        n=(int)strlen(auth_glyphs);
        for(i=0;i<n;i++){x=38+(i%12)*20;y=126+(i/12)*13;glyph[0]=auth_glyphs[i];AuthText(x,y,i==auth_cell?UI_TEXT_NORMAL:UI_TEXT_DIM,glyph);}
        UI_CursorDraw(30+(auth_cell%12)*20,126+(auth_cell/12)*13,0);
        AuthText(35,209,UI_TEXT_DIM,"Start: Done   Square: Del");
    }
}
static MOD_HELPER int AuthMenu(void) {
    int i,n,code;
    u16 pressed=g_PadStates[0].pressed;
    if(inbound.auth_result) {
        int result=inbound.auth_result;inbound.auth_result=0;
        auth_pending=0;online.auth_op=0;
        memset(auth_password,0,sizeof(auth_password));memset(online.auth_secret,0,sizeof(online.auth_secret));
        if(result==1 || result==3 || result==4) {
            const int desired=result==4?ONLINE_CUSTOM_AREA:result==3?AREA_ID_CEDAR_WOODS_BEFORE_NUE:AREA_ID_MCNEIL;
            if((result==3||result==4)&&(!blank_count||blank_area_id!=desired)){strncpy((char*)auth_message,"Authored starting area unavailable.",sizeof(auth_message)-1);return 1;}
            destination=desired;
            Bof3RtProfile_SetAccount(online.auth_user);AuthClear();setup_stage=SETUP_SELECT;setup_character=CHAR_ID_RYU_YOUNG;setup_release=1;
            online.phase=BOF3_ONLINE_SETUP;UI_ModeSet(UI_MODE_FADE_OUT);g_MenuCampStep++;return 1;
        }
        if(result==2) {
            Bof3RtProfile_SetAccount(online.auth_user);AuthClear();online.phase=BOF3_ONLINE_CONNECTING;return 1;
        }
        strncpy((char*)auth_message,(char*)inbound.auth_error,sizeof(auth_message)-1);
        auth_message[sizeof(auth_message)-1]=0;
        if(auth_panel==AUTH_RECENT){auth_panel=AUTH_LOGIN;auth_main=0;}
        auth_row=1;auth_grid=0;
    }
    if(auth_release) {
        if(!(g_PadStates[0].held & (PADstart|PADRdown|PADRup|PADRleft|PADRright|PADLup|PADLdown|PADLleft|PADLright)))auth_release=0;
        pressed=0;
    }
    if(!auth_pending && !auth_release) {
        for(i=0;i<inbound.auth_key_count && !auth_pending && online.phase==BOF3_ONLINE_AUTH;i++){
            code=inbound.auth_keys[i];AuthKeyboard(code);
        }
        inbound.auth_key_count=0;
        if(online.phase!=BOF3_ONLINE_AUTH)return 1;
        if(!auth_pending){
            if(auth_grid) {
                n=(int)strlen(auth_glyphs);
                if(pressed&PADLleft)auth_cell=(auth_cell+n-1)%n;
                if(pressed&PADLright)auth_cell=(auth_cell+1)%n;
                if(pressed&PADLup)auth_cell=(auth_cell+n-12)%n;
                if(pressed&PADLdown)auth_cell=(auth_cell+12)%n;
                if(pressed&g_InputMasks[MENU_INPUT_CONFIRM])AuthEdit(auth_glyphs[auth_cell]);
                if(pressed&PADRleft)AuthEdit(8);
                if(pressed&(PADstart|g_InputMasks[INPUT_SLOT_CANCEL]))AuthBack();
            }else{
                if(pressed & (PADLup|(auth_panel==AUTH_MAIN?PADLleft:0)))AuthMove(-1);
                if(pressed & (PADLdown|(auth_panel==AUTH_MAIN?PADLright:0)))AuthMove(1);
                if(AuthForm() && auth_row>=2 && (pressed&(PADLleft|PADLright)))auth_row=auth_row==2?3:2;
                if(pressed&(PADstart|g_InputMasks[MENU_INPUT_CONFIRM]))AuthActivate();
                else if(pressed&g_InputMasks[INPUT_SLOT_CANCEL])AuthBack();
            }
            if(pressed&(PADLup|PADLdown|PADLleft|PADLright))SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON,0));
            else if(pressed&(PADstart|g_InputMasks[MENU_INPUT_CONFIRM]))SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON,5));
        }
    }
    if(online.phase==BOF3_ONLINE_AUTH)AuthDraw();
    return 1;
}

__declspec(dllexport) MOD_HELPER void bof3_game_online_v14(const Bof3OnlineInput* input, Bof3OnlineOutput* output) {
    int i;
    enabled = 1;
    for(i=0;i<input->auth_key_count && inbound.auth_key_count<32;i++)
        inbound.auth_keys[inbound.auth_key_count++]=input->auth_keys[i];
    memcpy(inbound.recent_name,input->recent_name,sizeof(inbound.recent_name));
    memcpy(inbound.recent_token,input->recent_token,sizeof(inbound.recent_token));
    if(input->auth_result) {
        inbound.auth_result=input->auth_result;
        memcpy(inbound.auth_error,input->auth_error,sizeof(inbound.auth_error));
        if(input->auth_result==2){memcpy(&resume_data,input->resume_data,sizeof(resume_data));resume_pending=1;}
    }
    if(input->save_ack>0){
        field_committed=1;
        if(input->save_ack>save_ack_sequence)save_ack_sequence=input->save_ack;
        if(rt_save_sequence&&save_ack_sequence>=rt_save_sequence){
            last_complete_battle=rt_pending_save;
            rt_save_sequence=0;online.save_kind=0;
        }
        if(save_wait_sequence && save_ack_sequence>=save_wait_sequence) {
            if(getenv("BOF3_M4_SAVE_TRACE"))printf("M4_SAVE_ACK seq=%d waiting=%d\n",input->save_ack,save_wait_sequence);
            last_complete_battle=pending_battle_save;save_wait_sequence=0;
            online.save_kind=0;
        }
    }
    inbound.peer_id = input->peer_id;
    inbound.peer = input->peer;
    inbound.peer_activity = input->peer_activity;
    inbound.peer_battle = input->peer_battle;
    inbound.peer_character = input->peer_character;
    inbound.debug_open = input->debug_open;
    if (online.phase == BOF3_ONLINE_READY || online.phase == BOF3_ONLINE_SPAWN_FAILED) {
        if (input->command == BOF3_ONLINE_SCRIPT_TRAVEL &&
            (input->slot == AREA_ID_MCNEIL || input->slot == AREA_ID_CEDAR_WOODS_BEFORE_NUE || Online_CustomAreaInstalled(input->slot))) {
            memcpy(&debug_travel_save,input->resume_data,sizeof(debug_travel_save));
            debug_travel_destination=input->slot;
        } else if (input->command == BOF3_ONLINE_TRAVEL && (input->slot == AREA_ID_MCNEIL ||
            input->slot == AREA_ID_CEDAR_WOODS_BEFORE_NUE || Online_CustomAreaInstalled(input->slot) ||
            (input->slot==AREA_ID_MOUNT_GLAUS && Online_PrivateMountEntry()))) {
            StartTravel(input->slot);
        } else if (input->command == BOF3_ONLINE_JOIN_CLOSED) {
            prompt_peer = 0;
            online.prompt = 0;
            if (guest_joined && battle_saved) guest_departed = 1;
            else guest_joined = 0;
            guest_offer = 0;
            guest_admission_rejected = 0;
            online.battle_waiting = 0;
            replica_pending = 0;
            if (replica_running) replica_abort = 1;
            else if (online.activity == BOF3_ONLINE_JOIN_PENDING || online.activity == BOF3_ONLINE_GUEST)
                online.activity = BOF3_ONLINE_FREE;
        } else if (input->command == BOF3_ONLINE_JOIN_OFFER) {
            if (ReadGuestProfile(input->guest_profile)) guest_offer = input->slot;
            else guest_admission_rejected = 1;
        } else if (input->command == BOF3_ONLINE_JOIN_COMMIT) {
            guest_offer = 0;
            guest_joined = input->slot;
            if (!battle_saved) online.activity = BOF3_ONLINE_GUEST;
        } else if (input->command == BOF3_ONLINE_BATTLE_OUTCOME && replica_running) {
            replica_outcome = input->slot;
        } else if (input->command == BOF3_ONLINE_REPLAY_START && !replica_running &&
                   online.activity == BOF3_ONLINE_JOIN_PENDING) {
            memcpy(&checkpoint, input->replay_setup, sizeof(checkpoint));
            replica_pending = 1;
            online.replay_failed = 0;
        } else if(input->command==BOF3_ONLINE_REPLAY_START && replica_running && replica_ready && checkpoint.realtime_mode==1){
            OnlineBattleCheckpoint updated;
            memcpy(&updated,input->replay_setup,sizeof(updated));
            if(updated.realtime_mode==2&&updated.revision>checkpoint.revision&&updated.area==checkpoint.area){
                checkpoint=updated;rt_snapshot_pending=1;online.replay_failed=0;
            }
        }
        if (input->resolved_round > 0) {
            resolved_round = input->resolved_round;
            memcpy(resolved_choices, input->round_choices, sizeof(resolved_choices));
        }
    }
    if (replica_running && input->replay_count > 0 && input->replay_count <= BOF3_ONLINE_REPLAY_BATCH) {
        for (i = 0; i < input->replay_count; ++i) {
            int frame = input->replay_first + i;
            if (frame != replica_received + 1) continue;
            if (frame - online.replay_consumed > BOF3_ONLINE_REPLAY_WINDOW) break;
            replica_frames[(frame - 1) % BOF3_ONLINE_REPLAY_WINDOW] = input->replay_frames[i];
            replica_received = frame;
        }
    }
    if(input->rt_intent[0]&&!replica_running&&rt_trace_running&&!rt_guest_command[0])
        memcpy(rt_guest_command,input->rt_intent,sizeof(rt_guest_command));
    online.rt_active=OnlineRt_Active()||rt_trace_running;
    online.replay_backlog = replica_received - online.replay_consumed;
    if (online.phase == BOF3_ONLINE_READY && g_GameMode != GAME_MODE_FIELD) {
        online.self.motion = 0;
        online.activity = replica_running ? BOF3_ONLINE_GUEST :
            g_GameMode == GAME_MODE_BATTLE ? BOF3_ONLINE_BATTLE :
            (g_GameMode == GAME_MODE_MESSAGE || g_GameMode == GAME_MODE_SCENE_CAMERA) ? BOF3_ONLINE_SCRIPT : BOF3_ONLINE_BUSY;
        online.peer_drawn = 0;
        online.marker_drawn = 0;
        if (g_GameMode != GAME_MODE_CAMERA_LOOK) remote_id = 0;
    }
    if (input->command == BOF3_ONLINE_ACCEPT && online.phase == BOF3_ONLINE_CONNECTING) {
        inbound.slot = input->slot;
        inbound.command = BOF3_ONLINE_ACCEPT;
    } else if (input->command == BOF3_ONLINE_CANCEL) {
        inbound.command = BOF3_ONLINE_NO_COMMAND;
        if (online.phase == BOF3_ONLINE_CONNECTING || online.phase == BOF3_ONLINE_SETUP) {
            reset_requested=1;
        } else if (Online_InField()) {
            reset_requested = 1;
        }
    }
    online.battle[50] = prompt_peer;
    online.battle[51] = prompt_battle;
    online.battle[52] = battle_saved && g_Battle.phase.mode == BATTLE_MODE_COMMANDS
        ? g_Battle.phase.step | (g_Battle.phase.sub_step << 8) | (g_Battle.member_index << 16)
        : 0;
    if (online.phase == BOF3_ONLINE_SETUP || online.phase == BOF3_ONLINE_CONNECTING) {
        online.battle[0] = setup_stage;
        online.battle[1] = setup_character;
        online.battle[2] = setup_stage == SETUP_SELECT || setup_stage == SETUP_NAME
            ? (g_GameEntrySubstate == 2 ? g_MenuCampStep : -1) : g_MenuCampStep;
        online.battle[3] = setup_preview_loading;
        online.battle[4] = g_MenuPhaseState;
        online.battle[5] = g_MenuConfigStep;
    }
    *output = online;
}

MOD_HELPER int Online_ResetRequested(void) {
    return reset_requested;
}

MOD_HELPER void Online_Frontend(void) {
    if (Online_InField()) {
        online.phase = BOF3_ONLINE_RETURNING;
    }
    reset_requested = 0;
    OnlineRt_Reset();
    defeat_recovery=0;save_wait_sequence=save_ack_sequence=0;resume_pending=resume_spawn=field_committed=0;
    online.rt_active=0;online.auth_op=0;auth_pending=0;
    debug_travel_destination=debug_scene_entry=-1;
    memset(online_area_size,0,sizeof(online_area_size));memset(online_setup_counts,0,sizeof(online_setup_counts));memset(online_setup_sizes,0,sizeof(online_setup_sizes));Online_ClearExitEdits();
    online_area_failed=0;online_area_current=-1;online_area_applied=0;
    setup_stage = setup_character = setup_release = setup_preview_loading = 0;
    remote_id = 0;
    destination = AREA_ID_MCNEIL;
    travel_authorized = prompt_peer = input_released = battle_saved = field_pad_suppressed = 0;
    guest_offer = guest_joined = guest_departed = guest_spawned = 0;
    battle_pad_overridden = resolved_round = 0;
    online.command_round = online.command_eligible = online.command_phase = 0;
    private_auto_attack = 0;
    replica_pending = replica_running = replica_ready = replica_abort = 0;
    replica_received = recording_frame = replica_frame_active = 0;
    hold_battle_presentation = 0;
    held_battle_presentations = 0;
    rt_snapshot_pending=rt_trace_running=rt_save_sequence=0;rt_journal_hash=rt_save_hash=rt_last_save_tick=0;memset(online.rt_guest_journal,0,sizeof(online.rt_guest_journal));rt_sent_sequence=0;memset(rt_guest_command,0,sizeof(rt_guest_command));memset(online.rt_intent,0,sizeof(online.rt_intent));
    online.replay_epoch = online.replay_recorded = online.replay_consumed = online.replay_failed = 0;
    battle_template_ready = guest_admission_rejected = 0;
    online.activity = online.prompt = online.join_request = online.join_cancel = 0;
    online.marker_drawn = online.battle_open = online.battle_end = online.battle_waiting = 0;
    online.peer_drawn = 0;
    inbound.command = BOF3_ONLINE_NO_COMMAND;
}

/* Native START.EMI title sheet at (896,0), 4-bit, 16 pixels high.
 * Recompose ONLINE from the original NEW GAME / LOAD GAME letter regions.
 * I uses the L stem and serif crop; the O's bottom edge excludes A.
 * No copied texture or replacement font is shipped with the port. */
static MOD_HELPER void Online_DrawTitleLetters(int y,int shade,int blend) {
    static const u8 pieces[][5]={
        /* destination x, source u/v, width, height */
        {0,16,16,18,14}, {0,16,30,16,2}, /* O */
        {20,1,0,16,16},                  /* N */
        {38,1,16,15,16},                 /* L */
        {55,1,16,7,16},                  /* I */
        {64,1,0,16,16},                  /* N */
        {82,19,0,14,16}                  /* E */
    };
    int pass,i,halo,gray;
    SPRT* sprite;
    for(pass=blend?0:1;pass<2;pass++){
        halo=pass==0;
        gray=halo?shade*2:shade;
        for(i=0;i<(int)(sizeof(pieces)/sizeof(pieces[0]));i++){
            GFX_AddDrawMode(GetTPage(TPAGE_DEPTH_4BIT,halo?TPAGE_ABR_SUB:TPAGE_ABR_ADD,896,0)&HALF_MASK);
            sprite=GFX_CURSOR(SPRT);
            SetSprt(sprite);
            setXY0(sprite,112+pieces[i][0],y+(i==1?14:0));
            setUV0(sprite,pieces[i][1],pieces[i][2]);
            setWH(sprite,pieces[i][3],pieces[i][4]);
            setClut(sprite,halo?0:32,STAGE_PALETTE_Y+(halo?11:3));
            setRGB0(sprite,gray,gray,gray);
            SetSemiTrans(sprite,blend);
            GFX_AddPrim(GFX_LAYER_UI,sizeof(SPRT));
        }
    }
}

MOD_HELPER int Online_DrawMenu(int prompt) {
    int shade;
    if(enabled && (online.phase==BOF3_ONLINE_AUTH || online.phase==BOF3_ONLINE_CONNECTING))return 1;
    if(enabled){
        if(prompt){
            shade=g_TitleChoiceTopBrightness;
            if(shade>0x40)shade=0x40;
        }else shade=g_TitleChoiceCursor==2?0x80:0x40;
        Online_DrawTitleLetters(g_TitleHasSaveFile?144:128,shade,prompt&BYTE_MASK);
    }
    return 0;
}

MOD_HELPER int Online_MenuPick(void) {
    static const u8 choices_with_save[] = {1, 0, 2};
    static const u8 choices_without_save[] = {1, 2};
    const u8* choices;
    int count, index;
    u16 pressed;

    if (!enabled) return 0;
    if (online.phase == BOF3_ONLINE_AUTH) return AuthMenu();
    if (online.phase == BOF3_ONLINE_CONNECTING) {
        if (inbound.command == BOF3_ONLINE_ACCEPT) {
            inbound.command = BOF3_ONLINE_NO_COMMAND;
            online.phase = BOF3_ONLINE_LOADING;
            UI_ModeSet(UI_MODE_FADE_OUT);
            g_MenuCampStep++;
            SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
        }
        return 1;
    }
    online.phase = BOF3_ONLINE_MENU;
    if (!(g_UIMessageState.flags & FRONTEND_FLAG_CONFIRM)) return 1;

    if (g_TitleChoiceCursor == GAME_NONE) g_TitleChoiceCursor = 1;
    choices = g_TitleHasSaveFile ? choices_with_save : choices_without_save;
    count = g_TitleHasSaveFile ? 3 : 2;
    for (index = 0; index < count - 1 && choices[index] != g_TitleChoiceCursor; index++) {}
    pressed = g_PadStates[0].pressed;
    if (pressed & (PADLup | PADLdown)) {
        index = (index + ((pressed & PADLdown) ? 1 : count - 1)) % count;
        g_TitleChoiceCursor = choices[index];
        SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 1));
    }
    g_TitleChoiceTopBrightness = g_TitleChoiceCursor == 1 ? 0x80 : 0x40;
    g_TitleChoiceBottomBrightness = g_TitleChoiceCursor == 0 && g_TitleHasSaveFile ? 0x80 : 0x40;
    if (!(pressed & (g_InputMasks[MENU_INPUT_CONFIRM] | PADstart))) return 1;
    if (g_TitleChoiceCursor == 2) {
        AuthClear();
        resume_pending=resume_spawn=field_committed=0;online.save_sequence=0;online.save_kind=0;save_wait_sequence=save_ack_sequence=0;
        online.phase=BOF3_ONLINE_AUTH;
    } else {
        online.phase = BOF3_ONLINE_OFFLINE;
        memset(online_area_size,0,sizeof(online_area_size));memset(online_setup_counts,0,sizeof(online_setup_counts));memset(online_setup_sizes,0,sizeof(online_setup_sizes));Online_ClearExitEdits();
        online_area_failed=0;online_area_current=-1;online_area_applied=0;
        UI_ModeSet(UI_MODE_FADE_OUT);
        g_MenuCampStep++;
    }
    SND_SEPlay(EMI_SE_ID(SND_BANK_COMMON, 5));
    return 1;
}

MOD_HELPER int Online_MenuEnd(void) {
    int order, i;
    if (online.phase != BOF3_ONLINE_LOADING) return 0;
    if (WINDOW_EFFECT_BUSY()) return 0;

    Actor_ClearAll();
    g_Game.flags = 0;
    g_Game.walk_flags = 0;
    g_AreaWalkFlags = 0;
    if(resume_pending){
        g_SaveData=resume_data;
        g_ScenarioState=g_SaveData.scene_state;
        g_SceneFlags=(u32*)g_SaveData.scene_flag_rows[(u8)g_ScenarioState.scenario_id];
        memcpy(g_ScriptVars,g_SaveData.script_vars,sizeof(g_SaveData.script_vars));
        memcpy(g_InputMasks,g_SaveData.input_masks,sizeof(g_SaveData.input_masks));
        destination=g_SaveData.area_id;
        g_SaveData.area_id=(u16)Online_PhysicalArea(destination);
        resume_x=g_SaveData.entry_x;resume_y=g_SaveData.entry_y;resume_spawn=1;
        setup_character=g_SaveData.party.order[0][0];
        if(!g_SaveData.characters[g_CharSlot[setup_character]].hp){g_SaveData.characters[g_CharSlot[setup_character]].hp=1;g_SaveData.characters[g_CharSlot[setup_character]].status&=~STATUS_KO;}
        LoadOnlineFieldArchive(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK);
        Party_BattlersBuild(PARTY_ORDER_FIELD);
        g_SaveData.snd_bgm_id=BGM_NONE;
        setup_stage=SETUP_NONE;resume_pending=0;
        SYS_ThreadReplace(Game_UpdateMain);return 1;
    }
    g_SaveData.snd_bgm_id = BGM_NONE;
    g_SaveData.area_id = (u16)Online_PhysicalArea(destination);
    if(destination==blank_area_id && blank_count){
        g_SaveData.entry_x=blank_spawn[0]<<15;
        g_SaveData.entry_y=blank_spawn[1]<<15;
        g_SaveData.entry_facing=(u8)blank_spawn[2];
    }else{
        g_SaveData.entry_x = TO_COORD(21);
        g_SaveData.entry_y = TO_COORD(19);
        g_SaveData.entry_facing = FACING_DOWN_RIGHT;
    }
    g_PartySize = 0;
    for (order = 0; order < 2; order++) {
        for (i = 0; i < PARTY_SLOT_COUNT; i++) g_SaveData.party.order[order][i] = GAME_NONE;
    }
    EMI_PartyLoadArchives((u8)setup_character, GAME_NONE, GAME_NONE, EMI_FAMILY_PL);
    Party_MemberJoin(setup_character);
    setup_stage = SETUP_NONE;
    SYS_ThreadReplace(Game_UpdateMain);
    return 1;
}

MOD_HELPER int Online_SetupStage(void) { return setup_stage; }
MOD_HELPER int Online_SetupCharacter(void) {
    return setup_stage ? setup_character : CHAR_ID_RYU_YOUNG;
}
MOD_HELPER void Online_SetupChoose(int character, int stage) {
    if (character < CHAR_ID_RYU_YOUNG || character > CHAR_ID_PECO) return;
    setup_character = character;
    if (stage != setup_stage) setup_release = 1;
    setup_stage = stage;
    online.phase = stage ? BOF3_ONLINE_SETUP : BOF3_ONLINE_MENU;
}
MOD_HELPER void Online_SetupPreviewLoad(int loading) { setup_preview_loading = loading; }
/* The local disc PL sections are already decoded before the title. The
 * title's START.EMI owns its menu sound bank. Selecting a preview changes
 * only the actor's native sprite and palette, never the loaded PL/PLP
 * hint, audio bank, or executable overlay. */
MOD_HELPER int Online_SetupPreviewSprite(int character) {
    Actor* actor = SELF(Actor);
    u8* section = Online_AssetSection(0, character);
    if (!section) return 0;
    GFX_PaletteFreeFadeTarget(actor);
    actor->sprite_section = section;
    actor->script_section = asset_index[character];
    actor->active_flags = 1;
    actor->clut_select = 0x78;
    actor->palette_8bit = PALETTE_TYPE_CELLS_2;
    actor->sheet_page = 5;
    actor->sheet_row = 0;
    actor->rotation = g_CharFootprintFlags[character];
    actor->voice_flags.raw = (actor->voice_flags.raw & ~0xffu) | (actor->rotation != 0);
    actor->tint.rgb.r = actor->tint.rgb.g = actor->tint.rgb.b = actor->tint.rgb.flags = 0;
    GFX_PaletteLoad(GAME_PALETTE_STAGE, 0);
    if (getenv("BOF3_M3_MENU_AUDIT")) {
        printf("M3_PREVIEW_CACHED character=%d archive_hint=%d\n", character, g_SaveData.emi_loaded_character_index);
        fflush(stdout);
    }
    return 1;
}

/* Optional verification of the exact native menu SE bank and cue records.
 * Hash metadata, not the audible samples; no music/audio reproduction. */
MOD_HELPER void Online_SetupAuditCue(u16 se_id) {
    const EMIBank* bank;
    const u8* records;
    const u8* header;
    u32 se_hash = 2166136261u, header_hash = 2166136261u;
    unsigned i;
    if (!getenv("BOF3_M3_MENU_AUDIT") || EMI_SE_ID_BANK(se_id) != SND_BANK_COMMON ||
        (online.phase != BOF3_ONLINE_MENU && online.phase != BOF3_ONLINE_SETUP &&
         online.phase != BOF3_ONLINE_CONNECTING)) return;
    bank = &g_EmiBanks[SND_BANK_COMMON];
    records = PSX_UNPACK_ADDR(u8, bank->se_records);
    header = MEM_PTR(u8, bank->vab_header);
    for (i = 0; i < SND_SE_BANK_BYTES; ++i) se_hash = (se_hash ^ records[i]) * 16777619u;
    for (i = 0; i < g_SndBankHeaderSize[0][SND_BANK_COMMON]; ++i) header_hash = (header_hash ^ header[i]) * 16777619u;
    printf("M3_MENU_CUE stage=%d id=%d bank=%d vab=%d se=%08x header=%08x\n",
           setup_stage, EMI_SE_ID_INDEX(se_id), SND_BANK_COMMON, bank->vab_id, se_hash, header_hash);
    fflush(stdout);
}

MOD_HELPER void Online_SetupInput(void) {
    if (!setup_stage || !setup_release) return;
    if (g_PadStates[0].held & (PADstart | PADRdown | PADRright | PADRleft | PADRup | PADL1 | PADR1)) {
        g_PadStates[0].pressed = 0;
    } else {
        setup_release = 0;
    }
}
MOD_HELPER int Online_ConfigComplete(void) {
    if (!setup_stage) return 0;
    if (setup_stage == SETUP_CONFIG) {
        setup_stage = SETUP_CONNECT;
        online.phase = BOF3_ONLINE_CONNECTING;
    }
    if (setup_stage == SETUP_RETRY) {
        Online_SetupInput();
        if (g_PadStates[0].pressed & (PADstart | g_InputMasks[MENU_INPUT_CONFIRM])) {
            setup_stage = SETUP_CONNECT;
            online.phase = BOF3_ONLINE_CONNECTING;
        } else if (g_PadStates[0].pressed & g_InputMasks[INPUT_SLOT_CANCEL]) {
            Online_SetupPreviewLoad(1);
            EMI_PartyLoadArchives(CHAR_ID_RYU_YOUNG, GAME_NONE, GAME_NONE, EMI_FAMILY_PL);
            Online_SetupPreviewLoad(0);
            setup_stage = SETUP_NONE;
            online.phase = BOF3_ONLINE_MENU;
            g_GameMode = 1;
            g_GameEntrySubstate = 0;
            g_MenuCampStep = 0;
        }
        return 1;
    }
    if (online.phase == BOF3_ONLINE_CONNECTING && inbound.command == BOF3_ONLINE_ACCEPT) {
        inbound.command = BOF3_ONLINE_NO_COMMAND;
        online.phase = BOF3_ONLINE_LOADING;
        UI_ModeSet(UI_MODE_FADE_OUT);
    }
    if (online.phase == BOF3_ONLINE_LOADING) Online_MenuEnd();
    return 1;
}

MOD_HELPER int Online_InField(void) {
    return online.phase == BOF3_ONLINE_LOADING || online.phase == BOF3_ONLINE_READY ||
           online.phase == BOF3_ONLINE_SPAWN_FAILED;
}

static MOD_HELPER void StartTravel(int area) {
    int x = area == AREA_ID_MCNEIL ? 21 : 43;
    int y = area == AREA_ID_MCNEIL ? 19 : 24;
    u32 entry_x=TO_COORD(x),entry_y=TO_COORD(y);
    u8 facing=FACING_DOWN_RIGHT;
    if(area==blank_area_id&&blank_count){
        entry_x=blank_spawn[0]<<15;entry_y=blank_spawn[1]<<15;facing=(u8)blank_spawn[2];
    }
    if(area==AREA_ID_MOUNT_GLAUS){
        const GameLocale* link=Online_PrivateMountEntry();
        if(!link)return;
        entry_x=((u32)link->index<<8)&0xFF8000u;
        entry_y=((u32)link->alt<<8)&0xFF8000u;
        facing=link->type&0x8F;
    }
    destination = area;
    travel_authorized = 1;field_committed=0;
    online.phase = BOF3_ONLINE_LOADING;
    online.activity = BOF3_ONLINE_BUSY;
    online.peer_drawn = online.marker_drawn = 0;
    inbound.peer_id = 0;
    Game_RequestAreaChange((u16)Online_PhysicalArea(area), entry_x, entry_y, facing);
    if (g_GameMode == GAME_MODE_AREA_LOAD) g_GameRequest = GAME_REQUEST_AREA_CHANGE;
}

/* A deliberate development escape uses the acknowledged account checkpoint,
 * not partially executed scene state. Only the main game dispatch boundary
 * may replace the outgoing scene; never interrupt an EMI load or actor callback. */
MOD_HELPER void Online_DebugTravelBoundary(void) {
    int area=debug_travel_destination;
    int prior_scenario;
    /* A defeat is an acknowledged durable McNeil checkpoint, not an
     * ordinary walk out of the old field. Retire the defeated scene at
     * the same scheduler boundary as explicit checkpoint recovery. */
    if(defeat_recovery && !save_wait_sequence && !battle_saved &&
       !replica_running && online.phase==BOF3_ONLINE_READY && g_GameMode==GAME_MODE_FIELD){
        defeat_recovery=0;
        debug_travel_save=pending_battle_save;
        area=AREA_ID_MCNEIL;
        printf("ONLINE_DEFEAT_RECOVERY area=%u checkpoint=%u\n",(unsigned)g_GameAreaId,(unsigned)debug_travel_save.area_id);
    }
    if(area<0)return;
    debug_travel_destination=-1;
    if(online.phase!=BOF3_ONLINE_READY || battle_saved || replica_running) return;
    prior_scenario=g_ScenarioState.scenario_id;
    online.phase=BOF3_ONLINE_LOADING;
    online.activity=BOF3_ONLINE_BUSY;
    online.peer_drawn=online.marker_drawn=0;
    inbound.peer_id=remote_id=0;
    online.prompt=prompt_peer=0;
    field_committed=0;
    travel_authorized=1;
    destination=area;
    debug_scene_entry=area;
    Actor_ClearAll();
    UI_PanelResetTasks();
    memset(&g_UIMessageState,0,sizeof(g_UIMessageState));
    g_Game.flags=0;
    g_Game.walk_flags=0;
    g_AreaWalkFlags=0;
    g_Game.gather.active=0;
    g_SaveData=debug_travel_save;
    g_SaveData.area_id=(u16)Online_PhysicalArea(g_SaveData.area_id);
    g_ScenarioState=g_SaveData.scene_state;
    g_SceneFlags=(u32*)g_SaveData.scene_flag_rows[(u8)g_ScenarioState.scenario_id];
    memcpy(g_ScriptVars,g_SaveData.script_vars,sizeof(g_SaveData.script_vars));
    memcpy(g_InputMasks,g_SaveData.input_masks,sizeof(g_SaveData.input_masks));
    /* The checkpoint may itself contain a continuation with the lock bit clear.
     * Scene_RunMinePrologue (SCENA00 step 2, substep 1), for example, re-arms
     * the lock and hides the party after a message. Use the game's own
     * return-to-idle operation, not a successful-story flag or a fake event. */
    SCENARIO_RETURN_TO_START();
    g_ScenarioState.timer=0;
    g_ScenarioState.staged_actor_slot=0;
    g_ScenarioState.flags_01 &= ~(SCENARIO_STATE_CAMERA_MOVING|SCENARIO_STATE_CHAPTER_ADVANCE);
    Game_ClearScriptActive();
    memset(g_ScriptVars,0,sizeof(g_SaveData.script_vars));
    memcpy(g_SaveData.script_vars,g_ScriptVars,sizeof(g_SaveData.script_vars));
    g_SaveData.scene_state=g_ScenarioState;
    /* Scene_ResetEventState would also overwrite persistent event flags.
     * Retire only the active event task and its timer/selection instead. */
    g_SaveData.scene_step=SCENE_STEP_UPDATE_EVENT;
    g_SaveData.scene_event.mode=SCENE_EVENT_NONE;
    g_SaveData.scene_event.step=0;
    g_SaveData.scene_event.selection=0;
    g_SaveData.scene_event_timer=0;
    if(prior_scenario!=g_ScenarioState.scenario_id){
        Scene_LoadOverlay();
        while(!EMI_IsReady()) SYS_ThreadWait(1u);
    }
    LoadOnlineFieldArchive(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK);
    g_SaveData.area_id=(u16)Online_PhysicalArea(area);
    if(area==blank_area_id&&blank_count){
        g_SaveData.entry_x=blank_spawn[0]<<15;g_SaveData.entry_y=blank_spawn[1]<<15;
        g_SaveData.entry_facing=(u8)blank_spawn[2];
    }else{
        g_SaveData.entry_x=TO_COORD(area==AREA_ID_MCNEIL?21:43);
        g_SaveData.entry_y=TO_COORD(area==AREA_ID_MCNEIL?19:24);
        g_SaveData.entry_facing=FACING_DOWN_RIGHT;
    }
    g_SaveData.snd_bgm_id=BGM_NONE;
    g_GameEntrySubstate=0;
    g_GameMode=GAME_MODE_NEW_GAME;
    printf("ONLINE_SCRIPT_ESCAPE area=%d scenario=%d\n",area,g_ScenarioState.scenario_id);
}

/* The explicit F1 escape intentionally bypasses the destination chapter's
 * entry-trigger dispatch once, while retaining native map setup and actors.
 * Subsequent field frames and normal exits use native scenario dispatch. */
MOD_HELPER int Online_DebugScenarioEntry(void) {
    if(Online_BlankActive()){debug_scene_entry=-1;g_ScenarioState.mode=2;return 1;}
    if(!Online_InField() || debug_scene_entry!=Online_LogicalCurrent())return 0;
    debug_scene_entry=-1;
    g_ScenarioState.mode=2;
    return 1;
}

MOD_HELPER void Online_FieldRequest(void) {
    if (!Online_InField()) return;
    if (replica_pending) {
        replica_pending = 0;
        if (StartBattleReplica()) return;
        online.replay_failed = 1;
    }
    switch (g_GameRequest) {
        case GAME_REQUEST_AREA_CHANGE:
            online.peer_drawn = online.marker_drawn = 0;
            online.activity = BOF3_ONLINE_BUSY;
            remote_id = 0;
            return;
        case GAME_REQUEST_MENU:
        case GAME_REQUEST_MESSAGE:
        case GAME_REQUEST_CAMERA_LOOK:
        case GAME_REQUEST_SCENE_CAMERA:
            online.activity = BOF3_ONLINE_BUSY;
            online.self.motion = 0;
            return;
        case GAME_REQUEST_BATTLE:
            if (online.phase == BOF3_ONLINE_READY && g_PartySize == 1 && BATTLE_IS_RANDOM()) {
                before_battle = g_SaveData;
                before_battle.scene_state=g_ScenarioState;memcpy(before_battle.script_vars,g_ScriptVars,sizeof(before_battle.script_vars));memcpy(before_battle.input_masks,g_InputMasks,sizeof(before_battle.input_masks));
                last_complete_battle=before_battle;last_saved_round=-1;final_save_published=0;defeat_recovery=0;
                battle_origin = online.self;
                memcpy(encounter_roster, g_EncounterEnemies, sizeof(encounter_roster));
                encounter_placement = g_AreaEncounterPlacement;
                battle_template_ready = guest_admission_rejected = 0;
                guest_spawned = 0;
                memset(enemy_ids, -1, sizeof(enemy_ids));
                battle_saved = 1;
                rt_intro_legacy=OnlineRt_LegacyTurnsRequested();
                battle_had_guest = 0;
                online.activity = BOF3_ONLINE_BATTLE;
                online.self.motion = 0;
                online.battle_open = 0;
                online.battle_end = 0;
                online.battle_waiting = 0;
                online.replay_recorded = 0;
                online.replay_epoch = 0;
                memset(online.battle, 0, sizeof(online.battle));
            }
            break;
    }
}

MOD_HELPER int Online_EncountersBlocked(void) {
    if (!Online_InField()) return 0;
    return online.phase != BOF3_ONLINE_READY || !field_committed || save_wait_sequence || online.prompt || blank_sign_prompt>=0 || inbound.debug_open ||
           online.activity == BOF3_ONLINE_JOIN_PENDING;
}

static MOD_HELPER int InMap(int x, int y) {
    return x > 0 && y > 0 && x + 1 < g_AreaMapBundle.width && y + 1 < g_AreaMapBundle.height;
}

static MOD_HELPER int OpenCell(int x, int y) {
    const u8* codes;
    int type;
    if (!InMap(x, y)) return 0;
    /* Before renderer initialization the global cell-code pointer still
     * belongs to the previous scene. Read the newly loaded bundle directly. */
    codes = AREA_MAP_BYTES + g_AreaMapBundle.byte_code_offset * 4;
    type = codes[y * g_AreaMapBundle.width + x] & AREA_CELL_TYPE_MASK;
    return type == AREA_CELL_OPEN || type == AREA_CELL_WALKABLE_60 || (Online_BlankActive()&&type==AREA_CELL_THRESHOLD);
}

/* Force the chosen source archive, including its executable field-action
 * overlay. The active guest and host may have selected different files. */
static MOD_HELPER void LoadOnlineFieldArchive(int archive) {
    Online_SetupPreviewLoad(1);
    EMI_ArchiveLoadFamily((u8)archive, EMI_FAMILY_PLP);
    while (!EMI_IsReady()) SYS_ThreadWait(1);
    EMI_ArchiveLoadFamily((u8)archive, EMI_FAMILY_PL);
    while (!EMI_IsReady()) SYS_ThreadWait(1);
    Online_SetupPreviewLoad(0);
}

static MOD_HELPER int StartBattleReplica(void) {
    int i, host_in_archive = 0;
    if (checkpoint.leader.character_id > CHAR_ID_PECO || checkpoint.guest.character_id > CHAR_ID_PECO ||
        checkpoint.host_archive >= PARTY_ARCHIVE_COUNT - 1 || checkpoint.host_message_speed > 2 ||
        checkpoint.guest.character_id != g_Game.members[0].chr.character_id ||
        memcmp(checkpoint.guest.name, g_Game.members[0].chr.name, CHARACTER_NAME_LENGTH)) return 0;
    for (i = 0; i < PARTY_SLOT_COUNT; ++i)
        if (g_PartyArchiveMembers[checkpoint.host_archive][i] == checkpoint.leader.character_id) host_in_archive = 1;
    if (!host_in_archive) return 0;
    if (checkpoint.revision <= 0 || checkpoint.area != Online_LogicalCurrent() ||
        checkpoint.scroll >= 4 ||
        checkpoint.origin.facing >= FACING_COUNT || checkpoint.origin.facing < 0 ||
        !InMap(FIX_INT(checkpoint.origin.x), FIX_INT(checkpoint.origin.y))) return 0;
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        const EncounterEnemy* enemy = &checkpoint.roster[i];
        if (enemy->active && !InMap(FIX_INT(enemy->pos.x), FIX_INT(enemy->pos.y))) return 0;
    }
    for (i = 0; i < 2; ++i) {
        if (!InMap(COORD_INT(checkpoint.formation[i].x), COORD_INT(checkpoint.formation[i].y))) return 0;
    }
    before_battle = g_SaveData;
    before_battle.scene_state=g_ScenarioState;memcpy(before_battle.script_vars,g_ScriptVars,sizeof(before_battle.script_vars));memcpy(before_battle.input_masks,g_InputMasks,sizeof(before_battle.input_masks));
    last_complete_battle=before_battle;last_saved_round=-1;final_save_published=0;defeat_recovery=0;
    memcpy(guest_item_ids,g_SaveData.inventory_ids,sizeof(guest_item_ids));
    memcpy(guest_item_counts,g_SaveData.inventory_counts,sizeof(guest_item_counts));
    memcpy(guest_learned,g_SaveData.learned_abilities,sizeof(guest_learned));
    memcpy(guest_stock,g_SaveData.ability_stock,sizeof(guest_stock));
    battle_origin = online.self;
    replica_received = replica_ready = replica_abort = replica_outcome = replica_round_boundary = 0;
    replica_previous_pad = 0;
    resolved_round = online.command_round = online.command_phase = 0;
    memset(enemy_ids, -1, sizeof(enemy_ids));
    online.replay_consumed = online.replay_epoch = 0;
    online.battle_end = 0;
    replica_running = battle_saved = battle_had_guest = 1;
    online.activity = BOF3_ONLINE_GUEST;
    online.self.motion = 0;
    if ((g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK) != checkpoint.host_archive)
        LoadOnlineFieldArchive(checkpoint.host_archive);
    g_SaveData.characters[g_CharSlot[checkpoint.leader.character_id]] = checkpoint.leader;
    g_SaveData.party.order[PARTY_ORDER_FIELD][0] = checkpoint.leader.character_id;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][0] = checkpoint.leader.character_id;
    Party_BattlersBuild(PARTY_ORDER_FIELD);
    Game_SpawnParty(checkpoint.origin.x, checkpoint.origin.y, (u8)checkpoint.origin.facing);
    Area_InitMapRenderer();
    g_AreaEncounterPlacement = checkpoint.placement;
    memcpy(g_EncounterEnemies, checkpoint.roster, sizeof(checkpoint.roster));
    g_EncounterAverageHeight = checkpoint.encounter_height;
    g_Battle.encounter = BATTLE_ENC_RANDOM;
    g_Battle.scroll_dir = checkpoint.scroll;
    g_Battle.outcome.options = checkpoint.outcome.options;
    g_Battle.outcome.surprise = checkpoint.outcome.surprise;
    g_SaveData.characters[g_Game.members[0].character_index] = checkpoint.leader;
    g_GameRequest = GAME_REQUEST_BATTLE;
    return 1;
}

MOD_HELPER int Online_BattleRestoreField(void) {
    if (!replica_running || !replica_abort) return 0;
    if (!EMI_IsReady()) return 1;
    /* A host-only disconnect leaves the account server connected. Flush
     * the last locally witnessed authoritative resource state before field
     * recovery; no battle animation advances while the save is pending. */
    if(OnlineRt_Active()&&guest_spawned&&online.phase==BOF3_ONLINE_READY){
        PublishRealtimeCheckpoint();
        if(rt_save_sequence)return 1;
    }
    UI_PanelResetTasks();
    SND_SeqStopAll();
    SND_SetBankLayout(0);
    g_SaveData = last_complete_battle;
    OnlineRt_Reset();
    rt_snapshot_pending=rt_trace_running=rt_save_sequence=0;rt_journal_hash=rt_save_hash=rt_last_save_tick=0;rt_sent_sequence=0;
    memset(online.rt_guest_journal,0,sizeof(online.rt_guest_journal));memset(online.rt_intent,0,sizeof(online.rt_intent));memset(rt_guest_command,0,sizeof(rt_guest_command));
    save_wait_sequence=0;online.save_kind=0;
    g_AreaDrawMode = GFX_LAYER_FIELD_SCENE;
    g_AreaDrawFlags = AREA_DRAW_ALL_FLAGS;
    LoadOnlineFieldArchive(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK);
    Game_RequestAreaChange(g_GameAreaId, battle_origin.x, battle_origin.y, (u8)battle_origin.facing);
    /* The entry request has selected the original field cue. Invalidate the
     * old selection so SND_BGMStart reloads it after stopping battle audio. */
    g_SaveData.snd_bgm_id = BGM_NONE;
    g_GameAreaId = 0xffff;
    g_GameMode = GAME_MODE_AREA_LOAD;
    g_GameEntrySubstate = 0;
    replica_running = replica_ready = replica_abort = battle_saved = guest_spawned = guest_joined = guest_departed = 0;
    replica_received = online.replay_consumed = online.replay_backlog = online.replay_epoch = 0;
    online.self = battle_origin;
    online.activity = BOF3_ONLINE_BUSY;
    return 1;
}

static MOD_HELPER int OccupiedCell(int x, int y) {
    int i;
    for (i = 0; i < ACTOR_COUNT; i++) {
        const Actor* actor = &g_Actors[i];
        if ((actor->header.flags & ACTOR_FLAG_IN_USE) && !(actor->header.flags & ACTOR_FLAG_HIDDEN) &&
            COORD_INT(actor->pos.x) == x && COORD_INT(actor->pos.y) == y) return 1;
    }
    return 0;
}

/* Search small patches of safe ground around known McNeil scene coordinates.
 * Both clients use the same deterministic pair so slot assignments never overlap. */
static MOD_HELPER int FindSpawn(u32* x, u32* y, int after_setup) {
    static const int mcneil[][2] = {{21, 19}, {32, 22}, {92, 73}};
    static const int cedar[][2] = {{43, 24}, {29, 28}, {61, 21}};
    const int (*anchors)[2] = destination == AREA_ID_MCNEIL ? mcneil : cedar;
    int local[1][2],anchor_count=3;
    int anchor, radius, col, row, dx, dy;
    if(Online_BlankActive()){
        *x=spawn_x=(blank_spawn[0]+2u*(unsigned)inbound.slot)<<15;
        *y=spawn_y=blank_spawn[1]<<15;
        return 1;
    }
    if(destination==AREA_ID_MOUNT_GLAUS){
        const GameLocale* link=Online_PrivateMountEntry();
        if(!link){online.phase=BOF3_ONLINE_SPAWN_FAILED;return 0;}
        local[0][0]=(((u32)link->index<<8)&0xFF8000u)>>16;
        local[0][1]=(((u32)link->alt<<8)&0xFF8000u)>>16;
        anchors=local;anchor_count=1;
    }
    for (anchor = 0; anchor < anchor_count; anchor++) {
        for (radius = 0; radius <= 6; radius++) {
            for (dy = -radius; dy <= radius; dy++) {
                for (dx = -radius; dx <= radius; dx++) {
                    if (dx != -radius && dx != radius && dy != -radius && dy != radius) continue;
                    col = anchors[anchor][0] + dx;
                    row = anchors[anchor][1] + dy;
                    /* Each slot keeps its own set of columns across all fallbacks. */
                    if (!(col & 1)) continue;
                    if (!OpenCell(col, row) || !OpenCell(col + 1, row) ||
                        !OpenCell(col, row + 1) || !OpenCell(col + 1, row + 1)) continue;
                    if (after_setup && (OccupiedCell(col, row) || OccupiedCell(col + 1, row))) continue;
                    if (after_setup && destination != AREA_ID_MCNEIL &&
                        !Area_CanWalkBetween(col, row, col + 1, row)) continue;
                    if(after_setup && destination==AREA_ID_MOUNT_GLAUS &&
                        (!Area_CheckReach(TO_COORD_HALF(col),TO_COORD_HALF(row),0)||
                         !Area_CheckReach(TO_COORD_HALF(col+1),TO_COORD_HALF(row),0)))continue;
                    spawn_x = TO_COORD_HALF(col + inbound.slot);
                    spawn_y = TO_COORD_HALF(row);
                    *x = (u32)spawn_x;
                    *y = (u32)spawn_y;
                    return 1;
                }
            }
        }
    }
    fprintf(stderr,"ONLINE_SPAWN_SEARCH_FAILED destination=%d area=%u after_setup=%d map=%u,%u\n",destination,(unsigned)g_GameAreaId,after_setup,(unsigned)g_AreaMapBundle.width,(unsigned)g_AreaMapBundle.height);
    online.phase = BOF3_ONLINE_SPAWN_FAILED;
    return 0;
}

MOD_HELPER int Online_SelectSpawn(u32* x, u32* y, u8* facing) {
    const int logical=Online_LogicalTarget(g_GameAreaId),index=Online_AreaIndex(logical);
    if(Online_InField()&&index>=0&&online_area_size[index]&&
       (online_area_current!=logical||!online_area_applied))online_area_failed=1;
    if(online_area_failed){fprintf(stderr,"M5_AREA_ENTRY_REFUSED slot=%u\n",(unsigned)g_GameAreaId);reset_requested=1;return 0;}
    if(Online_BlankActive()){
        // The original EMI width row has completed by this boundary; restore
        // the authored table on every entry, including battle field reload.
        memcpy(MEM_PTR(u8,PSX_ARENA_AREA_HEIGHT),blank_width,blank_width_size);
        if(online_exit_pending==blank_area_id)return 1;
        if(resume_spawn){
            if(OpenCell(FIX_INT(resume_x),FIX_INT(resume_y))&&Area_CheckReach(resume_x,resume_y,0)){
                *x=spawn_x=resume_x;*y=spawn_y=resume_y;return 1;
            }
            // Reach-zero rejects specific integer positions with width classes
            // 2..4 even when native movement can stand there. Recover to the
            // closest native-reachable half-cell, rather than losing location.
            // Restrict the search to the saved cell and its direct adjacent
            // cells; a blocked saved cell never jumps through an authored wall.
            if(OpenCell(FIX_INT(resume_x),FIX_INT(resume_y))){
                const s32 cx=(s32)resume_x,cy=(s32)resume_y;
                const s32 hx=cx>>15,hy=cy>>15;
                s32 best_x=0,best_y=0,best=0x7fffffff;
                int dy,dx;
                for(dy=-2;dy<=2;++dy)for(dx=-2;dx<=2;++dx){
                    const s32 nx=(hx+dx)*0x8000,ny=(hy+dy)*0x8000;
                    const s32 tx=FIX_INT(nx),ty=FIX_INT(ny),sx=FIX_INT(cx),sy=FIX_INT(cy);
                    const s32 distance=abs(nx-cx)+abs(ny-cy);
                    if(distance>=best||distance>0x10000||!OpenCell(tx,ty)||!Area_CheckReach(nx,ny,0))continue;
                    if((tx!=sx||ty!=sy)&&!Area_CanStepBetween(sx,sy,tx,ty))continue;
                    best=distance;best_x=nx;best_y=ny;
                }
                if(best!=0x7fffffff){
                    printf("M5_BLANK_RESUME_NEAR saved=%d,%d recovered=%d,%d\n",cx,cy,best_x,best_y);
                    *x=spawn_x=resume_x=(u32)best_x;*y=spawn_y=resume_y=(u32)best_y;return 1;
                }
            }
        }
        if(online.phase!=BOF3_ONLINE_LOADING&&OpenCell(FIX_INT(*x),FIX_INT(*y))&&Area_CheckReach(*x,*y,0))return 1;
        resume_spawn=0;
        *facing=(u8)blank_spawn[2];
        g_AreaWalkFlags&=~AREA_WALK_MAP_LOADING;
        return FindSpawn(x,y,0);
    }
    if (online.phase != BOF3_ONLINE_LOADING) return 1;
    if(resume_spawn){
        int radius,dx,dy,cx=FIX_INT(resume_x),cy=FIX_INT(resume_y);
        for(radius=0;radius<=6;radius++)for(dy=-radius;dy<=radius;dy++)for(dx=-radius;dx<=radius;dx++){
            if(!OpenCell(cx+dx,cy+dy))continue;
            if(dx||dy){resume_x=TO_COORD_HALF(cx+dx);resume_y=TO_COORD_HALF(cy+dy);}
            spawn_x=resume_x;spawn_y=resume_y;*x=resume_x;*y=resume_y;return 1;
        }
        fprintf(stderr,"ONLINE_RESUME_SPAWN_FAILED destination=%d x=%u y=%u\n",destination,(unsigned)resume_x,(unsigned)resume_y);
        online.phase=BOF3_ONLINE_SPAWN_FAILED;resume_spawn=0;return 0;
    }
    return FindSpawn(x, y, 0);
}

/* Retail reach nibbles describe the original map. An authored solid must not
 * be treated as free by the separate reach/encounter consumers. Restrict only
 * authored solids still present after native flag/setup patches; no retail
 * nibble or executable record is rewritten. */
MOD_HELPER int Online_CustomSolidAt(s32 x,s32 y) {
    int logical=Online_LogicalCurrent(),index=Online_AreaIndex(logical),w=g_AreaMapBundle.width,h=g_AreaMapBundle.height,code,i;
    if(!Online_InField()||!online_area_applied||online_area_current!=logical||
       index<0||!online_area_size[index]||
       x<0||y<0||x>=w||y>=h)return 0;
    code=g_AreaMapBundle.byte_code_offset*4;
    i=code+y*w+x;
    if(i<0||i>=(int)online_area_modified_size[index])return 0;
    if(Online_BlankActive()){const unsigned type=AREA_MAP_BYTES[i]&AREA_CELL_TYPE_MASK;return type==AREA_CELL_SOLID||type==AREA_CELL_COUNTER;}
    return online_original_area[index][i]==0&&online_modified_area[index][i]==AREA_CELL_SOLID&&
           (AREA_MAP_BYTES[i]&AREA_CELL_TYPE_MASK)==AREA_CELL_SOLID;
}
MOD_HELPER int Online_CustomReachBlocked(s32 x,s32 y,s32 reach) {
    /* Exactly the native Area_CheckReach footprint origin and diameter.
     * Only intersecting authored solids reduce the existing retail result. */
    s32 left,top,right,bottom,col,row;
    int64_t extent=((int64_t)(reach&BYTE_MASK)+1)*32768;
    int64_t a=(int64_t)x+32768-extent,b=(int64_t)y+32768-extent;
    if(!Online_InField()||!online_area_applied)return 0;
    left=(s32)(a>>16); top=(s32)(b>>16);
    right=(s32)((a+2*extent-1)>>16); bottom=(s32)((b+2*extent-1)>>16);
    if(left<0)left=0;if(top<0)top=0;
    if(right>=g_AreaMapBundle.width)right=g_AreaMapBundle.width-1;
    if(bottom>=g_AreaMapBundle.height)bottom=g_AreaMapBundle.height-1;
    for(row=top;row<=bottom;row++)for(col=left;col<=right;col++)
        if(Online_CustomSolidAt(col,row))return 1;
    return 0;
}
MOD_HELPER int Online_CustomStepBlocked(s32 x0,s32 y0,s32 x1,s32 y1) {
    if(Online_CustomSolidAt(x0,y0)||Online_CustomSolidAt(x1,y1))return 1;
    if(x0!=x1&&y0!=y1&&(Online_CustomSolidAt(x0,y1)||Online_CustomSolidAt(x1,y0)))return 1;
    return 0;
}

/* Verify the actual native post-setup consumer, not merely the archive copy.
 * The separate resident width/reach table is reported, not guessed/rebuilt. */
static MOD_HELPER void Online_AreaGeometryReceipt(void) {
    int index=Online_AreaIndex(Online_LogicalCurrent()), i, w=g_AreaMapBundle.width, h=g_AreaMapBundle.height;
    int code=g_AreaMapBundle.byte_code_offset*4, printed=0;
    const u8* a;
    const u8* b;
    if(!getenv("BOF3_M5_AREA_AUDIT")||!Online_InField()||
       index<0||!online_area_size[index]||!online_area_applied)return;
    a=online_original_area[index]; b=online_modified_area[index];
    if(w!=b[0]||h!=b[1]||code+w*h>(int)online_area_modified_size[index])return;
    if(Online_BlankActive()){
        const u8* widths=MEM_PTR(u8,PSX_ARENA_AREA_HEIGHT);
        const u8* map=AREA_MAP_BYTES;
        const u16* grid=(const u16*)(map+4*g_AreaMapBundle.grid_offset);
        unsigned steep=0,steep_pass=0,small=0,small_pass=0,hash=2166136261u;
        int x,y,side;
        for(i=0;i<(int)blank_width_size;i++){hash^=widths[i];hash*=16777619u;}
        for(y=1;y<h-1;y++)for(x=1;x<w-1;x++){
            int at=y*w+x;
            if(!grid[at]||(map[code+at]!=0&&map[code+at]!=0xc0))continue;
            for(side=0;side<2;side++){
                int other=at+(side?w:1),nx=x+!side,ny=y+side;
                int a1,a2,b1,b2,d1,d2,diff;
                const s8* a=(const s8*)(map+0x30+4*at);
                const s8* b=(const s8*)(map+0x30+4*other);
                if(!grid[other]||(map[code+other]!=0&&map[code+other]!=0xc0))continue;
                a1=a[side?2:1];a2=a[3];b1=b[0];b2=b[side?1:2];
                d1=abs(a1-b1);d2=abs(a2-b2);diff=d1>d2?d1:d2;
                if(diff>2){steep++;steep_pass+=!!Area_CanStepBetween(x,y,nx,ny);}
                else if(diff){small++;small_pass+=!!Area_CanStepBetween(x,y,nx,ny);}
            }
        }
        printf("M5_NATIVE_STEP_WIDTH w=%d h=%d bytes=%u fnv1a=%08x steep=%u steep_pass=%u small=%u small_pass=%u\n",w,h,(unsigned)blank_width_size,hash,steep,steep_pass,small,small_pass);
    }
    for(i=0;i<w*h&&printed<32;i++){
        int x=i%w,y=i/w;
        if(a[0]==b[0]&&a[1]==b[1]&&a[code+i]==b[code+i]&&!memcmp(a+0x30+4*i,b+0x30+4*i,4))continue;
        printf("M5_NATIVE_CELL area=%u x=%d y=%d code=%u blocked=%u width=%u height=%d corners_match=%d reach=%d step=%d\n",
               (unsigned)g_GameAreaId,x,y,(unsigned)Area_CellGetCode(x,y),
               (unsigned)Area_CellIsBlocked(x,y),(unsigned)Area_GetWidth(x,y),
               (int)Area_HeightSample(TO_COORD(x),TO_COORD(y)),
               !memcmp(AREA_MAP_BYTES+0x30+4*i,b+0x30+4*i,4),
               (int)Area_CheckReach(TO_COORD(x),TO_COORD(y),0),
               (int)Area_CanStepBetween(x-1,y,x,y));
        printed++;
    }
    fflush(stdout);
}
/* Exact original link provenance was checked before install. The original
 * native C0 threshold may not itself have a reach-zero width class, but
 * must still be a rendered C0 footprint with a native-reachable open
 * cell in the original entry direction. This never changes ordinary spawns. */
static MOD_HELPER int Online_SourceThresholdArrival(u32 x,u32 y,u8 facing) {
    const u8* codes=AREA_MAP_BYTES+g_AreaMapBundle.byte_code_offset*4;
    const u16* grid=(const u16*)(AREA_MAP_BYTES+g_AreaMapBundle.grid_offset*4);
    int w=g_AreaMapBundle.width,h=g_AreaMapBundle.height,cx,cy,k;
    int x2=x>>15,y2=y>>15;
    unsigned f,escapes=0;
    if(facing>7||(!(facing&1)&&Online_LogicalCurrent()==ONLINE_CUSTOM_AREA)||x2<2||y2<2||x2>2*(w-2)||y2>2*(h-2))return 0;
    for(cy=y2/2;cy<=(y2+1)/2;++cy)for(cx=x2/2;cx<=(x2+1)/2;++cx){
        k=cy*w+cx;if(codes[k]!=AREA_CELL_THRESHOLD||!grid[k])return 0;
    }
    for(f=1;f<8;f+=2){
        s32 nx=(s32)x+g_FacingCellSteps[f].x*65536;
        s32 ny=(s32)y+g_FacingCellSteps[f].y*65536;
        int open=1;
        if((facing&1)&&f!=facing)continue;
        if(nx<65536||ny<65536||nx>(w-2)*65536||ny>(h-2)*65536)continue;
        x2=nx>>15;y2=ny>>15;
        for(cy=y2/2;cy<=(y2+1)/2;++cy)for(cx=x2/2;cx<=(x2+1)/2;++cx){
            k=cy*w+cx;if(codes[k]!=AREA_CELL_OPEN||!grid[k])open=0;
        }
        if(!open && (facing&1) && Online_LogicalCurrent()==ONLINE_CUSTOM_AREA){
            /* Exact source self-entry chains are validated before the blank
             * map is installed. Recheck the actual native C0/open corridor. */
            int step,valid=1,reachable=0;
            for(step=1;step<=6&&!reachable&&valid;++step){
                const s32 ax=(s32)x+g_FacingCellSteps[f].x*step*32768;
                const s32 ay=(s32)y+g_FacingCellSteps[f].y*step*32768;
                int ax2=ax>>15,ay2=ay>>15,ordinary=1;
                if(ax2<2||ay2<2||ax2>2*(w-2)||ay2>2*(h-2))break;
                for(cy=ay2/2;cy<=(ay2+1)/2;++cy)for(cx=ax2/2;cx<=(ax2+1)/2;++cx){
                    k=cy*w+cx;
                    if(!grid[k]||(codes[k]!=AREA_CELL_OPEN&&codes[k]!=AREA_CELL_THRESHOLD))valid=0;
                    if(codes[k]!=AREA_CELL_OPEN)ordinary=0;
                }
                if(valid&&ordinary){reachable=Area_CheckReach(ax,ay,0)!=0;break;}
            }
            if(reachable)++escapes;
        }
        if(open){
            int reachable=Area_CheckReach(nx,ny,0)!=0;
            /* A verified original narrow threshold can require another
             * cell of unobstructed travel along its entry direction. */
            if(!reachable){
                int d;
                for(d=1;d<=2&&!reachable;++d){
                    const s32 ax=nx+g_FacingCellSteps[f].x*d*32768,ay=ny+g_FacingCellSteps[f].y*d*32768;
                    int ax2=ax>>15,ay2=ay>>15,aligned=1;
                    if(ax2<2||ay2<2||ax2>2*(w-2)||ay2>2*(h-2))break;
                    for(cy=ay2/2;cy<=(ay2+1)/2;++cy)for(cx=ax2/2;cx<=(ax2+1)/2;++cx){
                        k=cy*w+cx;if(codes[k]!=AREA_CELL_OPEN||!grid[k])aligned=0;
                    }
                    if(!aligned)break;
                    if(Area_CheckReach(ax,ay,0))reachable=1;
                }
            }
            if(reachable)++escapes;
        }
    }
    return escapes>=1; /* At least one actual native escape; exact source tuple was independently proved. */
}
MOD_HELPER int Online_CheckSpawn(u32* x, u32* y, u8 facing) {
    Online_AreaGeometryReceipt();
    const int verified_threshold=online_exit_threshold&&online_exit_pending==Online_LogicalCurrent()&&*x==online_exit_x&&*y==online_exit_y;
    if(Online_BlankActive()&&!verified_threshold&&(!OpenCell(FIX_INT(*x),FIX_INT(*y))||!Area_CheckReach(*x,*y,0))){
        fprintf(stderr,"M5_BLANK_SPAWN_REFUSED x=%u y=%u\n",*x,*y);
        online.phase=BOF3_ONLINE_SPAWN_FAILED;reset_requested=1;return 0;
    }
    /* The native setup and callback can change the resident collision/reach
     * table after the source bundle was validated. Check the actual arrival. */
    if(online_exit_pending>=0){
        int target=online_exit_pending,threshold=online_exit_threshold;
        int reach=Area_CheckReach((s32)*x,(s32)*y,0);
        online_exit_pending=-1;online_exit_threshold=0;
        if(target!=Online_LogicalCurrent()||*x!=online_exit_x||*y!=online_exit_y||
           (threshold?!Online_SourceThresholdArrival(*x,*y,facing):(!OpenCell(FIX_INT(*x),FIX_INT(*y))||!reach))){
            fprintf(stderr,"M5_EXIT_DESTINATION_REFUSED target=%d area=%u x=%u y=%u\n",target,(unsigned)g_GameAreaId,(unsigned)*x,(unsigned)*y);
            online.phase=BOF3_ONLINE_SPAWN_FAILED;reset_requested=1;
            return 0;
        }
        if(getenv("BOF3_M5_AREA_AUDIT")){
            printf("M5_EXIT_ARRIVAL area=%u x2=%u y2=%u reach=%d source_threshold=%d\n",(unsigned)g_GameAreaId,(unsigned)(*x>>15),(unsigned)(*y>>15),reach,threshold);fflush(stdout);
        }
    }
    int exact=resume_spawn && OpenCell(FIX_INT(resume_x),FIX_INT(resume_y));
    if (online.phase != BOF3_ONLINE_LOADING) return 1;
    if(exact){
        *x=resume_x;*y=resume_y;spawn_x=resume_x;spawn_y=resume_y;
    } else if (!FindSpawn(x, y, 1)) return 0;
    resume_spawn=0;
    if (g_Game.members[0].pos.x.fixed != spawn_x || g_Game.members[0].pos.y.fixed != spawn_y) {
        Game_SpawnParty(*x, *y, facing);
        Area_InitMapRenderer();
        g_GameCellType = Area_GetZoneType(FIX_INT(spawn_x), FIX_INT(spawn_y));
    }
    if(exact){
        g_Game.members[0].pos.x.fixed=spawn_x;g_Game.members[0].pos.y.fixed=spawn_y;
        g_Game.members[0].pos.z.fixed=TO_COORD(Area_HeightSample(spawn_x,spawn_y));
        ((Actor*)&g_Game.members[0])->direction=facing;
        g_AreaScrollTargetX=spawn_x;g_AreaScrollTargetY=spawn_y;Area_InitMapRenderer();
    }
    return 1;
}

MOD_HELPER int Online_SpawnFailed(void) {
    return online.phase == BOF3_ONLINE_SPAWN_FAILED;
}

static MOD_HELPER void QueueRemote(const Actor* leader) {
    void* self;
    const Bof3OnlinePose* pose = &inbound.peer;
    online.peer_drawn = online.marker_drawn = 0;
    if (!inbound.peer_id || !InMap(FIX_INT(pose->x), FIX_INT(pose->y))) {
        remote_id = 0;
        return;
    }
    if (remote_id != inbound.peer_id || remote_character != inbound.peer_character) {
        u8* section = Online_AssetSection(0, inbound.peer_character);
        if (!section) { remote_id = 0; return; }
        remote_actor = *leader;
        remote_actor.header.flags = 0;
        remote_actor.active_flags = 1;
        /* The second party texture row is free in a solo party. Independent
         * animation must upload there instead of replacing the leader's sheet. */
        remote_actor.sheet_row = 0x50;
        remote_actor.sheet_page = 5;
        remote_actor.clut_select = 0x79;
        remote_actor.palette_8bit = PALETTE_TYPE_CELLS_2;
        remote_actor.sprite_section = section;
        remote_actor.script_section = asset_index[inbound.peer_character];
        remote_actor.rotation = g_CharFootprintFlags[inbound.peer_character];
        remote_actor.script_record = GAME_NONE;
        self = SELF(void);
        SELF_SET(&remote_actor);
        GFX_PaletteFreeFadeTarget(&remote_actor);
        GFX_PaletteLoad(GAME_PALETTE_STAGE + 0x40, 0);
        SELF_SET(self);
        remote_id = inbound.peer_id;
        remote_character = inbound.peer_character;
    }
    remote_actor.direction = (u8)pose->facing;
    remote_actor.pos.x.fixed = pose->x;
    remote_actor.pos.y.fixed = pose->y;
    remote_actor.pos.z.fixed = pose->z;
    self = SELF(void);
    SELF_SET(&remote_actor);
    Actor_RequestRoute((u8)(remote_actor.direction + (pose->motion ? 8 : 0)));
    if (pose->motion == 2 && remote_actor.anim_delay > 1) remote_actor.anim_delay--;
    Script_AnimStepLoop();
    Area_AddGridActor();
    SELF_SET(self);
}

/* Queue the ordinary native period glyph as its own textured quad in the
 * same depth layer and grid traversal as the remote actor. UI_TextDraw
 * uses GFX_LAYER_UI and therefore leaks markers in front of roofs/walls. */
static MOD_HELPER int DrawFieldBusyMarker(int x, int y, int layer) {
    const int glyph = ((const u8*)T_DOT)[0] - TEXT_FONT_FIRST_CHAR;
    const int shade = g_NumberRowShades[0];
    const int height = TEXT_GLYPH_HEIGHT - g_NumberRowShades[1];
    const int u = (glyph % TEXT_FONT_COLS) * TEXT_GLYPH_WIDTH;
    const int v = TEXT_FONT_V_OFFSET + (glyph / TEXT_FONT_COLS) * TEXT_GLYPH_HEIGHT + shade;
    int i;
    /* GFX_AddPrim checks the same arena end, so don't emit only a partial marker. */
    if (MEM_PTR(u8, g_GfxBufferIndex * 0x9000 + PRIM_ARENA_BASE) <=
        g_GfxPrimCursor + 3 * sizeof(POLY_FT4)) return 0;
    y += 1 + shade;
    for (i = 0; i < 3; ++i, x += 2 * TEXT_GLYPH_WIDTH) {
        POLY_FT4* q = GFX_CURSOR(POLY_FT4);
        SetPolyFT4(q);
        setXY4(q, x, y, x + TEXT_GLYPH_WIDTH, y, x, y + height, x + TEXT_GLYPH_WIDTH, y + height);
        setUV3(q, u, v, u + TEXT_GLYPH_WIDTH, v, u, v + height);
        q->u3 = u + TEXT_GLYPH_WIDTH;
        q->v3 = v + height;
        q->tpage = getTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, FONT_TPAGE_X, FONT_TPAGE_Y);
        q->clut = STAGE_PALETTE_CLUT | UI_TEXT_NORMAL;
        PSX_SET_NEUTRAL_RGB(q);
        PSX_SET_SEMI_TRANSPARENT(q);
        GFX_AddPrim(layer, sizeof(POLY_FT4));
    }
    return 1;
}

MOD_HELPER void Online_DrawFieldSprite(void) {
    if (SELF(Actor) == &remote_actor) {
        u8* prim = g_GfxPrimCursor;
        Area_DrawObjectSprite();
        online.peer_drawn = g_GfxPrimCursor != prim;
        if (online.peer_drawn && inbound.peer_activity != BOF3_ONLINE_FREE) {
            static u8 dots[] = T_DOT T_SP T_DOT T_SP T_DOT;
            const u8* frame = remote_actor.range_54.table + remote_actor.frame_cells;
            const SpriteCell* cell = (const SpriteCell*)(frame + 1);
            int count = *frame;
            int top = remote_actor.screen_y;
            int width = (sizeof(dots) - 1) * TEXT_GLYPH_WIDTH;
            int x = remote_actor.screen_x - width / 2;
            int y;
            /* Use the same cell offsets/scale rounding as Area_DrawObjectSprite.
             * The fixed 30-pixel anchor drew the punctuation over Ryu's head. */
            for (; count > 0; --count, ++cell) {
                int offset = (s8)cell->y;
                if (remote_actor.scale_flag)
                    offset = Area_RoundSpriteCoordinate(offset * remote_actor.scale.y, remote_actor.scale.y);
                if (remote_actor.screen_y + offset < top) top = remote_actor.screen_y + offset;
            }
            y = top - TEXT_GLYPH_HEIGHT - 3;
            if (x >= 0 && x + width <= 320 && y >= 0 && y + TEXT_GLYPH_HEIGHT <= 240) {
                online.marker_drawn = DrawFieldBusyMarker(x, y, remote_actor.draw_layer);
            }
        }
    } else {
        Area_DrawObjectSprite();
    }
}

static MOD_HELPER int CanOfferJoin(const Actor* leader) {
    const Bof3OnlinePose* peer = &inbound.peer;
    int dx = peer->x - leader->pos.x.fixed;
    int dy = peer->y - leader->pos.y.fixed;
    int facing = leader->direction & FACING_MASK;
    const Offset2* step = &g_FacingStepOffsets[facing];
    int x = FIX_INT(peer->x);
    int y = FIX_INT(peer->y);
    if (!inbound.peer_id || inbound.peer_battle <= 0 || online.self.motion ||
        (g_PadStates[0].held & INPUT_DIRECTIONAL) || !InMap(x, y)) return 0;
    if ((abs(dx) < 0x2000 && abs(dy) < 0x2000) ||
        abs(dx - step->x) > 0x9000 || abs(dy - step->y) > 0x9000 ||
        abs(FIX_INT(peer->z) - COORD_INT(leader->pos.z)) > 0x100) return 0;
    if ((step->x && dx * (step->x > 0 ? 1 : -1) <= 0) ||
        (step->y && dy * (step->y > 0 ? 1 : -1) <= 0)) return 0;
    return Area_CanWalkBetween(COORD_INT(leader->pos.x), COORD_INT(leader->pos.y), x, y);
}

static MOD_HELPER void DrawJoinPrompt(void) {
    static u8 question[] = "Join" T_SP "the" T_SP "battle" T_QUESTION;
    static u8 yes[] = "Yes";
    static u8 no[] = "No";
    UI_WindowDrawPanelBox(55, 157, 211, 47);
    UI_TextDraw(66, 167, UI_TEXT_NORMAL, sizeof(question) - 1, question);
    UI_TextDraw(83, 184, UI_TEXT_NORMAL, sizeof(yes) - 1, yes);
    UI_TextDraw(144, 184, UI_TEXT_NORMAL, sizeof(no) - 1, no);
    UI_CursorDraw(g_MenuYesNoCursor ? 81 : 142, 183, 0);
}

static MOD_HELPER int FindBlankSign(void) {
    const Actor* leader=(const Actor*)&g_Game.members[0];
    const Offset2* step=&g_FacingStepOffsets[leader->direction&7];
    unsigned i;
    if(!Online_BlankActive())return -1;
    for(i=0;i<blank_sign_count;++i){
        s32 dx=(s32)(blank_signs[i].x<<16)-leader->pos.x.fixed;
        s32 dy=(s32)(blank_signs[i].y<<16)-leader->pos.y.fixed;
        if(Area_TestCondition((s32)blank_signs[i].condition)&&abs(dx-2*step->x)<=32768&&abs(dy-2*step->y)<=32768)return (int)i;
    }
    /* Native Area_FindInteractTarget extends the probe by one half-step
     * for the exact 0x30 counter class in a cardinal facing. Only explicit
     * ONLINE authored text, never a donor NPC or scenario, can answer it. */
    if(leader->direction&1u){
        s32 x=leader->pos.x.fixed+2*step->x,y=leader->pos.y.fixed+2*step->y;
        if(FIX_INT(x)>0&&FIX_INT(y)>0&&FIX_INT(x)<g_AreaMapBundle.width-1&&FIX_INT(y)<g_AreaMapBundle.height-1&&
           (Area_CellGetCode(FIX_INT(x),FIX_INT(y))&BYTE_MASK)==AREA_CELL_COUNTER){
            for(i=0;i<blank_sign_count;++i){
                const s32 tx=(s32)(blank_signs[i].x<<16),ty=(s32)(blank_signs[i].y<<16);
                if(Area_TestCondition((s32)blank_signs[i].condition)&&
                   abs(tx-leader->pos.x.fixed-3*step->x)<=32768&&abs(ty-leader->pos.y.fixed-3*step->y)<=32768&&
                   abs((s32)Area_HeightSample(tx,ty)-COORD_INT(leader->pos.z))<0x101){
                    printf("M5_COUNTER_INTERACT %d,%d -> %u,%u\n",FIX_INT(x),FIX_INT(y),blank_signs[i].x,blank_signs[i].y);
                    return (int)i;
                }
            }
        }
    }
    return -1;
}
static MOD_HELPER void DrawBlankSign(void) {
    unsigned i;
    BlankSign* sign;
    if(blank_sign_prompt<0||(unsigned)blank_sign_prompt>=blank_sign_count)return;
    sign=&blank_signs[blank_sign_prompt];
    /* Native panel width is u8; keep all 30 glyphs inside 255 pixels. */
    UI_WindowDrawPanelBox(32,145,255,76);
    for(i=0;i<3;++i)if(sign->lengths[i])UI_TextDraw(40,155+16*(s16)i,UI_TEXT_NORMAL,sign->lengths[i],sign->lines[i]);
    UI_TextDraw(258,207,UI_TEXT_NORMAL,2,(u8*)"OK");
}
MOD_HELPER void Online_BeforeField(void) {
    u16 pressed, choices;
    if (online.phase != BOF3_ONLINE_READY) return;
    if(!field_committed || save_wait_sequence){g_PadStates[0].pressed=0;g_PadStates[0].held=0;return;}
    pressed = g_PadStates[0].pressed;
    choices = g_InputMasks[MENU_INPUT_CONFIRM] | g_InputMasks[MENU_INPUT_CANCEL] |
              g_InputMasks[FIELD_INPUT_PERSONAL_ACTION];
    if(blank_sign_prompt>=0&&(!Online_BlankActive()||inbound.debug_open||travel_authorized))blank_sign_prompt=-1;
    if(blank_sign_prompt<0&&!online.prompt&&!inbound.debug_open&&!travel_authorized&&online.activity==BOF3_ONLINE_FREE&&(pressed&g_InputMasks[MENU_INPUT_CONFIRM])){
        int sign=FindBlankSign();
        if(sign>=0){blank_sign_prompt=sign;blank_sign_released=0;online.activity=BOF3_ONLINE_BUSY;printf("M5_SIGN_OPEN %u,%u\n",blank_signs[sign].x,blank_signs[sign].y);}
    }
    if(blank_sign_prompt>=0){
        if(!(g_PadStates[0].held&choices))blank_sign_released=1;
        if(blank_sign_released&&(pressed&(g_InputMasks[MENU_INPUT_CONFIRM]|g_InputMasks[MENU_INPUT_CANCEL]))){
            blank_sign_prompt=-1;online.activity=BOF3_ONLINE_FREE;printf("M5_SIGN_CLOSE\n");
        }
        field_pad=g_PadStates[0].held;field_pad_suppressed=1;
        g_PadStates[0].pressed=g_PadStates[0].held=0;g_Game.input=g_GameInput=0;
        return;
    }
    if (!online.prompt && !inbound.debug_open && online.activity == BOF3_ONLINE_FREE &&
        (pressed & g_InputMasks[FIELD_INPUT_PERSONAL_ACTION]) && CanOfferJoin((Actor*)&g_Game.members[0])) {
        online.prompt = 1;
        online.activity = BOF3_ONLINE_BUSY;
        g_MenuYesNoCursor = 0;
        input_released = 0;
        prompt_peer = inbound.peer_id;
        prompt_battle = inbound.peer_battle;
    }
    if (inbound.debug_open || online.prompt || online.activity == BOF3_ONLINE_JOIN_PENDING ||
        online.activity == BOF3_ONLINE_GUEST || travel_authorized) {
        if (!inbound.debug_open && online.prompt) {
            if (!(g_PadStates[0].held & choices)) input_released = 1;
            if (input_released) {
                if (pressed & (PADLleft | PADLright | PADLup | PADLdown)) g_MenuYesNoCursor ^= 1;
                if (pressed & g_InputMasks[MENU_INPUT_CANCEL]) online.prompt = 0;
                else if (pressed & g_InputMasks[MENU_INPUT_CONFIRM]) {
                    online.prompt = 0;
                    if (g_MenuYesNoCursor) {
                        online.join_request++;
                        online.activity = BOF3_ONLINE_JOIN_PENDING;
                    }
                }
            }
        } else if (!inbound.debug_open && online.activity == BOF3_ONLINE_JOIN_PENDING &&
                   (pressed & g_InputMasks[MENU_INPUT_CANCEL])) {
            online.join_cancel++;
        }
        field_pad = g_PadStates[0].held;
        field_pad_suppressed = 1;
        g_PadStates[0].pressed = g_PadStates[0].held = 0;
        g_Game.input = g_GameInput = 0;
    }
}

MOD_HELPER void Online_LoadingFrame(void) {
    if (online.phase == BOF3_ONLINE_READY &&
        (g_GameMode == GAME_MODE_CAMERA_LOOK || g_GameMode == GAME_MODE_SCENE_CAMERA))
        QueueRemote((const Actor*)&g_Game.members[0]);
}

static MOD_HELPER void PublishBattle(int waiting) {
    int i;
    online.battle[0] = battle_revision;
    online.battle[1] = g_Battle.round;
    online.battle[2] = g_Battle.phase.mode;
    online.battle[3] = waiting;
    online.battle[4] = g_Game.members[0].chr.hp;
    online.battle[5] = g_Game.members[0].chr.ap;
    online.battle[6] = g_Game.members[0].chr.status;
    online.battle[7] = guest_spawned ? g_Game.members[1].chr.hp : guest_offer ? guest_template.chr.hp : 0;
    online.battle[8] = guest_spawned ? g_Game.members[1].chr.ap : guest_offer ? guest_template.chr.ap : 0;
    online.battle[9] = guest_spawned ? g_Game.members[1].chr.status : 0;
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; i++) {
        const EnemyBattler* enemy = &g_BattleEnemyBattlers[i];
        int* row = &online.battle[10 + i * 5];
        if (enemy->header.flags & ACTOR_FLAG_IN_USE) enemy_ids[i] = enemy->enemy_id.byte.type;
        row[0] = enemy_ids[i];
        row[1] = !Battle_SlotIsBlocked(i + BATTLE_PARTY_CHARACTERS_COUNT) ? enemy->hp : 0;
        if (enemy->header.flags & ACTOR_FLAG_IN_USE) {
            row[2] = enemy->stats.max_hp;
            row[3] = enemy->ap;
            row[4] = enemy->status;
        }
    }
}

/* Select both slots together using the native two-person formation rows.
 * Do not reroll enemies, change their state, or let the new actor overlap
 * the original leader. Search nearby translations of the complete pair. */
static MOD_HELPER int FormationCellClear(s32 x, s32 y, const WorldPos* center) {
    int i, col = FIX_INT(x), row = FIX_INT(y);
    if (!InMap(col, row) || !OpenCell(col, row) ||
        !Area_CheckReach(x, y, 0) ||
        !Area_CanWalkBetween(FIX_INT(center->x.fixed), FIX_INT(center->y.fixed), col, row) ||
        !Area_IsFootprintOnScreen(x, y, 0, 32)) return 0;
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        const EnemyBattler* enemy = &g_BattleEnemyBattlers[i];
        if ((enemy->header.flags & ACTOR_FLAG_IN_USE) &&
            !Battle_SlotIsBlocked(i + BATTLE_PARTY_CHARACTERS_COUNT) &&
            !Area_IsWithinReach(x, y, enemy->pos.x.fixed, enemy->pos.y.fixed,
                                0, ENCOUNTER_ENEMIES[enemy->type].reach)) return 0;
    }
    return 1;
}

static MOD_HELPER int FindGuestFormation(BattleEffect* effects) {
    const WorldPos* center = &effects[0].pos;
    int radius, dx, dy, i, dir, formation = g_SaveData.party.formation;
    Offset2 delta[2];
    /* Native Area_EncounterPlacePartySlot chooses base row (count-1)^2. */
    if (formation > 2) formation = 0;
    for (i = 0; i < 2; ++i) {
        s32 x = g_FormationPartyOffsets[(1 + formation) * PARTY_SLOT_COUNT + i].x;
        s32 y = g_FormationPartyOffsets[(1 + formation) * PARTY_SLOT_COUNT + i].y;
        for (dir = g_Battle.scroll_dir & 3; dir != 2; dir = (dir + 1) & 3) {
            s32 old_x = x;
            x = y;
            y = -old_x;
        }
        delta[i].x = x;
        delta[i].y = y;
    }
    for (radius = 0; radius <= 4; ++radius) {
        for (dy = -radius; dy <= radius; ++dy) {
            for (dx = -radius; dx <= radius; ++dx) {
                int ok = 1;
                if (abs(dx) != radius && abs(dy) != radius) continue;
                for (i = 0; i < 2; ++i) {
                    s32 x = center->x.fixed + delta[i].x + dx * 0x8000;
                    s32 y = center->y.fixed + delta[i].y + dy * 0x8000;
                    if (!FormationCellClear(x, y, center)) { ok = 0; break; }
                    guest_formation[i].x.fixed = x;
                    guest_formation[i].y.fixed = y;
                }
                if (ok && Area_IsWithinReach(guest_formation[0].x.fixed, guest_formation[0].y.fixed,
                                              guest_formation[1].x.fixed, guest_formation[1].y.fixed, 0, 0))
                    return 1;
            }
        }
    }
    return 0;
}

static MOD_HELPER void PlaceOnlineBattler(int slot, const FormationPos* spot, BattleEffect* effects) {
    PartyMember* member = &g_Game.members[slot];
    member->pos.x = spot->x;
    member->pos.y = spot->y;
    member->pos.z.fixed = TO_COORD(Area_HeightSample(spot->x.fixed, spot->y.fixed));
    effects[slot].pos = member->pos;
    g_AreaEncounterPlacement.party[slot] = *spot;
}

/* Native Battle_OpenPanels only creates member tasks for the party that
 * entered combat. A mid-fight admission must create its own live gauge task,
 * not copy the other member's bar or leave an inactive zero-filled slot. */
static MOD_HELPER void OpenOnlineMemberGauge(int slot) {
    int index = MENU_PANEL_BATTLER_FIRST + slot;
    MenuPanelTask* panel = &g_UIPanelTasks[index];
    MenuPanelTask* previous = g_UIPanelCurrent;
    memset(panel, 0, sizeof(*panel));
    UI_PanelOpenTask((u8)index, 3);
    panel->mode = 5;
    panel->v.gauge.slot = (u8)slot;
    g_UIPanelCurrent = panel;
    /* Initialize before the party window draws, including on the first frame.
     * The normal member task owns HP/AP changes and target highlighting. */
    Battle_SetPanelGauges();
    g_UIPanelCurrent = previous;
}

static MOD_HELPER void ResizeOnlinePartyPanel(void) {
    MenuPanelTask* panel = &g_UIPanelTasks[1];
    if (panel->active) {
        s16 y = panel->pos.vy;
        u8 state = panel->state;
        Battle_OpenPartyPanel(state);
        panel->pos.vy = y;
    }
}

static MOD_HELPER int PrepareGuestSound(void) {
    int character = guest_template.chr.character_id;
    int leader_section = g_Game.members[0].script_section.value;
    int family = (g_Battle.scroll_dir & 2) ? 2 : 1;
    int i;
    const u8* members = g_PartyArchiveMembers[g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK];
    for (i = 0; i < 3; ++i) {
        if (members[i] == character) { guest_sound_section = i; return 1; }
    }
    guest_sound_section = (leader_section + 1) % 3;
    return Online_MountGuestSound(family, character, guest_sound_section);
}

static MOD_HELPER void AddGuestBattler(BattleEffect* effects) {
    PartyMember* guest = &g_Game.members[1];
    int family = (g_Battle.scroll_dir & 2) ? 2 : 1;
    int character = guest_template.chr.character_id;
    int guest_record_id = character == g_Game.members[0].chr.character_id
        ? (character == CHAR_ID_TEEPO ? CHAR_ID_REI : CHAR_ID_TEEPO) : character;
    void* previous = SELF(void);
    solo_battle_anchor = effects[0].pos;
    PlaceOnlineBattler(0, &guest_formation[0], effects);
    *guest = guest_template;
    guest->slot = 1;
    guest->character_index = g_CharSlot[guest_record_id];
    battle_had_guest = 1;
    /* Native record storage is independent of true model/growth identity. */
    g_SaveData.characters[guest->character_index] = guest->chr;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = guest_record_id;
    guest->linked = (PartyMember*)Online_AssetSection(family, character);
    guest->script_section.value = asset_index[character];
    guest->sheet_row = 0x50;
    /* The copied stance record belongs to the leader's sheet. Request the
     * first stance again so Script_Request uploads the guest's own VRAM row. */
    guest->script_record = 0xff;
    guest->clut_select = 0x79;
    guest->header.mode = 2;
    guest->header.step = 0;
    guest->header.flags = PARTY_MEMBER_FLAG_OCCUPIED;
    effects[1] = guest_effect_template;
    effects[1].target.party = guest;
    PlaceOnlineBattler(1, &guest_formation[1], effects);
    guest->u.turn.command.type = BATTLE_COMMAND_EXAMINE;
    guest->u.turn.action_flags.value = 0;
    guest->u.turn.damage_flags.value = 0;
    SELF_SET(guest);
    GFX_PaletteLoad(GAME_PALETTE_STAGE + 0x40, 0);
    Battle_PartyModeInit();
    SELF_SET(previous);
    effects[1].pos = guest->pos;
    g_Battle.party_count = 2;
    g_Battle.living_party_count++;
    OpenOnlineMemberGauge(1);
    ResizeOnlinePartyPanel();
    guest_spawned = 1;
    printf("ONLINE formation round=%u solo=%d,%d host=%d,%d guest=%d,%d\n", g_Battle.round,
           solo_battle_anchor.x.fixed, solo_battle_anchor.y.fixed,
           g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
           guest->pos.x.fixed, guest->pos.y.fixed);
}

static MOD_HELPER void RemoveGuestBattler(BattleEffect* effects) {
    if (!guest_spawned) {
        guest_joined = guest_departed = 0;
        return;
    }
    if (!Battle_SlotIsBlocked(1) && g_Battle.living_party_count) g_Battle.living_party_count--;
    GFX_PaletteFreeFadeTarget(&g_Game.members[1]);
    g_Game.members[1].header.flags = 0;
    g_SaveData.party.order[PARTY_ORDER_BATTLE][1] = GAME_NONE;
    effects[1].effect_type = 0;
    effects[1].target.party = NULL;
    if (guest_spawned) {
        FormationPos solo;
        solo.x = solo_battle_anchor.x;
        solo.y = solo_battle_anchor.y;
        if (FormationCellClear(solo.x.fixed, solo.y.fixed, &effects[0].pos))
            PlaceOnlineBattler(0, &solo, effects);
    }
    g_Battle.party_count = 1;
    memset(&g_UIPanelTasks[MENU_PANEL_BATTLER_FIRST + 1], 0, sizeof(MenuPanelTask));
    ResizeOnlinePartyPanel();
    guest_spawned = guest_joined = guest_departed = 0;
    last_saved_round=-1;
    printf("ONLINE solo restored round=%u host=%d,%d party=%u\n",
           g_Battle.round, g_Game.members[0].pos.x.fixed, g_Game.members[0].pos.y.fixed,
           g_Battle.party_count);
}

static MOD_HELPER void CaptureBattleCheckpointMode(int realtime_mode) {
    const PartyMember* leader = &g_Game.members[0];
    int i;
    memset(&checkpoint, 0, sizeof(checkpoint));
    checkpoint.revision = battle_revision;
    checkpoint.area = Online_LogicalCurrent();
    checkpoint.realtime_mode=realtime_mode;
    checkpoint.origin = battle_origin;
    checkpoint.placement = encounter_placement;
    memcpy(checkpoint.roster, encounter_roster, sizeof(checkpoint.roster));
    memcpy(checkpoint.formation, guest_formation, sizeof(guest_formation));
    checkpoint.camera_x = g_AreaCamera.scroll_x.fixed;
    checkpoint.camera_y = g_AreaCamera.scroll_y.fixed;
    checkpoint.camera_height = g_AreaCameraHeight;
    checkpoint.encounter_height = g_EncounterAverageHeight;
    checkpoint.round = g_Battle.round;
    checkpoint.outcome = g_Battle.outcome;
    checkpoint.scroll = g_Battle.scroll_dir;
    checkpoint.host_archive = g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK;
    checkpoint.host_message_speed = g_SaveData.message_speed;
    memcpy(checkpoint.host_input_masks, g_InputMasks, sizeof(checkpoint.host_input_masks));
    checkpoint.preemptive = g_Battle.preemptive_turn_active;
    checkpoint.action_lock = g_Battle.action_lock;
    checkpoint.leader = leader->chr;
    checkpoint.guest = guest_profile;
    guest_template.chr = guest_profile;
    checkpoint.leader_turn = leader->u.turn;
    memcpy(checkpoint.leader_multipliers, leader->status.stat_multipliers, sizeof(checkpoint.leader_multipliers));
    checkpoint.leader_charge = leader->charge_counter;
    checkpoint.leader_status = leader->status_counter;
    checkpoint.leader_focus = leader->focus_counter;
    checkpoint.leader_meditation = leader->meditation_counter;
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        const EnemyBattler* enemy = &g_BattleEnemyBattlers[i];
        OnlineEnemyCheckpoint* saved = &checkpoint.enemies[i];
        saved->active = (enemy->header.flags & ACTOR_FLAG_IN_USE) != 0;
        saved->stats = enemy->stats;
        saved->turn = enemy->turn;
        saved->pos = enemy->pos;
        saved->hp = enemy->hp;
        saved->ap = enemy->ap;
        saved->status = enemy->status;
        saved->identified = enemy->identified;
        saved->choice_ai = enemy->choice_ai;
        saved->triggered_events = enemy->triggered_events;
        memcpy(saved->multipliers, enemy->stat_multipliers, sizeof(saved->multipliers));
        saved->berserk = enemy->berserk_counter;
        saved->focus = enemy->focus_counter;
        saved->meditation = enemy->meditation_counter;
    }
    memcpy(checkpoint.item_ids, g_SaveData.inventory_ids, sizeof(checkpoint.item_ids));
    memcpy(checkpoint.item_counts, g_SaveData.inventory_counts, sizeof(checkpoint.item_counts));
    memcpy(checkpoint.ability_cursors, g_SaveData.battle_ability_cursors, sizeof(checkpoint.ability_cursors));
    checkpoint.found_genes = g_SaveData.found_genes;
    checkpoint.guest_genes = guest_genes;
    memcpy(checkpoint.host_learned,g_SaveData.learned_abilities,sizeof(checkpoint.host_learned));
    memcpy(checkpoint.guest_learned,guest_learned,sizeof(guest_learned));
    memcpy(checkpoint.host_stock,g_SaveData.ability_stock,sizeof(checkpoint.host_stock));
    memcpy(checkpoint.guest_stock,guest_stock,sizeof(guest_stock));
    checkpoint.item_category = g_SaveData.battle_item_category;
    checkpoint.item_page = g_SaveData.battle_item_page;
    checkpoint.item_cursor = g_SaveData.battle_item_cursor;
    if(realtime_mode==2)
        checkpoint.rt_state_count=OnlineRt_ExportState(checkpoint.rt_state,sizeof(checkpoint.rt_state)/sizeof(checkpoint.rt_state[0]));
    memcpy(online.replay_setup, &checkpoint, sizeof(checkpoint));
    online.replay_epoch = battle_revision;
    online.replay_recorded = 0;
    last_saved_round=-1;
    resolved_round = online.command_round = online.command_phase = 0;
}

static MOD_HELPER void CaptureBattleCheckpoint(void){CaptureBattleCheckpointMode(0);}

static MOD_HELPER void ResetOnlineCommandMenu(void) {
    g_Battle.phase.step = g_Battle.phase.sub_step = 0;
    g_Battle.ui_step = g_Battle.ui_mode = 0;
    g_Battle.selection = g_Battle.selection_latch = g_Battle.panel_slot = g_Battle.cursor.panel_entry = 0;
}

static MOD_HELPER void ApplyBattleCheckpoint(BattleEffect* effects) {
    PartyMember* leader = &g_Game.members[0];
    int i;
    g_Battle.round = checkpoint.round;
    g_Battle.outcome = checkpoint.outcome;
    g_Battle.preemptive_turn_active = checkpoint.preemptive;
    g_Battle.action_lock = checkpoint.action_lock;
    leader->chr = checkpoint.leader;
    OpenOnlineMemberGauge(0);
    leader->u.turn = checkpoint.leader_turn;
    memcpy(leader->status.stat_multipliers, checkpoint.leader_multipliers, sizeof(checkpoint.leader_multipliers));
    leader->charge_counter = checkpoint.leader_charge;
    leader->status_counter = checkpoint.leader_status;
    leader->focus_counter = checkpoint.leader_focus;
    leader->meditation_counter = checkpoint.leader_meditation;
    g_Battle.living_enemy_count = 0;
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        EnemyBattler* enemy = &g_BattleEnemyBattlers[i];
        const OnlineEnemyCheckpoint* saved = &checkpoint.enemies[i];
        if (!saved->active) {
            enemy->header.flags = 0;
            effects[i + BATTLE_PARTY_CHARACTERS_COUNT].effect_type = 0;
            continue;
        }
        enemy->stats = saved->stats;
        enemy->turn = saved->turn;
        enemy->pos = saved->pos;
        effects[i + BATTLE_PARTY_CHARACTERS_COUNT].pos = saved->pos;
        enemy->hp = saved->hp;
        enemy->ap = saved->ap;
        enemy->status = saved->status;
        enemy->identified = saved->identified;
        enemy->choice_ai = saved->choice_ai;
        enemy->triggered_events = saved->triggered_events;
        memcpy(enemy->stat_multipliers, saved->multipliers, sizeof(saved->multipliers));
        enemy->berserk_counter = saved->berserk;
        enemy->focus_counter = saved->focus;
        enemy->meditation_counter = saved->meditation;
        if (!Battle_SlotIsBlocked(i + BATTLE_PARTY_CHARACTERS_COUNT)) g_Battle.living_enemy_count++;
    }
    memcpy(g_SaveData.inventory_ids, checkpoint.item_ids, sizeof(checkpoint.item_ids));
    memcpy(g_SaveData.inventory_counts, checkpoint.item_counts, sizeof(checkpoint.item_counts));
    memcpy(g_SaveData.battle_ability_cursors, checkpoint.ability_cursors, sizeof(checkpoint.ability_cursors));
    g_SaveData.found_genes = checkpoint.found_genes;
    memcpy(g_SaveData.learned_abilities,checkpoint.host_learned,sizeof(checkpoint.host_learned));
    memcpy(guest_learned,checkpoint.guest_learned,sizeof(guest_learned));
    memcpy(g_SaveData.ability_stock,checkpoint.host_stock,sizeof(checkpoint.host_stock));
    memcpy(guest_stock,checkpoint.guest_stock,sizeof(guest_stock));
    g_SaveData.battle_item_category = checkpoint.item_category;
    g_SaveData.battle_item_page = checkpoint.item_page;
    g_SaveData.battle_item_cursor = checkpoint.item_cursor;
    g_AreaCamera.scroll_x.fixed = checkpoint.camera_x;
    g_AreaCamera.scroll_y.fixed = checkpoint.camera_y;
    g_AreaCameraHeight = checkpoint.camera_height;
    guest_template = *leader;
    guest_template.chr = checkpoint.guest;
    guest_effect_template = effects[0];
    memcpy(guest_formation, checkpoint.formation, sizeof(guest_formation));
    if (!PrepareGuestSound()) {
        online.replay_failed = 1;
        replica_abort = 1;
        return;
    }
    if(checkpoint.realtime_mode){
        if(!OnlineRt_Active()&&!OnlineRt_TryBegin(1)){online.replay_failed=replica_abort=1;return;}
        if(checkpoint.realtime_mode==2){
            if(!guest_spawned)AddGuestBattler(effects);
            if(!OnlineRt_ImportState(checkpoint.rt_state,checkpoint.rt_state_count,1)){
                online.replay_failed=replica_abort=1;return;
            }
            memset(round_random_events,0,sizeof(round_random_events));rt_trace_running=1;
        }
    }else{
        AddGuestBattler(effects);
        ResetOnlineCommandMenu();
    }
    PublishBattle(0);
    replica_ready = 1;
    online.replay_epoch = checkpoint.revision;
    printf("ONLINE battle reconstructed round=%u host_hp=%u enemies=%u\n",
           g_Battle.round, leader->chr.hp, g_Battle.living_enemy_count);
}

enum {
    ONLINE_CHOICE_ABILITY_POSE = 1,
    ONLINE_CHOICE_EQUIPMENT = 2,
    ONLINE_MAX_GENES = 3
};

static MOD_HELPER int SharedBattle(void) {
    return guest_joined && guest_spawned && !guest_departed;
}

MOD_HELPER void Online_ItemOwnerBegin(int slot) {
    if(!battle_saved || !battle_had_guest || slot!=1 || guest_inventory_active || (!round_applying && (online.command_phase==BOF3_ONLINE_ROUND_SELECTING || online.command_phase==BOF3_ONLINE_ROUND_LOCKED)))return;
    memcpy(host_item_ids,g_SaveData.inventory_ids,sizeof(host_item_ids));
    memcpy(host_item_counts,g_SaveData.inventory_counts,sizeof(host_item_counts));
    memcpy(g_SaveData.inventory_ids,guest_item_ids,sizeof(guest_item_ids));
    memcpy(g_SaveData.inventory_counts,guest_item_counts,sizeof(guest_item_counts));
    memcpy(host_learned,g_SaveData.learned_abilities,sizeof(host_learned));
    memcpy(host_stock,g_SaveData.ability_stock,sizeof(host_stock));
    memcpy(g_SaveData.learned_abilities,guest_learned,sizeof(guest_learned));
    memcpy(g_SaveData.ability_stock,guest_stock,sizeof(guest_stock));
    guest_inventory_active=1;
}
MOD_HELPER void Online_ItemOwnerEnd(int slot) {
    if(slot!=1 || !guest_inventory_active)return;
    memcpy(guest_item_ids,g_SaveData.inventory_ids,sizeof(guest_item_ids));
    memcpy(guest_item_counts,g_SaveData.inventory_counts,sizeof(guest_item_counts));
    memcpy(guest_learned,g_SaveData.learned_abilities,sizeof(guest_learned));
    memcpy(guest_stock,g_SaveData.ability_stock,sizeof(guest_stock));
    memcpy(g_SaveData.inventory_ids,host_item_ids,sizeof(host_item_ids));
    memcpy(g_SaveData.inventory_counts,host_item_counts,sizeof(host_item_counts));
    memcpy(g_SaveData.learned_abilities,host_learned,sizeof(host_learned));
    memcpy(g_SaveData.ability_stock,host_stock,sizeof(host_stock));
    guest_inventory_active=0;
}
static MOD_HELPER void BeginPrivateRound(void) {
    int i;
    Battle_BuildCommandOrder();
    online.command_eligible = 0;
    for (i = 0; i < BATTLE_PARTY_CHARACTERS_COUNT; ++i) {
        u8 slot = g_Battle.command_order[i];
        if (slot < 2) online.command_eligible |= 1 << slot;
    }
    memcpy(round_item_ids, g_SaveData.inventory_ids, sizeof(round_item_ids));
    memcpy(round_item_counts, g_SaveData.inventory_counts, sizeof(round_item_counts));
    if(replica_running){memcpy(g_SaveData.inventory_ids,guest_item_ids,sizeof(guest_item_ids));memcpy(g_SaveData.inventory_counts,guest_item_counts,sizeof(guest_item_counts));}
    g_InputRepeatDelay = g_InputRepeatButtons = 0;
    for (i = 0; i < 2; ++i) round_equipment[i] = g_Game.members[i].chr.equip;
    g_SaveData.found_genes = replica_running ? checkpoint.guest_genes : checkpoint.found_genes;
    if (online.command_round == 0) private_auto_attack = 0;
    private_gene_reload = 0;
    online.command_round++;
    memset(&online.selected_command, 0, sizeof(online.selected_command));
    online.command_phase = BOF3_ONLINE_ROUND_SELECTING;
}

static MOD_HELPER void RestoreRoundItems(void) {
    memcpy(g_SaveData.inventory_ids, round_item_ids, sizeof(round_item_ids));
    memcpy(g_SaveData.inventory_counts, round_item_counts, sizeof(round_item_counts));
}

static MOD_HELPER void LockPrivateCommand(int slot, int escape) {
    const BattleTurn* turn = &g_Game.members[slot].u.turn;
    Bof3OnlineChoice* command = &online.selected_command;
    command->type = escape ? BATTLE_COMMAND_ESCAPE : turn->command.type;
    command->target = escape ? slot : turn->command.target;
    command->id = turn->command.id;
    command->item_slot = turn->choice;
    command->flags = (turn->action_flags.value & BATTLER_ACTION_ABILITY_ALT_POSE ? ONLINE_CHOICE_ABILITY_POSE : 0) |
                     (turn->damage_flags.value & BATTLER_DAMAGE_UNK_14 ? ONLINE_CHOICE_EQUIPMENT : 0);
    {
        const u8* equipment = (const u8*)&g_Game.members[slot].chr.equip;
        command->equipment_low = (1 << 24) | equipment[0] | (equipment[1] << 8) | (equipment[2] << 16);
        command->equipment_high = equipment[3] | (equipment[4] << 8) | (equipment[5] << 16);
    }
    if (command->type == BATTLE_COMMAND_ABILITY && command->id == ABILITY_ACCESSION) {
        int index;
        command->genes = g_Battle.gene_count << 15;
        for (index = 0; index < g_Battle.gene_count && index < ONLINE_MAX_GENES; ++index)
            command->genes |= g_Battle.genes[index] << (index * 5);
    }
    online.command_phase = BOF3_ONLINE_ROUND_LOCKED;
}

static MOD_HELPER void ApplyRoundEquipment(int slot, Equipment equipment) {
    PartyMember* member = &g_Game.members[slot];
    Character* saved = &g_SaveData.characters[member->character_index];
    PartyMember* previous;
    if (!memcmp(&saved->equip, &equipment, sizeof(equipment))) return;
    saved->equip = equipment;
    previous = g_Game.current;
    g_Game.current = member;
    Battle_RebuildPartyStats();
    g_Game.current = previous;
}

static MOD_HELPER void RestoreRoundEquipment(void) {
    int slot;
    for (slot = 0; slot < 2; ++slot) ApplyRoundEquipment(slot, round_equipment[slot]);
}

static MOD_HELPER void CommitRoundEquipment(int slot, const Bof3OnlineChoice* command) {
    static const u8 categories[] = {ITEM_CATEGORY_WEAPON, ITEM_CATEGORY_ARMOR, ITEM_CATEGORY_ARMOR,
        ITEM_CATEGORY_ARMOR, ITEM_CATEGORY_ACCESSORY, ITEM_CATEGORY_ACCESSORY};
    static const int limits[] = {WEAPON_COUNT, ARMOR_COUNT, ARMOR_COUNT, ARMOR_COUNT,
        ACCESSORY_COUNT, ACCESSORY_COUNT};
    Equipment equipment = round_equipment[slot];
    u8* items = (u8*)&equipment;
    int index;
    if (command->type < 0 || (!command->equipment_low && !command->equipment_high)) return;
    for (index = 0; index < (int)sizeof(equipment); ++index) {
        int packed = index < 3 ? command->equipment_low : command->equipment_high;
        u8 item = (u8)(packed >> ((index % 3) * 8));
        u8 category = categories[index];
        if (items[index] == item || item >= limits[index]) continue;
        if (item && ((Item_GetEquipability(category, item) &
                (1 << g_CharSlot[g_Game.members[slot].chr.character_id])) == 0 ||
                !Item_Remove(category, item, 1, 0))) continue;
        if (items[index]) Item_Add(category, items[index], 1, 0);
        items[index] = item;
    }
    ApplyRoundEquipment(slot, equipment);
}

MOD_HELPER void Online_ApplyBattleGenes(int slot) {
    int index, count, packed;
    if (online.command_phase != BOF3_ONLINE_ROUND_RESOLVING || slot < 0 || slot > 1) return;
    packed = resolved_choices[slot].genes;
    count = packed >> 15;
    g_Battle.gene_count = 0;
    g_BattleGeneAPCost[0] = 0;
    for (index = 0; index < count && index < ONLINE_MAX_GENES; ++index) {
        int gene = (packed >> (index * 5)) & 31;
        if (gene >= GENE_ID_COUNT || !((slot ? checkpoint.guest_genes : checkpoint.found_genes) & (1u << gene)))
            continue;
        g_Battle.genes[g_Battle.gene_count++] = gene;
        g_BattleGeneAPCost[0] += g_GeneAPCosts[gene];
    }
}

static MOD_HELPER int ReserveRoundItem(const Bof3OnlineChoice* command) {
    int category = command->id >> BYTE_WIDTH;
    int item = command->id & BYTE_MASK;
    int index = command->item_slot;
    u8* ids;
    u8* counts;
    if (category >= ITEM_STANDARD_CATEGORY_COUNT || index >= INV_SLOTS_PER_CATEGORY || !item) return 0;
    ids = g_ItemCategoryIds[category];
    counts = g_ItemCategoryCounts[category];
    if (ids[index] != item || !counts[index]) return 0;
    if (--counts[index] == 0) ids[index] = 0;
    return 1;
}

static MOD_HELPER void ApplyRoundChoice(int slot, const Bof3OnlineChoice* command) {
    BattleTurn* turn = &g_Game.members[slot].u.turn;
    int type = command->type;
    turn->damage_flags.value &= ~(BATTLER_DAMAGE_UNK_14 | BATTLER_DAMAGE_DEFENDING |
                                  BATTLER_DAMAGE_EXAMINING);
    turn->action_flags.value &= ~BATTLER_ACTION_ABILITY_ALT_POSE;
    if (!(online.command_eligible & (1 << slot))) return;
    if (type < BATTLE_COMMAND_EXAMINE || type > BATTLE_COMMAND_ITEM ||
        command->target < 0 || command->target > BYTE_MASK || command->id < 0 ||
        command->id > HALF_MASK || command->item_slot < 0 || command->item_slot > BYTE_MASK)
        type = BATTLE_COMMAND_DEFEND;
    if (type == BATTLE_COMMAND_ABILITY && command->id >= ABILITY_COUNT) type = BATTLE_COMMAND_DEFEND;
    if (type == BATTLE_COMMAND_ITEM) {
        if (command->flags & ONLINE_CHOICE_EQUIPMENT) turn->damage_flags.value |= BATTLER_DAMAGE_UNK_14;
        else if (!ReserveRoundItem(command)) type = BATTLE_COMMAND_DEFEND;
    }
    turn->command.type = type;
    turn->command.target = type == BATTLE_COMMAND_DEFEND ? slot : command->target;
    turn->command.id = command->id;
    turn->choice = command->item_slot;
    /* Native Examine changes evasion and reprisal eligibility during enemy turns. */
    if (type == BATTLE_COMMAND_EXAMINE) turn->damage_flags.value |= BATTLER_DAMAGE_EXAMINING;
    if (type == BATTLE_COMMAND_DEFEND) turn->damage_flags.value |= BATTLER_DAMAGE_DEFENDING;
    if (type == BATTLE_COMMAND_ABILITY && (command->flags & ONLINE_CHOICE_ABILITY_POSE))
        turn->action_flags.value |= BATTLER_ACTION_ABILITY_ALT_POSE;
    g_Game.members[slot].header.mode = 2;
}

static MOD_HELPER void ResolvePrivateRound(void) {
    int slot;
    int escape = resolved_choices[0].type == BATTLE_COMMAND_ESCAPE ||
                 resolved_choices[1].type == BATTLE_COMMAND_ESCAPE;
    memset(round_random_events, 0, sizeof(round_random_events));
    g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
    RestoreRoundItems();
    RestoreRoundEquipment();
    round_applying=1;
    for (slot = 0; slot < 2; ++slot){Online_ItemOwnerBegin(slot);CommitRoundEquipment(slot,&resolved_choices[slot]);Online_ItemOwnerEnd(slot);}
    Battle_ClearMenuPanels();
    g_UIPanelTasks[21].active = 0;
    g_UIPanelTasks[2].state = g_UIPanelTasks[3].state = 2;
    /* An open item or ability menu queues an indefinite description in panel 20. */
    g_BattleMessageActive = g_BattleMessageReadIndex = g_BattleMessageWriteIndex = 0;
    g_UIPanelTasks[20].state = 0;
    g_UIPanelTasks[20].pos.vy = -22;
    g_UICursorFrameActive = 0;
    g_InputRepeatDelay = g_InputRepeatButtons = 0;
    ResetOnlineCommandMenu();
    if (escape) {
        for (slot = 0; slot < 2; ++slot) {
            BattleTurn* turn = &g_Game.members[slot].u.turn;
            turn->command.type = BATTLE_COMMAND_EXAMINE;
            turn->damage_flags.value &= ~BATTLER_DAMAGE_EXAMINING;
        }
        g_Battle.phase.step = 4;
        g_Battle.phase.sub_step = 6;
    } else {
        for (slot = 0; slot < 2; ++slot){Online_ItemOwnerBegin(slot);ApplyRoundChoice(slot,&resolved_choices[slot]);Online_ItemOwnerEnd(slot);}
        g_Battle.phase.mode = BATTLE_MODE_TURN_SETUP;
        g_Battle.step_counter = 0xE;
    }
    round_applying=0;
    online.selected_command = resolved_choices[replica_running ? 1 : 0];
    online.command_phase = BOF3_ONLINE_ROUND_RESOLVING;
    resolved_round = 0;
}

static MOD_HELPER int PrivateRoundDispatch(void) {
    int slot = replica_running ? 1 : 0;
    if (online.command_phase == BOF3_ONLINE_ROUND_IDLE) {
        if (g_Battle.phase.step != 0) ResetOnlineCommandMenu();
        BeginPrivateRound();
        return 1;
    }
    if (online.command_phase == BOF3_ONLINE_ROUND_LOCKED) return 0;
    if (g_Battle.phase.step == 1 && g_Battle.command_count > 0) {
        LockPrivateCommand(slot, 0);
        return 0;
    }
    if (g_Battle.phase.step == 4 && g_Battle.phase.sub_step == 6) {
        LockPrivateCommand(slot, 1);
        return 0;
    }
    if (g_Battle.phase.step == 1) {
        if (!(online.command_eligible & (1 << slot))) {
            online.command_phase = BOF3_ONLINE_ROUND_LOCKED;
            return 0;
        }
        memset(g_Battle.command_order, GAME_NONE, sizeof(g_Battle.command_order));
        g_Battle.command_order[0] = (u8)slot;
    }
    if ((g_Battle.phase.step == 4 && g_Battle.phase.sub_step == 5) ||
        (g_Battle.phase.step == 1 && private_auto_attack)) {
        BattleTurn* turn = &g_Game.members[slot].u.turn;
        private_auto_attack = 1;
        turn->command.type = BATTLE_COMMAND_ATTACK;
        turn->command.target = Battle_TargetNext(BATTLE_PARTY_CHARACTERS_COUNT);
        LockPrivateCommand(slot, 0);
        return 0;
    }
    return 1;
}

static MOD_HELPER void BattleFrameSeed(int frame) {
    srand(((u32)checkpoint.revision * 0x45d9f3bu) ^ ((u32)frame * 0x9e3779b9u));
}

MOD_HELPER void Online_BattleSeedEvent(enum OnlineBattleRandomEvent event) {
    u32 occurrence;
    if (!recording_frame && !replica_frame_active) return;
    /* Script animations can complete on different replay frames. Each native
     * action decision and hit uses its position in the round for its rolls. */
    occurrence = ++round_random_events[event];
    srand((u32)checkpoint.revision * 0x45d9f3bu ^
          (u32)online.command_round * 0x85ebca6bu ^
          ((u32)event + 1) * 0xc2b2ae35u ^ occurrence * 0x9e3779b9u);
}

/* A replay wait did not build the next ordering table. Consume this signal
 * at the next SYS_Main presentation boundary, before either VRAM buffer
 * is cleared, drawn, or made visible. No battle state is advanced here. */
static MOD_HELPER int WaitOnlineBattleFrame(void) {
    hold_battle_presentation = 1;
    return 0;
}

MOD_HELPER int Online_BattleHoldPresentation(void) {
    int held = hold_battle_presentation || setup_preview_loading;
    hold_battle_presentation = 0;
    if (held) {
        unsigned count = ++held_battle_presentations;
        if (getenv("BOF3_ONLINE_SCANOUT_AUDIT") && (count & (count - 1)) == 0)
            printf("ONLINE_PRESENT_HOLD count=%u\n", count);
    }
    return held;
}

/* Hash actual combat values rather than native addresses or transient
 * presentation state. Boundaries must agree before the next round can start. */
static MOD_HELPER u32 BattleBoundaryFingerprint(void) {
    int i;
    u32 hash = 2166136261u;
#define ONLINE_HASH(v) (hash = (hash ^ (u32)(v)) * 16777619u)
    ONLINE_HASH(g_Battle.round);
    ONLINE_HASH(g_Battle.outcome.result);
    ONLINE_HASH(g_Battle.outcome.reward_exp);
    ONLINE_HASH(g_Battle.outcome.reward_zenny);
    for (i = 0; i < 2; ++i) {
        Character* c = &g_Game.members[i].chr;
        ONLINE_HASH(c->character_id);
        ONLINE_HASH(c->hp); ONLINE_HASH(c->ap); ONLINE_HASH(c->status);
    }
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        EnemyBattler* e = &g_BattleEnemyBattlers[i];
        ONLINE_HASH(e->header.flags & ACTOR_FLAG_IN_USE);
        if (e->header.flags & ACTOR_FLAG_IN_USE) {
            ONLINE_HASH(e->hp); ONLINE_HASH(e->ap); ONLINE_HASH(e->status);
        }
    }
#undef ONLINE_HASH
    return hash & 0x00ffffffu;
}

/* Realtime frames also cover account-owned mutable skill and item records.
 * This is separate from the legacy 24-bit round-boundary wire receipt. */
static MOD_HELPER u32 RealtimeFingerprint(void) {
    u32 hash=BattleBoundaryFingerprint();
    unsigned i,slot;
    const u8 *bytes;
#define RT_HASH_ARRAY(a) do { bytes=(const u8*)(a); for(i=0;i<sizeof(a);++i)hash=(hash^bytes[i])*16777619u; } while(0)
    RT_HASH_ARRAY(g_SaveData.inventory_ids);
    RT_HASH_ARRAY(g_SaveData.inventory_counts);
    RT_HASH_ARRAY(guest_item_ids);
    RT_HASH_ARRAY(guest_item_counts);
    RT_HASH_ARRAY(g_SaveData.learned_abilities);
    RT_HASH_ARRAY(g_SaveData.ability_stock);
    RT_HASH_ARRAY(guest_learned);
    RT_HASH_ARRAY(guest_stock);
    for(slot=0;slot<2;++slot){
        bytes=(const u8*)&g_Game.members[slot].chr.abilities;
        for(i=0;i<sizeof(AbilitySet);++i)hash=(hash^bytes[i])*16777619u;
    }
#undef RT_HASH_ARRAY
    return hash;
}
static MOD_HELPER void TraceOnlineBattleState(const char* phase, int frame) {
    int i;
    if (!getenv("BOF3_ONLINE_BATTLE_STATE_TRACE")) return;
    printf("ONLINE_STATE %s frame=%d revision=%d net_round=%d native_round=%u mode=%u.%u.%u"
           " alive=%u/%u eligible=%d result=%u exp=%u zenny=%u hash=%06x flags=%x"
           " formation=%u action=%u>%u calc=%u/%u/%u",
           phase, frame, checkpoint.revision, online.command_round, g_Battle.round,
           g_Battle.phase.mode, g_Battle.phase.step, g_Battle.phase.sub_step,
           g_Battle.living_party_count, g_Battle.living_enemy_count, online.command_eligible,
           g_Battle.outcome.result, g_Battle.outcome.reward_exp, g_Battle.outcome.reward_zenny,
           BattleBoundaryFingerprint(), g_Battle.flags, g_SaveData.party.formation,
           g_Battle.active_battler, g_Battle.target, g_BattleCalcStats[1].power,
           g_BattleCalcStats[0].defense, g_BattleCalcStats[0].evasion);
    for (i = 0; i < 2; ++i) {
        const PartyMember* member = &g_Game.members[i];
        printf(" p%d=%u,%u,%u,%x,%u.%u,%u>%u,def=%u,eva=%u,damage=%x", i,
               member->chr.character_id, member->chr.hp, member->chr.ap, member->chr.status,
               member->header.mode, member->header.step, member->u.turn.command.type,
               member->u.turn.command.target, member->chr.stats.defense,
               member->chr.stats.evasion, member->u.turn.damage_flags.value);
    }
    for (i = 0; i < BATTLE_ENEMY_SLOT_COUNT; ++i) {
        const EnemyBattler* enemy = &g_BattleEnemyBattlers[i];
        if (enemy->header.flags & ACTOR_FLAG_IN_USE)
            printf(" e%d=%u,%u,%x", i, enemy->hp, enemy->ap, enemy->status);
    }
    puts("");
    fflush(stdout);
}

/* Only the host decides where a replay round ends. A guest can reach a
 * command boundary before the host's final presentation/voice ticks. Those
 * trailing frames must never become the next round's RNG/input stream. */
static MOD_HELPER int DrainRoundBoundary(int result) {
    while (!replica_round_boundary && online.replay_consumed < replica_received) {
        const Bof3OnlineBattleFrame* frame = &replica_frames[online.replay_consumed % BOF3_ONLINE_REPLAY_WINDOW];
        if ((frame->flags & ONLINE_FRAME_ROUND_START) ||
            ((frame->flags & ONLINE_FRAME_ROUND_END) && result) ||
            ((frame->flags & ONLINE_FRAME_RESULT) && !result)) {
            printf("ONLINE replay boundary mismatch round=%d frame=%d result=%d flags=%u\n",
                   online.command_round, online.replay_consumed + 1, result, frame->flags);
            online.replay_failed = replica_abort = 1;
            return 0;
        }
        ++online.replay_consumed;
        if (frame->flags & (ONLINE_FRAME_ROUND_END | ONLINE_FRAME_RESULT)) {
            replica_round_boundary = frame->flags;
            printf("ONLINE replay boundary aligned round=%d frame=%d\n", online.command_round, online.replay_consumed);
        }
    }
    online.rt_active=OnlineRt_Active()||rt_trace_running;
    online.replay_backlog = replica_received - online.replay_consumed;
    if (replica_round_boundary) {
        TraceOnlineBattleState("boundary", online.replay_consumed);
        u32 expected = replica_round_boundary >> 8;
        u32 actual = BattleBoundaryFingerprint();
        if (!(replica_round_boundary & (result ? ONLINE_FRAME_RESULT : ONLINE_FRAME_ROUND_END)) || expected != actual) {
            printf("ONLINE replay boundary state mismatch round=%d frame=%d expected=%06x actual=%06x\n",
                   online.command_round, online.replay_consumed, expected, actual);
            online.replay_failed = replica_abort = 1;
            return 0;
        }
    }
    return replica_round_boundary != 0;
}

MOD_HELPER int Online_BattleRealtimeRequest(u32 actor_id,u32 key,u32 target_id,u32 selector,u32 estimated_tick){
    int result;
    u32 *action;
    if(replica_running){
        if(!rt_trace_running||!guest_joined||!guest_spawned)return 0;
        online.rt_intent[0]=checkpoint.revision;online.rt_intent[1]=actor_id;
        if(!++rt_sent_sequence)++rt_sent_sequence;
        online.rt_intent[2]=rt_sent_sequence;online.rt_intent[3]=key;
        online.rt_intent[4]=target_id;online.rt_intent[5]=target_id?0:selector;
        online.rt_intent[6]=estimated_tick;
        return 1;
    }
    result=OnlineRt_ApplyIntent(actor_id,key,target_id,selector);
    if(result&&recording_frame&&rt_trace_running){
        action=recorded_frame.rt_action[0];action[0]=actor_id;action[1]=key;action[2]=target_id;action[3]=selector;
    }
    return result;
}
MOD_HELPER void Online_BattleRealtimeInputs(void){
    unsigned slot;
    if(replica_running&&replica_frame_active&&rt_trace_running){
        for(slot=0;slot<2;++slot){
            u32 *a=rt_replica_actions[slot];
            if(a[0]&&!OnlineRt_ApplyIntent(a[0],a[1],a[2],a[3])){
                printf("BOF3_RT_REPLAY_INTENT_DIVERGENCE tick=%u slot=%u\n",OnlineRt_Tick(),slot);online.replay_failed=replica_abort=1;
            }
        }
    }else if(!replica_running&&rt_trace_running&&rt_guest_command[0]){
        if(guest_joined&&guest_spawned&&!guest_departed&&OnlineRt_RemoteIntent((u32)guest_joined,rt_guest_command)){
            u32 *a=recorded_frame.rt_action[1];
            a[0]=rt_guest_command[1];a[1]=rt_guest_command[3];a[2]=rt_guest_command[4];a[3]=rt_guest_command[5];
            if(a[2]){
                unsigned i;for(i=0;i<COMBATANT_COUNT;++i)if(OnlineRt_ActorId(i)==a[2]){a[3]=i;break;}
            }
        }
        memset(rt_guest_command,0,sizeof(rt_guest_command));
    }
}
/* The host executes the original enemy AI. Replica frames consume the
 * selected command/ability/target, not a second target RNG roll. */
MOD_HELPER int Online_BattleRealtimeEnemyChoice(unsigned slot,unsigned *action,unsigned *id,unsigned *target){
    u32 word;
    if(slot<3||slot>=3+BOF3_ONLINE_RT_ENEMIES)return -1;
    if(!replica_running||!replica_frame_active||!rt_trace_running)return 0;
    word=rt_replica_enemy[slot-3];
    if(!(word&0x80000000u))return -1;
    *action=(word>>16)&255u;*id=(word>>8)&255u;*target=word&255u;
    return 1;
}
MOD_HELPER void Online_BattleRealtimeEnemyRecord(unsigned slot,unsigned action,unsigned id,unsigned target){
    if(!replica_running&&recording_frame&&rt_trace_running&&slot>=3&&slot<3+BOF3_ONLINE_RT_ENEMIES)
        recorded_frame.rt_enemy[slot-3]=0x80000000u|((action&255u)<<16)|((id&255u)<<8)|(target&255u);
}
static MOD_HELPER void RealtimeHostAdmission(BattleEffect *effects){
    if(!battle_template_ready){
        guest_template=g_Game.members[0];guest_template.chr=before_battle.characters[g_Game.members[0].character_index];
        guest_effect_template=effects[0];battle_template_ready=1;battle_revision++;
    }
    if(guest_departed&&!guest_spawned){
        guest_joined=guest_departed=0;rt_trace_running=0;online.battle_waiting=0;
    }
    if(guest_departed&&guest_spawned&&OnlineRt_CanSnapshot()){
        if(OnlineRt_RemoveParticipant(1)){
            RemoveGuestBattler(effects);rt_trace_running=0;online.battle_waiting=0;
            memset(rt_guest_command,0,sizeof(rt_guest_command));
        }
    }
    if(guest_offer&&online.battle_waiting!=1&&OnlineRt_CanSnapshot()){
        guest_template=g_Game.members[0];guest_template.chr=guest_profile;guest_effect_template=effects[0];
        if(g_Battle.dragon_form||!FindGuestFormation(effects)||!PrepareGuestSound()){
            guest_offer=0;guest_admission_rejected=1;online.battle_waiting=3;
        }else{
            battle_revision++;CaptureBattleCheckpointMode(1);online.battle_waiting=1;
            printf("BOF3_RT_JOIN_PREPARE tick=%u revision=%d\n",OnlineRt_Tick(),battle_revision);
        }
    }
    if(guest_joined&&!guest_spawned&&!guest_departed&&OnlineRt_CanSnapshot()){
        guest_template=g_Game.members[0];guest_template.chr=guest_profile;guest_effect_template=effects[0];
        if(!FindGuestFormation(effects)||!PrepareGuestSound()){
            guest_admission_rejected=1;online.battle_waiting=3;return;
        }
        AddGuestBattler(effects);
        if(!OnlineRt_AddParticipant(1)){
            RemoveGuestBattler(effects);guest_admission_rejected=1;online.battle_waiting=3;return;
        }
        battle_revision++;
        if(!OnlineRt_BindRemote((u32)battle_revision,(u32)guest_joined)){
            OnlineRt_RemoveParticipant(1);RemoveGuestBattler(effects);guest_admission_rejected=1;online.battle_waiting=3;return;
        }
        CaptureBattleCheckpointMode(2);
        if(!checkpoint.rt_state_count){online.replay_failed=1;return;}
        online.battle_waiting=0;memset(round_random_events,0,sizeof(round_random_events));rt_trace_running=1;
        printf("BOF3_RT_JOIN_LIVE tick=%u revision=%d guest=%u\n",OnlineRt_Tick(),battle_revision,OnlineRt_ActorId(1));
    }
}
MOD_HELPER int Online_BattlePadBegin(BattleEffect* effects) {
    int resolved, started = 0;
    if (!battle_saved) return 1;
    if(save_wait_sequence && guest_departed && !replica_running){save_wait_sequence=0;online.save_kind=0;}
    if(save_wait_sequence)return WaitOnlineBattleFrame();
    if(replica_running&&replica_ready&&checkpoint.realtime_mode&&g_Battle.phase.mode!=BATTLE_MODE_RESULT){
        if(rt_snapshot_pending){
            if(!EMI_IsReady())return WaitOnlineBattleFrame();
            rt_snapshot_pending=0;ApplyBattleCheckpoint(effects);
            return WaitOnlineBattleFrame();
        }
        if(!rt_trace_running||!guest_joined)return WaitOnlineBattleFrame();
        if(online.replay_consumed>=replica_received)return WaitOnlineBattleFrame();
        {
            const Bof3OnlineBattleFrame *frame=&replica_frames[online.replay_consumed%BOF3_ONLINE_REPLAY_WINDOW];
            if(!(frame->flags&ONLINE_FRAME_REALTIME)){online.replay_failed=replica_abort=1;return WaitOnlineBattleFrame();}
            if((frame->flags&ONLINE_FRAME_EMI_READY)&&!EMI_IsReady())return WaitOnlineBattleFrame();
            replica_frame_active=1;replica_frame_flags=frame->flags;
            memcpy(rt_replica_actions,frame->rt_action,sizeof(rt_replica_actions));memcpy(rt_replica_enemy,frame->rt_enemy,sizeof(rt_replica_enemy));rt_expected_hash=frame->rt_hash;
            BattleFrameSeed(online.replay_consumed+1);
            if(OnlineRt_Active())OnlineRt_Frame();
            return 1;
        }
    }
    if(!replica_running&&OnlineRt_Active()){
        RealtimeHostAdmission(effects);
        /* Native effects and reactions drain normally. Continuous overlapping
         * new casts must not starve either of the two insertion snapshots. */
        OnlineRt_SetBoundaryRequested(
            (guest_offer&&online.battle_waiting!=1)||
            (guest_joined&&!guest_spawned&&!guest_departed)||
            (guest_departed&&guest_spawned));
    }
    if(!replica_running&&rt_trace_running&&g_Battle.phase.mode!=BATTLE_MODE_RESULT){
        memset(&recorded_frame,0,sizeof(recorded_frame));
        recording_frame=1;recorded_frame.flags=ONLINE_FRAME_REALTIME|(EMI_IsReady()?ONLINE_FRAME_EMI_READY:0);
        BattleFrameSeed(online.replay_recorded+1);
        if(OnlineRt_Active())OnlineRt_Frame();
        return 1;
    }
    if (OnlineRt_Active()&&!replica_running) OnlineRt_Frame();
    if (g_PadStates[0].pressed & g_InputMasks[BATTLE_INPUT_CANCEL]) private_auto_attack = 0;
    /* The last combat frame is authoritative. Native results (including
     * confirmation, EXP panels and field audio reload) run locally thereafter. */
    if (g_Battle.phase.mode == BATTLE_MODE_RESULT) {
        if(rt_save_sequence)return WaitOnlineBattleFrame();
        if (replica_running && online.battle_end == 0 &&
            (!DrainRoundBoundary(1) || !replica_outcome))
            return WaitOnlineBattleFrame();
        if(last_saved_round!=((SharedBattle()||replica_running)?online.command_round:(int)g_Battle.round)){
            online.battle_open=0;online.battle_end=g_Battle.outcome.result & BATTLE_RESULT_VICTORY?3:g_Battle.outcome.result & BATTLE_RESULT_DEFEAT?5:4;
            PublishBattleSave(0);return WaitOnlineBattleFrame();
        }
        return 1;
    }
    if (replica_running && replica_outcome && online.replay_consumed >= replica_received) {
        /* Local voice or presentation timing can outlive the final combat frame. */
        if (replica_outcome == 3 || replica_outcome == 5) {
            int i;
            int wanted = replica_outcome == 3 ? BATTLE_RESULT_VICTORY : BATTLE_RESULT_DEFEAT;
            Online_BattleTrace("terminal", replica_outcome, 0, 0);
            for (i = 0; i < BATTLE_EFFECT_COUNT; ++i)
                if (effects[i].header.flags && effects[i].slot_mode == BATTLE_EFFECT_MODE_ACTION) break;
            if (i < BATTLE_EFFECT_COUNT || !(g_Battle.outcome.result & wanted)) {
                online.replay_failed = replica_abort = 1;
                return WaitOnlineBattleFrame();
            }
            Battle_ClearMenuPanels();
            Battle_WaitVoiceSlots();
            if (g_Battle.phase.mode == BATTLE_MODE_RESULT) g_Battle.phase.sub_step = 0;
            return g_Battle.phase.mode == BATTLE_MODE_RESULT;
        }
    }
    if (replica_running && replica_ready && !guest_joined) return WaitOnlineBattleFrame();
    if (g_Battle.phase.mode == BATTLE_MODE_COMMANDS && g_Battle.phase.step == 0 &&
        online.command_phase == BOF3_ONLINE_ROUND_RESOLVING) {
        if (replica_running && !DrainRoundBoundary(0)) return WaitOnlineBattleFrame();
        PublishBattleSave(0);
        online.command_phase = BOF3_ONLINE_ROUND_IDLE;
        replica_round_boundary = 0;
        if(save_wait_sequence)return WaitOnlineBattleFrame();
    }
    if(!guest_spawned && !replica_running && g_Battle.phase.mode==BATTLE_MODE_COMMANDS && g_Battle.phase.step==0 && g_Battle.round>0 && last_saved_round!=(int)g_Battle.round){PublishBattleSave(0);if(save_wait_sequence)return WaitOnlineBattleFrame();}
    resolved = online.command_phase != BOF3_ONLINE_ROUND_IDLE &&
               online.command_phase != BOF3_ONLINE_ROUND_RESOLVING &&
               resolved_round == online.command_round && SharedBattle();
    if (resolved && g_Battle.phase.step == 4 && g_Battle.phase.sub_step == 7) {
        /* A deadline can interrupt the gene picker while its archive is active. */
        if (!EMI_IsReady()) return WaitOnlineBattleFrame();
        if (!private_gene_reload) {
            private_gene_reload = 1;
            EMI_ArchiveLoad(EMI_SLOT_BATL_RE2);
            return WaitOnlineBattleFrame();
        }
        GFX_PaletteCopy(27);
        g_GfxPalettePending = 1;
    }
    if (replica_running && replica_ready && (resolved || online.command_phase == BOF3_ONLINE_ROUND_RESOLVING)) {
        const Bof3OnlineBattleFrame* frame;
        if (online.replay_consumed >= replica_received) return WaitOnlineBattleFrame();
        frame = &replica_frames[online.replay_consumed % BOF3_ONLINE_REPLAY_WINDOW];
        if ((frame->flags & ONLINE_FRAME_EMI_READY) && !EMI_IsReady()) return WaitOnlineBattleFrame();
        if (resolved) {
            if (!(frame->flags & ONLINE_FRAME_ROUND_START)) {
                printf("ONLINE replay missing round start frame=%d round=%d\n", online.replay_consumed + 1, online.command_round);
                online.replay_failed = replica_abort = 1;
                return WaitOnlineBattleFrame();
            }
            replica_round_boundary = 0;
            ResolvePrivateRound();
        } else if (frame->flags & ONLINE_FRAME_ROUND_START) {
            online.replay_failed = replica_abort = 1;
            return WaitOnlineBattleFrame();
        }
        starter_pad = g_PadStates[0];
        /* Private selection uses each user's own controls. Only the host's
         * authored replay ticks use the host's input and message timing. */
        memcpy(replica_local_masks, g_InputMasks, sizeof(replica_local_masks));
        replica_local_message_speed = g_SaveData.message_speed;
        memcpy(g_InputMasks, checkpoint.host_input_masks, sizeof(checkpoint.host_input_masks));
        g_SaveData.message_speed = checkpoint.host_message_speed;
        battle_pad_overridden = replica_frame_active = 1;
        replica_frame_flags = frame->flags;
        g_PadStates[0].previous = replica_previous_pad;
        g_PadStates[0].held = (u16)frame->pad;
        g_PadStates[0].pressed = (u16)(frame->pad >> 16);
        replica_previous_pad = g_PadStates[0].held;
        BattleFrameSeed(online.replay_consumed + 1);
        TraceOnlineBattleState("begin", online.replay_consumed + 1);
    } else if (!replica_running && SharedBattle()) {
        if (resolved && EMI_IsReady()) { ResolvePrivateRound(); started = 1; }
        if (online.command_phase == BOF3_ONLINE_ROUND_RESOLVING) {
            memset(&recorded_frame,0,sizeof(recorded_frame));
            recording_frame = 1;
            recorded_frame.pad = g_PadStates[0].held | ((u32)g_PadStates[0].pressed << 16);
            recorded_frame.flags = (EMI_IsReady() ? ONLINE_FRAME_EMI_READY : 0) |
                                   (started ? ONLINE_FRAME_ROUND_START : 0);
            BattleFrameSeed(online.replay_recorded + 1);
            TraceOnlineBattleState("begin", online.replay_recorded + 1);
        }
    }
    return 1;
}

/* Absolute guest checkpoint, owned by the encounter host. Transmitted
 * before the corresponding trace frames so a disconnected guest cannot
 * observe a committed resource change that the server has never seen. */
static MOD_HELPER void CaptureRealtimeGuestJournal(void){
    const Character *c=&g_Game.members[1].chr;
    const u8 *b;
    u32 hash=2166136261u,status;
    unsigned i;
    if(replica_running||!rt_trace_running||!guest_spawned||!guest_joined)return;
    status=c->status&(STATUS_KO|STATUS_LOW_HP|STATUS_POISONED|STATUS_CONFUSED);
#define RT_JOURNAL_HASH(v) (hash=(hash^(u32)(v))*16777619u)
    RT_JOURNAL_HASH(c->character_id);RT_JOURNAL_HASH(c->hp);RT_JOURNAL_HASH(c->ap);RT_JOURNAL_HASH(status);RT_JOURNAL_HASH(c->willpower);
    b=(const u8*)guest_item_ids;for(i=0;i<sizeof(guest_item_ids);++i)RT_JOURNAL_HASH(b[i]);
    b=(const u8*)guest_item_counts;for(i=0;i<sizeof(guest_item_counts);++i)RT_JOURNAL_HASH(b[i]);
    b=(const u8*)&c->abilities;for(i=0;i<sizeof(c->abilities);++i)RT_JOURNAL_HASH(b[i]);
    b=(const u8*)guest_learned;for(i=0;i<sizeof(guest_learned);++i)RT_JOURNAL_HASH(b[i]);
    b=guest_stock;for(i=0;i<sizeof(guest_stock);++i)RT_JOURNAL_HASH(b[i]);
#undef RT_JOURNAL_HASH
    if(online.rt_guest_journal[0]==checkpoint.revision&&rt_journal_hash==hash)return;
    rt_journal_hash=hash;
    online.rt_guest_journal[0]=checkpoint.revision;online.rt_guest_journal[1]=(int32_t)OnlineRt_Tick();
    online.rt_guest_journal[2]=c->character_id;online.rt_guest_journal[3]=c->hp;online.rt_guest_journal[4]=c->ap;
    online.rt_guest_journal[5]=status;online.rt_guest_journal[6]=c->willpower;
    memcpy(&online.rt_guest_journal[7],guest_item_ids,sizeof(guest_item_ids));
    memcpy(&online.rt_guest_journal[7+sizeof(guest_item_ids)/4],guest_item_counts,sizeof(guest_item_counts));
    memcpy(&online.rt_guest_journal[263],&c->abilities,sizeof(c->abilities));
    memcpy(&online.rt_guest_journal[273],guest_learned,sizeof(guest_learned));
    memcpy(&online.rt_guest_journal[281],guest_stock,sizeof(guest_stock));
}
MOD_HELPER void Online_BattlePadEnd(void) {
    if(OnlineRt_Active()&&(!replica_running||replica_frame_active))PublishRealtimeCheckpoint();
    if(recording_frame&&rt_trace_running)CaptureRealtimeGuestJournal();
    if (recording_frame) {
        TraceOnlineBattleState("end", online.replay_recorded + 1);
        if (g_Battle.phase.mode == BATTLE_MODE_COMMANDS && g_Battle.phase.step == 0)
            recorded_frame.flags |= ONLINE_FRAME_ROUND_END;
        else if (g_Battle.phase.mode == BATTLE_MODE_RESULT)
            recorded_frame.flags |= ONLINE_FRAME_RESULT;
        if(recorded_frame.flags&ONLINE_FRAME_REALTIME)
            recorded_frame.rt_hash=RealtimeFingerprint();
        if (recorded_frame.flags & (ONLINE_FRAME_ROUND_END | ONLINE_FRAME_RESULT))
            recorded_frame.flags |= BattleBoundaryFingerprint() << 8;
        online.replay_frames[online.replay_recorded % BOF3_ONLINE_REPLAY_WINDOW] = recorded_frame;
        online.replay_recorded++;
        recording_frame = 0;
    }
    if (replica_frame_active) {
        if((replica_frame_flags&ONLINE_FRAME_REALTIME)&&rt_expected_hash!=RealtimeFingerprint()){
            printf("BOF3_RT_REPLAY_DIVERGENCE frame=%d expected=%08x actual=%08x\n",online.replay_consumed+1,rt_expected_hash,RealtimeFingerprint());
            online.replay_failed=replica_abort=1;
        }
        TraceOnlineBattleState("end", online.replay_consumed + 1);
        online.replay_consumed++;
        if (replica_frame_flags & (ONLINE_FRAME_ROUND_END | ONLINE_FRAME_RESULT))
            replica_round_boundary = replica_frame_flags;
        replica_frame_active = 0;
        PublishBattle(0);
    }
    if (battle_pad_overridden) {
        g_PadStates[0] = starter_pad;
        memcpy(g_InputMasks, replica_local_masks, sizeof(replica_local_masks));
        g_SaveData.message_speed = replica_local_message_speed;
        battle_pad_overridden = 0;
    }
}

MOD_HELPER int Online_BattleEmiReady(int ready) {
    return ready && (!replica_frame_active || (replica_frame_flags & ONLINE_FRAME_EMI_READY));
}

/* Native type-zero map payload boundary. The validated in-memory replacement
 * is scoped to an admitted ONLINE world; the optional receipt exposes only
 * sizes and a non-asset hash. */
MOD_HELPER int Online_BorrowedFloor(s32 column,s32 row,void* primitive,s32* flags) {
    const int index=Online_AreaIndex(online_area_current);
    POLY_FT4* prim=(POLY_FT4*)primitive;
    unsigned w,h,id;
    if(index<0||!Online_InField()||!online_area_applied||!online_floor_count[index])return 0;
    w=online_modified_area[index][0];h=online_modified_area[index][1];
    if(column<1||row<1||(unsigned)column>=w-1||(unsigned)row>=h-1)return 0;
    const unsigned ref=online_floor_material[index][row*w+column];
    id=ref&0x7ffu;
    if(!id)return 0;
    *flags=(s32)(ref&0xc000u);
    if(getenv("BOF3_M5_AREA_AUDIT")){
        static unsigned seen_order;
        unsigned bit=1u<<((ref>>14)&3u);
        if(!(seen_order&bit)){
            printf("M5_BORROW_FLOOR_ORDER id=%u flags=%04x\n",id,(unsigned)*flags);
            fflush(stdout);seen_order|=bit;
        }
    }
    prim->clut=(u16)(0x8000u|id);
    prim->tpage=0x8000u;
    prim->r0=prim->g0=prim->b0=0x80;
    SetSemiTrans(prim,0);
    setUV4(prim,0,0,0,0,0,0,0,0);
    return 1;
}
MOD_HELPER int Online_BorrowedWall(s32 column,s32 row,s32 side,void* primitive,s32* word) {
    int index=Online_AreaIndex(online_area_current);
    POLY_FT4* prim=(POLY_FT4*)primitive;
    unsigned w,h,ref;
    if(index<0||!Online_InField()||!online_area_applied||!online_floor_count[index]||side<1||side>2)return 0;
    w=online_modified_area[index][0];h=online_modified_area[index][1];
    if(column<1||row<1||(unsigned)column>=w-1||(unsigned)row>=h-1)return 0;
    ref=online_wall_material[index][side-1][row*w+column];
    if(!ref)return 0;
    if(side==2&&(ref&0x8000u)){
        if(getenv("BOF3_M5_AREA_AUDIT"))printf("M5_SUPPRESSED_EAST area=%d cell=%d,%d material=%u\n",online_area_current,column,row,ref&0x7ffu);
        return 2;
    }
    *word=(ref&0x4000u)?0x40000000:0;
    prim->clut=(u16)(0x8000u|(ref&0x7ffu));
    prim->tpage=0x8000u;
    prim->r0=prim->g0=prim->b0=0x80;
    SetSemiTrans(prim,0);
    setUV4(prim,0,0,0,0,0,0,0,0);
    return 1;
}
MOD_HELPER int Online_BorrowedQuad(const u32* word, void* primitive) {
    const int index=Online_AreaIndex(online_area_current);
    const u8* base=MEM_PTR(u8, MAP_BUNDLE_BASE);
    POLY_FT4* prim=(POLY_FT4*)primitive;
    const uptr off=(uptr)word-(uptr)base;
    const u32 value=*word;
    unsigned id;
    if(index<0||!Online_InField()||!online_area_applied||
       off<online_area_size[index]||off+4>online_area_modified_size[index]||
       (value&~(0x40004000u|0x7ffu))!=0x2b800800u)return 0;
    id=value&0x7ffu;
    if(id<1u+128u*index||id>(online_area_current==ONLINE_CUSTOM_AREA?2047u:128u+128u*index))return 0;
    // High bits are hosted-only sentinels consumed before the native GPU
    // parser. Original primitive position, GTE projection and ordering stay native.
    prim->clut=(u16)(0x8000u|id);
    prim->tpage=0x8000u;
    prim->r0=prim->g0=prim->b0=0x80;
    SetSemiTrans(prim,0);
    setUV4(prim,0,0,0,0,0,0,0,0);
    return 1;
}
MOD_HELPER int Online_BorrowedPlant(const u32* word, void* primitive) {
    POLY_FT4 sentinel={0};
    POLY_FT4* prim=(POLY_FT4*)primitive;
    if(!Online_BorrowedQuad(word,&sentinel))return 0;
    prim->clut=sentinel.clut;prim->tpage=sentinel.tpage;
    return 1;
}
MOD_HELPER void Online_AreaCopyReceipt(void) {
    u8* bytes;
    int id,index;
    u32 size, i, hash = 2166136261u;
    if (g_EmiBytesLeft != 0 ||
        g_EmiRequestedSlotId < EMI_SLOT_AREA || g_EmiRequestedSlotId >= EMI_SLOT_AREA + AREA_COUNT ||
        g_EmiLoadArg <= MAP_BUNDLE_BASE || g_EmiLoadArg > 0x8012C000u) return;
    size = g_EmiLoadArg - MAP_BUNDLE_BASE;
    if (size <= g_EmiStream.step * EMI_SECTOR_SIZE ||
        size > (g_EmiStream.step + 1u) * EMI_SECTOR_SIZE) return;
    bytes = MEM_PTR(u8, MAP_BUNDLE_BASE);
    id=Online_LogicalTarget(g_EmiRequestedSlotId-EMI_SLOT_AREA);
    index=Online_AreaIndex(id);
    online_area_current=id;online_area_applied=0;
    if(Online_InField()&&index>=0&&online_area_size[index]){
        if(size!=online_area_size[index]||memcmp(bytes,online_original_area[index],size)){
            online_area_failed=1;
            fprintf(stderr,"M5_AREA_MISMATCH slot=%d; refusing entry\n",id);
            return;
        }
        memcpy(bytes,online_modified_area[index],online_area_modified_size[index]);
        size=(u32)online_area_modified_size[index];
        online_area_applied=1;
        printf("M5_AREA_OVERRIDE slot=%d bytes=%u\n",id,(unsigned)size);
    }
    if(!getenv("BOF3_M5_AREA_AUDIT"))return;
    for (i = 0; i < size; ++i) hash = (hash ^ bytes[i]) * 16777619u;
    printf("M5_NATIVE_AREA slot=%u size=%u width=%u height=%u fnv1a=%08x\n",
           (unsigned)id, (unsigned)size,
           (unsigned)bytes[0], (unsigned)bytes[1], (unsigned)hash);
    fflush(stdout);
}
MOD_HELPER void Online_BattleTrace(const char* label, int detail, int mode, int step) {
    if (!battle_saved || !battle_had_guest || !getenv("BOF3_M3_EFFECT_TRACE")) return;
    printf("M3_EFFECT %s role=%d frame=%d round=%d phase=%d.%d.%d action=%d/%d flags=%08x emi=%d ready=%d terminal=%d detail=%d effect=%d.%d\n",
           label, replica_running, replica_running ? online.replay_consumed : online.replay_recorded,
           online.command_round, g_Battle.phase.mode, g_Battle.phase.step, g_Battle.phase.sub_step,
           g_Battle.action_type, g_Battle.action_id, g_Battle.flags, g_EmiRequestedSlotId, EMI_IsReady(),
           replica_outcome, detail, mode, step);
    fflush(stdout);
}

MOD_HELPER int Online_BattleVoiceWait(void) {
    int i, busy = 0;
    if (replica_frame_active) return (replica_frame_flags & ONLINE_FRAME_VOICE_BUSY) != 0;
    if (!recording_frame) return -1;
    for (i = SND_RESERVED_VOICE_FIRST; i < SND_VOICE_COUNT; ++i) {
        if (g_SndVoiceStatus[i]) {
            busy = 1;
            break;
        }
    }
    if (busy) recorded_frame.flags |= ONLINE_FRAME_VOICE_BUSY;
    return busy;
}

MOD_HELPER int Online_BattleCanDispatch(int ready) {
    return replica_frame_active ? (replica_frame_flags & ONLINE_FRAME_DISPATCH) != 0 : ready;
}

MOD_HELPER int Online_BattleDispatch(BattleEffect* effects) {
    int command_start;
    if (!battle_saved) return 1;
    if (g_Battle.phase.mode == BATTLE_MODE_RESULT && (!replica_running || replica_ready)) {
        online.battle_open = 0;
        online.battle_end = g_Battle.outcome.result & BATTLE_RESULT_VICTORY ? 3 :
                            g_Battle.outcome.result & BATTLE_RESULT_DEFEAT ? 5 : 4;
        online.command_phase = BOF3_ONLINE_ROUND_IDLE;
        online.battle[2] = BATTLE_MODE_RESULT;
        online.battle[3] = 0;
        return 1;
    }
    if (replica_running) {
        if (!replica_ready) {
            if (g_Battle.phase.mode != BATTLE_MODE_COMMANDS) return 1;
            ApplyBattleCheckpoint(effects);
            return 0;
        }
        if (replica_frame_active) return (replica_frame_flags & ONLINE_FRAME_DISPATCH) != 0;
        if(checkpoint.realtime_mode)return 0;
        g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
        return PrivateRoundDispatch();
    }
    if (g_Battle.phase.mode == BATTLE_MODE_ENTRANCE) return 1;
    if (OnlineRt_Active() || OnlineRt_TryBegin(0)) {
        online.battle_open=1;
        PublishBattle(guest_admission_rejected?3:online.battle_waiting);
        return 0;
    }
    if(rt_trace_running&&recording_frame){
        recorded_frame.flags|=ONLINE_FRAME_DISPATCH;PublishBattle(0);return 1;
    }
    online.battle_open = 1;
    command_start = g_Battle.phase.mode == BATTLE_MODE_COMMANDS &&
        (g_Battle.phase.step == 0 ||
         (g_Battle.phase.step == 2 && g_Battle.command_count == 0 && !g_Battle.selection_latch));
    if (!battle_template_ready) {
        guest_template = g_Game.members[0];
        guest_template.chr = before_battle.characters[g_Game.members[0].character_index];
        guest_effect_template = effects[0];
        battle_template_ready = 1;
        battle_revision++;
    }
    if (guest_departed && g_Battle.phase.mode == BATTLE_MODE_COMMANDS &&
        online.command_phase != BOF3_ONLINE_ROUND_RESOLVING) {
        if (online.command_phase != BOF3_ONLINE_ROUND_IDLE) {
            RestoreRoundItems();
            RestoreRoundEquipment();
        }
        Battle_ClearMenuPanels();
        RemoveGuestBattler(effects);
        ResetOnlineCommandMenu();
        online.command_phase = BOF3_ONLINE_ROUND_IDLE;
    }
    if (command_start && guest_offer) {
        if (online.battle_waiting != 1) {
            guest_template.chr = guest_profile;
            if (g_Battle.dragon_form || !FindGuestFormation(effects) || !PrepareGuestSound()) {
                guest_offer = 0;
                guest_admission_rejected = 1;
            } else {
                battle_revision++;
                CaptureBattleCheckpoint();
            }
        }
        if (!guest_admission_rejected) {
            online.battle_waiting = 1;
            PublishBattle(1);
            return 0;
        }
    }
    if (guest_admission_rejected) {
        online.battle_waiting = 3;
        PublishBattle(3);
        return 0;
    }
    if (command_start && guest_joined && !guest_spawned) {
        AddGuestBattler(effects);
        ResetOnlineCommandMenu();
    }
    online.battle_waiting = 0;
    PublishBattle(0);
    if (SharedBattle() && g_Battle.phase.mode == BATTLE_MODE_COMMANDS &&
        online.command_phase != BOF3_ONLINE_ROUND_RESOLVING) {
        g_Battle.flags &= ~BATTLE_STATE_COMMAND_ARMED;
        return PrivateRoundDispatch();
    }
    if (recording_frame) {
        recorded_frame.pad = g_PadStates[0].held | ((u32)g_PadStates[0].pressed << 16);
        recorded_frame.flags |= ONLINE_FRAME_DISPATCH;
    }
    return 1;
}

MOD_HELPER int Online_BattleRewardOwner(void){return !battle_saved || !replica_running;}
MOD_HELPER int Online_BattleDefeat(void) {
    return battle_saved && (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT);
}

MOD_HELPER int Online_BattleSoundSection(int section) {
    return battle_saved && guest_spawned && g_Game.current == &g_Game.members[1]
        ? guest_sound_section : section;
}
MOD_HELPER int Online_BattleRecordSlot(int battler, int fallback) {
    return battle_saved && battle_had_guest && battler >= 0 && battler < 2 &&
        ACTOR_IN_USE(g_Game.members[battler]) ? g_Game.members[battler].character_index : fallback;
}
MOD_HELPER int Online_BattleGrowthSlot(int record) {
    return battle_saved && battle_had_guest && record >= 0 && record < CHAR_INDEX_WHELP
        && g_SaveData.characters[record].character_id <= CHAR_ID_PECO
        ? g_CharSlot[g_SaveData.characters[record].character_id] : record;
}

MOD_HELPER int Online_BattleUsedGuest(void) {
    return battle_saved && battle_had_guest;
}

static MOD_HELPER void MergeCombatSave(SaveData* data,int final) {
    int own=replica_running?1:0;
    PartyMember* member=&g_Game.members[own];
    int id=before_battle.party.order[0][0];
    Character record=g_SaveData.characters[member->character_index];
    *data=before_battle;
    record.character_id=id;
    if(!final) {
        record.hp=member->chr.hp;record.ap=member->chr.ap;
        record.status=member->chr.status & (STATUS_KO|STATUS_LOW_HP|STATUS_POISONED|STATUS_CONFUSED);
        record.willpower=member->chr.willpower;
        if(record.hp>record.stats.max_hp)record.hp=record.stats.max_hp;
        if(record.ap>record.stats.max_ap)record.ap=record.stats.max_ap;
    }
    data->characters[g_CharSlot[id]]=record;
    data->play_clock=g_SaveData.play_clock;
    if(replica_running) {
        memcpy(data->inventory_ids,guest_item_ids,sizeof(guest_item_ids));
        memcpy(data->inventory_counts,guest_item_counts,sizeof(guest_item_counts));
        memcpy(data->learned_abilities,guest_learned,sizeof(guest_learned));
        memcpy(data->ability_stock,guest_stock,sizeof(guest_stock));
    } else {
        memcpy(data->inventory_ids,g_SaveData.inventory_ids,sizeof(data->inventory_ids));
        memcpy(data->inventory_counts,g_SaveData.inventory_counts,sizeof(data->inventory_counts));
        data->zenny=g_SaveData.zenny;data->total_zenny_earned=g_SaveData.total_zenny_earned;
        data->battle_count=g_SaveData.battle_count;
        memcpy(data->encountered_enemies,g_SaveData.encountered_enemies,sizeof(data->encountered_enemies));
        memcpy(data->identified_enemies,g_SaveData.identified_enemies,sizeof(data->identified_enemies));
        memcpy(data->learned_abilities,g_SaveData.learned_abilities,sizeof(data->learned_abilities));
        memcpy(data->ability_stock,g_SaveData.ability_stock,sizeof(data->ability_stock));
    }
    if(final && !record.hp){data->characters[g_CharSlot[id]].hp=1;data->characters[g_CharSlot[id]].status&=~STATUS_KO;}
    data->area_id=g_GameAreaId;data->entry_x=battle_origin.x;data->entry_y=battle_origin.y;data->entry_facing=(u8)battle_origin.facing;
    if(final && (g_Battle.outcome.result & BATTLE_RESULT_DEFEAT)){
        data->area_id=AREA_ID_MCNEIL;data->entry_x=TO_COORD_HALF(21);data->entry_y=TO_COORD_HALF(19);data->entry_facing=FACING_DOWN_RIGHT;
    }
}
static MOD_HELPER void PublishRealtimeCheckpoint(void){
    SaveData merged;
    Character *character;
    const unsigned char *bytes;
    unsigned i,own=replica_running?1u:0u;
    u32 hash=2166136261u,now=OnlineRt_Tick();
    int shared=SharedBattle()||replica_running;
    if(!battle_saved||!now||rt_save_sequence||save_wait_sequence||(replica_running&&!guest_spawned))return;
    MergeCombatSave(&merged,0);
    character=&merged.characters[g_CharSlot[merged.party.order[0][0]]];
    if(!character->hp){character->hp=1;character->status&=~STATUS_KO;}
#define RT_PERSIST(v) (hash=(hash^(u32)(v))*16777619u)
    RT_PERSIST(character->hp);RT_PERSIST(character->ap);RT_PERSIST(character->status);RT_PERSIST(character->willpower);
    bytes=(const unsigned char*)merged.inventory_ids;
    for(i=0;i<sizeof(merged.inventory_ids);++i)RT_PERSIST(bytes[i]);
    bytes=(const unsigned char*)merged.inventory_counts;
    for(i=0;i<sizeof(merged.inventory_counts);++i)RT_PERSIST(bytes[i]);
    bytes=(const u8*)&character->abilities;for(i=0;i<sizeof(character->abilities);++i)RT_PERSIST(bytes[i]);
    bytes=(const u8*)merged.learned_abilities;for(i=0;i<sizeof(merged.learned_abilities);++i)RT_PERSIST(bytes[i]);
    bytes=merged.ability_stock;for(i=0;i<sizeof(merged.ability_stock);++i)RT_PERSIST(bytes[i]);
#undef RT_PERSIST
    /* Semantic changes are journaled at the next available exchange; a
     * periodic checkpoint also covers an otherwise quiet encounter. */
    if(rt_last_save_tick&&hash==rt_save_hash&&now-rt_last_save_tick<150u)return;
    rt_pending_save=merged;
    EncodeOnlineSave(&merged,3,(int)now,shared);
    rt_save_sequence=online.save_sequence;rt_save_hash=hash;rt_last_save_tick=now;
    printf("BOF3_RT_PERSIST tick=%u guest=%d shared=%d seq=%d hp=%u ap=%u\n",now,replica_running,shared,rt_save_sequence,character->hp,character->ap);
}
static MOD_HELPER void PublishBattleSave(int final) {
    SaveData merged;
    int shared=SharedBattle()||replica_running;
    int round=shared?online.command_round:(int)g_Battle.round;
    if(!battle_saved || (final?final_save_published:last_saved_round==round))return;
    if(final){final_save_published=1;}else last_saved_round=round;
    MergeCombatSave(&merged,final);
    pending_battle_save=merged;
    EncodeOnlineSave(&merged,final?2:1,round,shared);
    save_wait_sequence=online.save_sequence;
    if(getenv("BOF3_M4_SAVE_TRACE"))printf("M4_SAVE_CAPTURE shared=%d guest=%d kind=%d round=%d seq=%d\n",online.save_shared,replica_running,online.save_kind,online.save_round,online.save_sequence);
}

MOD_HELPER void Online_BattleRestoreSave(void) {
    if(battle_saved){
        SaveData merged;
        int archive=g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK;
        PublishBattleSave(1);
        MergeCombatSave(&merged,1);
        if(g_Battle.outcome.result & BATTLE_RESULT_DEFEAT)defeat_recovery=g_GameAreaId!=AREA_ID_MCNEIL;
        g_SaveData=merged;
        if (archive != (g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK))
            LoadOnlineFieldArchive(g_SaveData.emi_loaded_character_index & EMI_LOADED_INDEX_MASK);
    }
}

MOD_HELPER void Online_BattleReturn(void) {
    OnlineRt_Reset();
    rt_snapshot_pending=rt_trace_running=rt_save_sequence=0;rt_journal_hash=rt_save_hash=rt_last_save_tick=0;memset(online.rt_guest_journal,0,sizeof(online.rt_guest_journal));rt_sent_sequence=0;memset(rt_guest_command,0,sizeof(rt_guest_command));memset(online.rt_intent,0,sizeof(online.rt_intent));
    if (!battle_saved) return;
    {
        Game_SpawnParty(battle_origin.x, battle_origin.y, (u8)battle_origin.facing);
        /* Game_PlaceParty applies a half-cell approach offset for a moving
         * member. This is a saved position, not an entrance anchor. */
        g_Game.members[0].pos.x.fixed = battle_origin.x;
        g_Game.members[0].pos.y.fixed = battle_origin.y;
        g_Game.members[0].pos.z.fixed = battle_origin.z;
        ((Actor*)&g_Game.members[0])->direction = (u8)battle_origin.facing;
        g_AreaScrollTargetX = battle_origin.x;
        g_AreaScrollTargetY = battle_origin.y;
        Area_InitMapRenderer();
        g_GameCellType = Area_GetZoneType(FIX_INT(battle_origin.x), FIX_INT(battle_origin.y));
        online.self = battle_origin;
    }
    battle_saved = 0;
    replica_running = replica_ready = replica_abort = replica_pending = replica_outcome = 0;
    replica_received = online.replay_consumed = online.replay_backlog = online.replay_epoch = 0;
    guest_offer = guest_joined = guest_departed = guest_spawned = 0;
    online.command_phase = BOF3_ONLINE_ROUND_IDLE;
    online.battle_open = online.battle_waiting = 0;
    online.activity = BOF3_ONLINE_FREE;
}

static MOD_HELPER void EncodeOnlineSave(SaveData* source,int kind,int round,int shared) {
    SaveData data=*source;
    SaveHeader header;
    const Character* leader;
    const u8 *bytes;
    unsigned sum=0,i;
    int id=data.party.order[PARTY_ORDER_FIELD][0];
    if(id<0 || id>CHAR_ID_PECO || data.party.order[0][1]!=GAME_NONE || data.party.order[0][2]!=GAME_NONE) return;
    if(!kind){
        data.scene_state=g_ScenarioState;memcpy(data.script_vars,g_ScriptVars,sizeof(data.script_vars));memcpy(data.input_masks,g_InputMasks,sizeof(data.input_masks));
        data.area_id=(u16)Online_LogicalCurrent();data.entry_x=online.self.x;data.entry_y=online.self.y;data.entry_facing=(u8)online.self.facing;
    }
    if(data.area_id==ONLINE_CUSTOM_CARRIER&&Online_LogicalCurrent()==ONLINE_CUSTOM_AREA)data.area_id=ONLINE_CUSTOM_AREA;
    leader=&data.characters[g_CharSlot[id]];
    memcpy(data.summary.name,leader->name,CHARACTER_NAME_LENGTH);
    memcpy(data.summary.party_order,data.party.order[0],PARTY_SLOT_COUNT);
    data.summary.level=leader->level;data.summary.exp=leader->exp;
    data.summary.play_clock=data.play_clock;data.summary.window_style=data.window_style;data.summary.window_clut=data.window_clut;
    data.summary.event_flag=SYS_TestFlag(data.scene_event_flags,0x92U);
    data.checksum=0;bytes=(const u8*)&data;for(i=0;i<sizeof(data);i++)sum+=bytes[i];data.checksum=(u16)sum;
    memset(&header,0,sizeof(header));header.magic[0]='S';header.magic[1]='C';header.type=19;header.block_entry=1;
    memcpy(header.title,"BOF3 ONLINE",11);
    header.clut=asset_save_icons[0].clut.data.save_clut;
    for(i=0;i<3;i++)header.icons[i]=asset_save_icons[i].image.data.save_icon;
    if(kind || !online.save_sequence || memcmp(online.save_image+sizeof(header),&data,sizeof(data))) {
        online.save_kind=kind;online.save_round=round;online.save_shared=shared;
        memcpy(online.save_image,&header,sizeof(header));
        memcpy(online.save_image+sizeof(header),&data,sizeof(data));
        online.save_sequence++;
    }
}

MOD_HELPER void Online_FieldMutation(void) {
    /* Called only after native item/equipment/ability/shop transaction has completed.
     * Persist the field position, never the open menu or an in-progress selection. */
    if(online.phase==BOF3_ONLINE_READY && !battle_saved && !save_wait_sequence)
        EncodeOnlineSave(&g_SaveData,0,0,0);
}
MOD_HELPER void Online_FieldFrame(void) {
    const Actor* leader;
    int moving;
    if (field_pad_suppressed) {
        g_PadStates[0].held = field_pad;
        field_pad_suppressed = 0;
    }
    if (g_GameMode != GAME_MODE_FIELD || !Online_InField() || Online_SpawnFailed()) return;
    leader = (const Actor*)&g_Game.members[0];
    if (online.phase == BOF3_ONLINE_LOADING) {
        if (travel_authorized && g_GameRequest == GAME_REQUEST_AREA_CHANGE) return;
        if (Online_LogicalCurrent() != destination ||
            !OpenCell(FIX_INT(leader->pos.x.fixed), FIX_INT(leader->pos.y.fixed))) {
            fprintf(stderr,"ONLINE_FIELD_SPAWN_FAILED destination=%d actual_area=%d pose=%d,%d request=%u\n",destination,Online_LogicalCurrent(),leader->pos.x.fixed,leader->pos.y.fixed,(unsigned)g_GameRequest);
            online.phase = BOF3_ONLINE_SPAWN_FAILED;
            return;
        }
        printf("ONLINE spawn slot=%d requested=%d,%d actual=%d,%d,%d\n", inbound.slot, spawn_x, spawn_y,
               leader->pos.x.fixed, leader->pos.y.fixed, leader->pos.z.fixed);
        if (setup_character == g_Game.members[0].chr.character_id && !travel_authorized)
            printf("ONLINE setup character=%d message_speed=%d action_mask=%u\n",
                   setup_character, g_SaveData.message_speed, g_InputMasks[INPUT_SLOT_ACTION]);
        online.self.x = leader->pos.x.fixed;
        online.self.y = leader->pos.y.fixed;
        online.phase = BOF3_ONLINE_READY;
        online.area = Online_LogicalCurrent();
        online.activity = BOF3_ONLINE_FREE;
        travel_authorized = 0;
    }
    if (online.area != Online_LogicalCurrent()) {
        /* A naturally entered native area has a new server visit, too.
         * Do not start another encounter before its field checkpoint is
         * acknowledged. The transport publishes the actual new area first. */
        field_committed=0;
        online.area = Online_LogicalCurrent();
        inbound.peer_id = remote_id = 0;
        online.prompt = 0;
        blank_sign_prompt=-1;
    }
    moving = online.self.x != leader->pos.x.fixed || online.self.y != leader->pos.y.fixed;
    online.self.x = leader->pos.x.fixed;
    online.self.y = leader->pos.y.fixed;
    online.self.z = leader->pos.z.fixed;
    online.self.facing = leader->direction & FACING_MASK;
    online.self.motion = moving ? ((g_Game.input & g_InputMasks[FIELD_INPUT_RUN]) ? 2 : 1) : 0;
    if (!online.prompt && blank_sign_prompt<0 && online.activity != BOF3_ONLINE_JOIN_PENDING &&
        online.activity != BOF3_ONLINE_GUEST) {
        /* Script ownership is distinct from an ordinary menu or movement lock.
         * It never publishes a field save, even while the F1 panel is open. */
        online.activity = GAME_SCRIPT_ACTIVE() ? BOF3_ONLINE_SCRIPT : leader->header.mode > 1 ||
            ((g_Game.flags | g_Game.walk_flags) & AREA_WALK_BUSY_ALL)
            ? BOF3_ONLINE_BUSY : inbound.debug_open ? BOF3_ONLINE_DEBUG : BOF3_ONLINE_FREE;
    }
    QueueRemote(leader);
    if (online.prompt) DrawJoinPrompt();
    if(blank_sign_prompt>=0)DrawBlankSign();
    if(online.activity==BOF3_ONLINE_FREE || online.activity==BOF3_ONLINE_DEBUG)if(!save_wait_sequence)EncodeOnlineSave(&g_SaveData,0,0,0);
    memcpy(online.field_profile, &g_Game.members[0].chr, sizeof(Character));
    memcpy(online.field_profile + sizeof(Character) / sizeof(int32_t), &g_SaveData.found_genes, sizeof(u32));
    memcpy(online.field_profile+42,g_SaveData.inventory_ids,sizeof(guest_item_ids));
    memcpy(online.field_profile+42+sizeof(guest_item_ids)/4,g_SaveData.inventory_counts,sizeof(guest_item_counts));
    memcpy(online.field_profile+298,g_SaveData.learned_abilities,sizeof(guest_learned));
    memcpy(online.field_profile+298+ABILITY_FLAG_WORDS,g_SaveData.ability_stock,sizeof(guest_stock));
}

/* Intro panels must still update their native timers and gauge state, but
 * the real-time encounter must never render the legacy command HUD. */
MOD_HELPER int OnlineRt_HideNativeHud(void){
    if(OnlineRt_Active())return 1;
    if(!battle_saved || !BATTLE_IS_RANDOM() ||
       (g_Battle.phase.mode!=BATTLE_MODE_ENTRANCE && g_Battle.phase.mode!=BATTLE_MODE_COMMANDS))return 0;
    if(replica_running)return checkpoint.realtime_mode!=0;
    return g_Battle.living_party_count==1 && !g_Battle.action_lock &&
           !g_Battle.dragon_form && !rt_intro_legacy;
}

MOD_HELPER int OnlineRt_LegacyTurnsRequested(void){
    const char* value=getenv("BOF3_ONLINE_LEGACY_TURNS");
    Bof3RtShortcuts profile;
    unsigned character=g_SaveData.party.order[PARTY_ORDER_FIELD][0];
    if(value&&value[0]=='1'&&value[1]==0)return 1;
    Bof3RtProfile_Load(character,&profile);
    return profile.legacy_turns;
}
MOD_HELPER int OnlineRt_FieldMappingAllowed(void){return online.phase==BOF3_ONLINE_READY&&!battle_saved;}
