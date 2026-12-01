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
void do_send_packets(long other)
{
    long i,j,k,messleng;unsigned short dacrc;
    if(outcntplc[other]==outcntend[other]) return;
    if(outcntplc[other]+1==outcntend[other]) {
        k=0;gcom->buffer[k++]=outcntplc[other]&255;
        gcom->buffer[k++]=(errorgotnum[other]&7)+((errorresendnum[other]&7)<<3);
        gcom->buffer[k++]=incnt[other]&255;
        j=bakpacketptr[other][outcntplc[other]&255];
        messleng=bakpacketlen[other][outcntplc[other]&255];
        for(i=0;i<messleng;i++) gcom->buffer[k++]=bakpacketbuf[(i+j)&(BAKSIZ-1)];
        outcntplc[other]++;
    } else {
        k=0;gcom->buffer[k++]=outcntplc[other]&255;
        gcom->buffer[k++]=(errorgotnum[other]&7)+((errorresendnum[other]&7)<<3)+128;
        gcom->buffer[k++]=incnt[other]&255;
        j=bakpacketptr[other][outcntplc[other]&255];
        messleng=bakpacketlen[other][outcntplc[other]&255];
        gcom->buffer[k++]=(char)(messleng&255);gcom->buffer[k++]=(char)(messleng>>8);
        for(i=0;i<messleng;i++) gcom->buffer[k++]=bakpacketbuf[(i+j)&(BAKSIZ-1)];
        outcntplc[other]++;
        j=bakpacketptr[other][outcntplc[other]&255];
        messleng=bakpacketlen[other][outcntplc[other]&255];
        for(i=0;i<messleng;i++) gcom->buffer[k++]=bakpacketbuf[(i+j)&(BAKSIZ-1)];
        outcntplc[other]++;
    }
    dacrc=get_crc(gcom->buffer,k);
    gcom->buffer[k++]=dacrc&255;gcom->buffer[k++]=dacrc>>8;
    gcom->other=other+1;gcom->numbytes=k;
    gcom->command=1;int386(gcom->intnum,&regs,&regs);
}
