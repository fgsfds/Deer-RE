/*
 * Adapted from NBlood/Redneck-Rampage-RE dpmi.c, helpers.
 * Copyright (C) 1996, 2003 - 3D Realms Entertainment
 * Copyright (C) 2017-2019 Nuke.YKT
 * Original source: 1996 - Todd Replogle.
 * Prepared for public release: 03/21/2003 - Charlie Wiederhold, 3D Realms.
 *
 * This file is free software under the GNU General Public License,
 * version 2 or (at your option) any later version.
 * Distributed without any warranty, including MERCHANTABILITY or FITNESS
 * FOR A PARTICULAR PURPOSE. See GPL-2.0.TXT for the license.
 *
 * Reference: https://github.com/NBlood/Redneck-Rampage-RE/blob/main/dpmi.c
 */
union registers {
    struct { unsigned eax,ebx,ecx,edx,esi,edi,cflag; } x;
    struct { unsigned short ax,pad0,bx,pad1,cx,pad2,dx,pad3,si,pad4,di,pad5; unsigned cflag; } w;
    struct { unsigned char al,ah; unsigned short pad0; unsigned char bl,bh; } h;
};
struct segments { unsigned short es,cs,ss,ds,fs,gs; };
void *debug_fill(void *,int,unsigned,const char *,int,int);
#pragma aux debug_fill modify exact [eax ebx ecx edx]
int int386(int,union registers *,union registers *);
#pragma aux int386 modify exact [eax ebx ecx edx]
int int386x(int,union registers *,union registers *,struct segments *);
#pragma aux int386x modify exact [eax ebx ecx edx]
extern const char dpmi_source_name[];
extern unsigned dos_stack,dos_stack_top,dpmi_buffer,virtual_memory,available_memory,physical_memory,dos_memory;
extern unsigned short stack_selector,dpmi_selector;
extern long total_bytes;
unsigned dpmi_find_dos_memory(void);
#pragma aux dpmi_find_dos_memory modify exact [eax]
unsigned dpmi_real_malloc(int,short *);
#pragma aux dpmi_real_malloc modify exact [eax edx]
void dpmi_real_free(unsigned short);
#pragma aux dpmi_real_free modify exact [eax]
unsigned dpmi_lock_region(unsigned,unsigned);
#pragma aux dpmi_lock_region modify exact [eax edx]
unsigned dpmi_real_malloc(int size,short *selector)
{
    union registers r;
    debug_fill(&r,0,sizeof(r),dpmi_source_name,0x39,4);
    r.x.eax=0x100;r.x.ebx=(size+15)>>4;int386(0x31,&r,&r);
    if(r.x.cflag) return 0;
    if(selector) *selector=r.x.edx;
    return (r.x.eax&0xffff)<<4;
}
