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
short get_packet(short *other,char *bufptr)
{
    long i,j,messleng;unsigned short dacrc;
    if(numplayers<2) return 0;
    for(i=connecthead;i>=0;i=connectpoint2[i])
        if(i!=myconnectindex) {
            if(totalclock<lastsendtime[i]) lastsendtime[i]=totalclock;
            if(totalclock>lastsendtime[i]+timeoutcount) {
                errorgotnum[i]=errorfixnum[i]+1;
                if(outcntplc[i]==outcntend[i] && outcntplc[i]>0) {
                    outcntplc[i]--;lastsendtime[i]=totalclock;
                } else lastsendtime[i]+=resendagaincount;
                do_send_packets(i);
            }
        }
    if(inlastpacket!=0) {
        inlastpacket=0;*other=lastpacketfrom;
        debug_copy(bufptr,lastpacket,lastpacketleng,multi_source_name,0x13a,4);
        return lastpacketleng;
    }
    gcom->command=2;int386(gcom->intnum,&regs,&regs);
    if(gcom->other<0) return 0;
    *other=gcom->other-1;messleng=gcom->numbytes;
    dacrc=(unsigned short)gcom->buffer[messleng-2];
    dacrc+=((unsigned short)gcom->buffer[messleng-1])<<8;
    if(dacrc!=get_crc(gcom->buffer,messleng-2)) {
        errorgotnum[*other]=errorfixnum[*other]+1;return 0;
    }
    while((errorfixnum[*other]&7)!=((gcom->buffer[1]>>3)&7)) errorfixnum[*other]++;
    if((gcom->buffer[1]&7)!=(errorresendnum[*other]&7)) {
        errorresendnum[*other]++;
        outcntplc[*other]=(outcntend[*other]&0xffffff00)+gcom->buffer[2];
        if(outcntplc[*other]>outcntend[*other]) outcntplc[*other]-=256;
    }
    if(gcom->buffer[0]!=(incnt[*other]&255)) {
        if(((incnt[*other]-gcom->buffer[0])&255)>32) errorgotnum[*other]=errorfixnum[*other]+1;
        return 0;
    }
    if((gcom->buffer[1]&128)==0) {
        messleng=gcom->numbytes-5;
        debug_copy(bufptr,&gcom->buffer[3],messleng,multi_source_name,0x190,4);
        incnt[*other]++;return messleng;
    }
    messleng=(long)gcom->buffer[3]+((long)gcom->buffer[4]<<8);
    lastpacketleng=gcom->numbytes-7-messleng;
    inlastpacket=1;lastpacketfrom=*other;
    debug_copy(bufptr,&gcom->buffer[5],messleng,multi_source_name,0x19f,4);
    debug_copy(lastpacket,&gcom->buffer[messleng+5],lastpacketleng,multi_source_name,0x1a0,576);
    incnt[*other]+=2;return messleng;
}
