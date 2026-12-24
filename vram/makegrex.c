#include	"compiler.h"

#if defined(SUPPORT_PC9821)

#include	"cpucore.h"
#include	"pccore.h"
#include	"iocore.h"
#include	"vram.h"
#include	"scrndraw.h"
#include	"dispsync.h"
#include	"makegrex.h"
#include	"maketext.h"


typedef struct {
	UINT32	*vm;
	UINT	liney;
	UINT	pitch;
} _MKGREX, *MKGREX;


static BOOL grphput_indirty0(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW15(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW14(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			if (vramupdate[vc] & 1) {
				renewal_line[mg.liney] |= 1;
				p[0] = *(UINT32 *)(vramex + (vc * 8) + 0);
				p[1] = *(UINT32 *)(vramex + (vc * 8) + 4);
			}
			vc = LOW15(vc + 1);
			p += 2;
		} while(p < pterm);
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW15(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}

static BOOL grphput_all0(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW15(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW14(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			p[0] = *(UINT32 *)(vramex + (vc * 8) + 0);
			p[1] = *(UINT32 *)(vramex + (vc * 8) + 4);
			vc = LOW15(vc + 1);
			p += 2;
		} while(p < pterm);
		renewal_line[mg.liney] |= 1;
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW15(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}

static BOOL grphput_indirty1(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW15(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW14(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			if (vramupdate[vc] & 2) {
				renewal_line[mg.liney] |= 2;
				p[0] = *(UINT32 *)(vramex + 0x40000 + (vc * 8) + 0);
				p[1] = *(UINT32 *)(vramex + 0x40000 + (vc * 8) + 4);
			}
			vc = LOW15(vc + 1);
			p += 2;
		} while(p < pterm);
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW15(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}

static BOOL grphput_all1(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW15(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW14(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			p[0] = *(UINT32 *)(vramex + 0x40000 + (vc * 8) + 0);
			p[1] = *(UINT32 *)(vramex + 0x40000 + (vc * 8) + 4);
			vc = LOW15(vc + 1);
			p += 2;
		} while(p < pterm);
		renewal_line[mg.liney] |= 2;
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW15(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}


// ---- all

static BOOL grphput_indirty(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW16(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW15(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			if (vramupdate[LOW15(vc)] & 3) {
				renewal_line[mg.liney] |= 3;
				p[0] = *(UINT32 *)(vramex + (vc * 8) + 0);
				p[1] = *(UINT32 *)(vramex + (vc * 8) + 4);
			}
			vc = LOW16(vc + 1);
			p += 2;
		} while(p < pterm);
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW16(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}

static BOOL grphput_all(MKGREX mkgrex, int gpos) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW16(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	remain = LOW15(remain) >> 4;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			p[0] = *(UINT32 *)(vramex + (vc * 8) + 0);
			p[1] = *(UINT32 *)(vramex + (vc * 8) + 4);
			vc = LOW16(vc + 1);
			p += 2;
		} while(p < pterm);
		renewal_line[mg.liney] |= 3;
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		vad = LOW16(vad + mg.pitch);
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}


// ----

void VRAMCALL makegrphex(int page, int alldraw) {

	_MKGREX	mg;
	int		i;
	BOOL	(*grphput)(MKGREX mkgrex, int gpos);
	UINT32	mask;

	mg.pitch = gdc.s.para[GDC_PITCH];
	if (!(gdc.clock & 0x80)) {
		mg.pitch <<= 1;
	}
	mg.pitch &= 0xfe;
	mg.liney = dsync.grph_vbp;

	if (gdc.analog & 4) {
		mg.vm = (UINT32 *)(np2_vram[0] + dsync.grphvad);
		grphput = (alldraw)?grphput_all:grphput_indirty;
		mask = ~0x03030303;
	}
	else if (!page) {
		mg.vm = (UINT32 *)(np2_vram[0] + dsync.grphvad);
		grphput = (alldraw)?grphput_all0:grphput_indirty0;
		mask = ~0x01010101;
	}
	else {
		mg.vm = (UINT32 *)(np2_vram[1] + dsync.grphvad);
		grphput = (alldraw)?grphput_all1:grphput_indirty1;
		mask = ~0x02020202;
	}
	while(1) {
		if ((*grphput)(&mg, 0)) {
			break;
		}
		if ((*grphput)(&mg, 4)) {
			break;
		}
	}
	for (i=0; i<0x8000; i+=4) {
		*(UINT32 *)(vramupdate + i) &= mask;
	}
}


// ---- PC-386M 256 colors

static const UINT32 vram386m[8] = {
			VRAM0_B, VRAM0_R, VRAM0_G, VRAM0_E,
			VRAM1_B, VRAM1_R, VRAM1_G, VRAM1_E};

static void grphset386m(UINT8 *q, UINT vc) {

	int		i;
	int		x;
	REG8	dat;
	REG8	bit;

	for (x=0; x<8; x++) {
		q[x] = 0;
	}
	for (i=0; i<8; i++) {
		dat = mem[vram386m[i] + vc];
		bit = (REG8)(1 << i);
		for (x=0; x<8; x++) {
			if (dat & (0x80 >> x)) {
				q[x] |= bit;
			}
		}
	}
}

static BOOL grphput386m(MKGREX mkgrex, int gpos, int alldraw) {

	_MKGREX	mg;
	UINT	vad;
	UINT	remain;
	UINT	pitch;
	UINT	lr;
	UINT	mul;
	UINT	vc;
	UINT32	*p;
	UINT32	*pterm;

	mg = *mkgrex;
	vad = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 0);
	vad = LOW15(vad << 1);
	remain = LOADINTELWORD(gdc.s.para + GDC_SCROLL + gpos + 2);
	pitch = gdc.s.para[GDC_PITCH];
	if (!(remain & (1 << 14))) {
		pitch <<= 1;
	}
	pitch &= 0xfe;
	remain = LOW14(remain) >> 4;
	lr = (gdc.s.para[GDC_CSRFORM] & 0x1f) + 1;
	mul = lr;
	while(1) {
		vc = vad;
		p = mg.vm;
		pterm = p + (TEXTXMAX * 2);
		do {
			if ((alldraw) || (vramupdate[vc] & 3)) {
				renewal_line[mg.liney] |= 1;
				grphset386m((UINT8 *)p, vc);
			}
			vc = LOW15(vc + 1);
			p += 2;
		} while(p < pterm);
		mg.liney++;
		if (mg.liney >= dsync.grphymax) {
			return(TRUE);
		}
		mg.vm += TEXTXMAX *2;
		remain--;
		if (!remain) {
			break;
		}
		mul--;
		if (!mul) {
			mul = lr;
			vad = LOW15(vad + pitch);
		}
	}
	mkgrex->vm = mg.vm;
	mkgrex->liney = mg.liney;
	return(FALSE);
}

void VRAMCALL makegrph386m(int page, int alldraw) {

	_MKGREX	mg;
	int		i;

	mg.pitch = 0;
	mg.liney = dsync.grph_vbp;
	mg.vm = (UINT32 *)(np2_vram[0] + dsync.grphvad);
	while(1) {
		if (grphput386m(&mg, 0, alldraw)) {
			break;
		}
		if (grphput386m(&mg, 4, alldraw)) {
			break;
		}
		if (np2cfg.uPD72020) {
			continue;
		}
		if (grphput386m(&mg, 8, alldraw)) {
			break;
		}
		if (grphput386m(&mg, 12, alldraw)) {
			break;
		}
	}
	for (i=0; i<0x8000; i+=4) {
		*(UINT32 *)(vramupdate + i) &= ~0x03030303;
	}
	(void)page;
}
#endif

