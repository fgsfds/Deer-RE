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
unsigned short pointer_segment(void __far *);
#pragma aux pointer_segment = parm caller [eax dx] value [dx];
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
struct mem_info { unsigned values[12]; };
extern void __cdecl get_ds(void),c_start(void),chain_interrupt(void);
int dpmi_init(void)
{
    struct mem_info mem;union registers r;struct segments seg;
    dos_memory=dpmi_find_dos_memory();
    dpmi_buffer=dpmi_real_malloc(1024,(short *)&dpmi_selector);
    if(!dpmi_buffer) {dpmi_selector=0;return 0;}
    debug_fill(&r,0,sizeof(r),dpmi_source_name,0xcc,4);
    r.x.eax=0x400;int386(0x31,&r,&r);
    if(r.x.cflag==0) if(r.w.bx&4) virtual_memory=1;
    debug_fill(&r,0,sizeof(r),dpmi_source_name,0xda,4);
    debug_fill(&seg,0,sizeof(seg),dpmi_source_name,0xdb,4);
    r.x.eax=0x500;seg.es=pointer_segment(&mem);r.x.edi=(unsigned)&mem;
    int386x(0x31,&r,&r,&seg);
    if(r.x.cflag==0) {physical_memory=mem.values[6]<<12;available_memory=mem.values[3]<<12;}
    else {physical_memory=0x1000000;available_memory=0x1000000;}
    if(!dpmi_lock_region((unsigned)get_ds,0x1000)) return 0;
    if(!dpmi_lock_region((unsigned)c_start,0x1000)) return 0;
    if(!dpmi_lock_region((unsigned)chain_interrupt,0x1000)) return 0;
    dos_stack=dpmi_real_malloc(0x800,(short *)&stack_selector);
    if(!dos_stack) return 0;
    dos_stack_top=dos_stack+0x800;return 1;
}
