#include "realtime_profile.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifdef EnterCriticalSection
#undef EnterCriticalSection
#endif
#include <windows.h>
#include <direct.h>
#else
#include <sys/stat.h>
#endif

static char account_key[65];
void Bof3RtProfile_SetAccount(const unsigned char *username) {
    static const char hex[]="0123456789abcdef";
    size_t n,i;
    account_key[0]=0;
    if(!username)return;
    while(*username&&isspace(*username))++username;
    n=strlen((const char*)username);
    while(n&&isspace(username[n-1]))--n;
    if(n<3||n>32)return;
    for(i=0;i<n;++i){
        unsigned c=(unsigned)tolower(username[i]);
        account_key[i*2]=hex[c>>4];account_key[i*2+1]=hex[c&15u];
    }
    account_key[n*2]=0;
}
int Bof3RtProfile_HasAccount(void){return account_key[0]!=0;}
static int path_for(char *out,size_t cap,unsigned character) {
    const char *base=getenv("BOF3_COMBAT_PROFILE_DIR");
    const char *suffix="";
    char directory[768];int n;
    if(!account_key[0]||character>255)return 0;
    if(!base||!*base){base=getenv("BOF3_SAVE_DIR");suffix="/combat-mappings";}
    if(!base||!*base){base=getenv("LOCALAPPDATA");suffix="/BOF3-Online-Combat";}
    if(!base||!*base)return 0;
    n=snprintf(directory,sizeof(directory),"%s%s",base,suffix);
    if(n<0||(size_t)n>=sizeof(directory))return 0;
#ifdef _WIN32
    _mkdir(directory);
#else
    mkdir(directory,0700);
#endif
    n=snprintf(out,cap,"%s/%s-%u.rtm",directory,account_key,character);
    return n>0&&(size_t)n<cap;
}
typedef struct RtProfileDisk {
    uint32_t magic,version,action[2][3],bank,legacy_turns;
} RtProfileDisk;
int Bof3RtProfile_Load(unsigned character,Bof3RtShortcuts *out) {
    RtProfileDisk disk;Bof3RtShortcuts p;FILE *f;
    char path[1024];unsigned b,i;size_t bytes;
    Bof3RtShortcuts_Init(out);
    if(!path_for(path,sizeof(path),character))return 0;
    f=fopen(path,"rb");if(!f)return 0;
    memset(&disk,0,sizeof(disk));bytes=fread(&disk,1,sizeof(disk),f);i=fgetc(f)==EOF;fclose(f);
    if(!i||disk.magic!=0x31545242u||disk.bank>1||disk.legacy_turns>1||
       !((disk.version==1&&bytes==sizeof(disk)-sizeof(uint32_t))||
         (disk.version==2&&bytes==sizeof(disk))))return 0;
    Bof3RtShortcuts_Init(&p);
    for(b=0;b<2;++b)for(i=0;i<3;++i)
        if(!Bof3RtShortcuts_Assign(&p,b,i,disk.action[b][i]))return 0;
    p.bank=(uint8_t)disk.bank;p.legacy_turns=(uint8_t)disk.legacy_turns;*out=p;return 1;
}
int Bof3RtProfile_Save(unsigned character,const Bof3RtShortcuts *profile) {
    RtProfileDisk disk;FILE *f;char path[1024],tmp[1040];unsigned b,i;int good;
    if(!path_for(path,sizeof(path),character)||(profile->bank>1||profile->legacy_turns>1))return 0;
    snprintf(tmp,sizeof(tmp),"%s.tmp",path);
    memset(&disk,0,sizeof(disk));disk.magic=0x31545242u;disk.version=2;disk.bank=profile->bank;disk.legacy_turns=profile->legacy_turns;
    for(b=0;b<2;++b)for(i=0;i<3;++i)disk.action[b][i]=profile->action[b][i];
    f=fopen(tmp,"wb");if(!f)return 0;
    good=fwrite(&disk,1,sizeof(disk),f)==sizeof(disk)&&fflush(f)==0;
    if(fclose(f)!=0)good=0;
    if(!good){remove(tmp);return 0;}
#ifdef _WIN32
    good=MoveFileExA(tmp,path,MOVEFILE_REPLACE_EXISTING|MOVEFILE_WRITE_THROUGH)!=0;
#else
    good=rename(tmp,path)==0;
#endif
    if(!good)remove(tmp);
    return good;
}
