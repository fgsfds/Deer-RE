// "Build Engine & Tools" Copyright (c) 1993-1997 Ken Silverman
// Ken Silverman's official web site: "http://www.advsys.net/ken"
// See the included license file "BUILDLIC.TXT" for license info.
// This file has been modified from Ken Silverman's original release.
// Adapted from NBlood/Redneck-Rampage-RE enginera/MMULTI.C for Deer.
// Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/enginera/MMULTI.C

#define MAXPLAYERS 16
#define BAKSIZ 16384
extern long incnt[16],outcntplc[16],outcntend[16],crctable[256];
extern char errorgotnum[16],errorfixnum[16],errorresendnum[16];
extern char lastpacket[576],inlastpacket;
extern short lastpacketfrom,lastpacketleng;
extern long totalclock,timeoutcount,resendagaincount,lastsendtime[16],bakpacketplc;
extern short bakpacketptr[16][256],bakpacketlen[16][256];
extern char bakpacketbuf[16384];
extern short myconnectindex,numplayers,connecthead,connectpoint2[16];
struct gcomtype {
    short intnum,command,other,numbytes,myconnectindex,numplayers,gametype,filler;
    char buffer[2048];
};
extern struct gcomtype *gcom;
struct registers { unsigned eax,ebx,ecx,edx,esi,edi,cflag; };
extern struct registers regs;
void init_crc(void);
#pragma aux init_crc modify exact [eax]
int get_crc(char *,short);
#pragma aux get_crc modify exact [eax edx]
void send_packet(long,char *,long);
#pragma aux send_packet modify exact [eax ebx edx]
void do_send_packets(long);
#pragma aux do_send_packets modify exact [eax]
int int386(int,struct registers *,struct registers *);
#pragma aux int386 modify exact [eax ebx ecx edx]
void *debug_copy(void *,const void *,unsigned,const char *,int,int);
#pragma aux debug_copy modify exact [eax ebx ecx edx]
extern const char multi_source_name[];
extern int arg_count,network_delimiters;
extern char **arg_values;
char *split_argument(char *,const char *);
#pragma aux split_argument modify exact [eax edx]
int compare_argument(const char *,const char *);
#pragma aux compare_argument modify exact [eax edx]
long parse_long(const char *);
#pragma aux parse_long modify exact [eax edx]
extern const char network_option[];
void init_multiplayers(char multioption,char comrate,char priority)
{
    long i; char *parm; int delims=network_delimiters;
    init_crc();
    for(i=0;i<MAXPLAYERS;i++) {
        incnt[i]=0L;outcntplc[i]=0L;outcntend[i]=0L;bakpacketlen[i][255]=-1;
    }
    for(i=arg_count-1;i>0;i--)
        if((parm=split_argument(arg_values[i],(char *)&delims))!=0)
            if(!compare_argument(network_option,parm)) break;
    if(i==0) {
        numplayers=1;myconnectindex=0;connecthead=0;connectpoint2[0]=-1;return;
    }
    gcom=(struct gcomtype *)parse_long(arg_values[i+1]);
    numplayers=gcom->numplayers;myconnectindex=gcom->myconnectindex-1;
    connecthead=0;
    for(i=0;i<numplayers-1;i++) connectpoint2[i]=i+1;
    connectpoint2[numplayers-1]=-1;
    for(i=0;i<numplayers;i++) lastsendtime[i]=totalclock;
}
