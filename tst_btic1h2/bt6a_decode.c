#define		BTPIC_TWOCC(a, b)			((a)|((b)<<8))
#define		BTPIC_FOURCC(a, b, c, d)	((a)|((b)<<8)|((c)<<16)|((d)<<24))

#define		BTPIC_TCC_IX	BTPIC_TWOCC('I', 'X')
#define		BTPIC_TCC_PX	BTPIC_TWOCC('P', 'X')
#define		BTPIC_TCC_IZ	BTPIC_TWOCC('I', 'Z')
#define		BTPIC_TCC_PZ	BTPIC_TWOCC('P', 'Z')
#define		BTPIC_TCC_HX	BTPIC_TWOCC('H', 'X')
#define		BTPIC_TCC_PT	BTPIC_TWOCC('P', 'T')
#define		BTPIC_TCC_PP	BTPIC_TWOCC('P', 'P')

#define		BTPIC_TCC_Z3	BTPIC_TWOCC('Z', '3')
#define		BTPIC_TCC_Z4	BTPIC_TWOCC('Z', '4')
#define		BTPIC_TCC_Z5	BTPIC_TWOCC('Z', '5')
#define		BTPIC_TCC_Z6	BTPIC_TWOCC('Z', '6')
#define		BTPIC_TCC_Z7	BTPIC_TWOCC('Z', '7')

#ifndef BTPIC_QFL_PFRAME
// #define BTPIC_QFL_PFRAME	0x100
// #define BTPIC_QFL_PFRAME	0x200
#define BTPIC_QFL_PFRAME	BTIC4B_QFL_PFRAME
#endif

#ifndef PDLIB_INT_BITS_T
#define PDLIB_INT_BITS_T
typedef	uint8_t		byte;
typedef	uint16_t	u16;
typedef	uint32_t	u32;
typedef	uint64_t	u64;

typedef	int8_t		sbyte;
typedef	int16_t		s16;
typedef	int32_t		s32;
typedef	int64_t		s64;
#endif

#ifdef __GNUC__
#define DO_MISAL_BYTES
#endif

#ifdef DO_MISAL_BYTES

u16 btpic_getu16le(byte *ptr)
	{ return(ptr[0]|(ptr[1]<<8)); }
u32 btpic_getu32le(byte *ptr)
	{ return(ptr[0]|(ptr[1]<<8)|(ptr[2]<<16)|(ptr[3]<<24)); }
u64 btpic_getu64le(byte *ptr)
	{ return(btpic_getu32le(ptr+0)|(((u64)(btpic_getu32le(ptr+4)))<<32)); }

void btpic_setu16le(byte *ptr, u16 v)
	{ ptr[0]=v; ptr[1]=v>>8; }
void btpic_setu32le(byte *ptr, u32 v)
	{ ptr[0]=v; ptr[1]=v>>8; ptr[2]=v>>16; ptr[3]=v>>24; }
void btpic_setu64le(byte *ptr, u64 v)
	{ btpic_setu32le(ptr, v); btpic_setu32le(ptr+4, v>>32); }

#ifndef btpic_getu16
#define		btpic_getu16(p)		btpic_getu16le(p)
#define		btpic_getu32(p)		btpic_getu32le(p)
#define		btpic_getu64(p)		btpic_getu64le(p)

#define		btpic_setu16(p, v)	btpic_setu16le(p, v)
#define		btpic_setu32(p, v)	btpic_setu32le(p, v)
#define		btpic_setu64(p, v)	btpic_setu64le(p, v)
#endif

#else

#ifdef _M_IX86
#define		unaligned
#endif

#ifndef unaligned
#define		unaligned	__unaligned
#endif

#ifndef btpic_getu16
#define		btpic_getu16(p)		(*(unaligned u16 *)(p))
#define		btpic_getu32(p)		(*(unaligned u32 *)(p))
#define		btpic_getu64(p)		(*(unaligned u64 *)(p))

#define		btpic_setu16(p, v)	((*(unaligned u16 *)(p))=(v))
#define		btpic_setu32(p, v)	((*(unaligned u32 *)(p))=(v))
#define		btpic_setu64(p, v)	((*(unaligned u64 *)(p))=(v))
#endif

#endif

#ifdef BTIC1H_VFWDRV
#define		btic6a_dbgfault_0	if(1) { ctx->errorstatus=1; return(0xFFFF); }
#endif

#ifndef btic6a_dbgfault_0
#ifdef _MSC_VER
#define btic6a_dbgfault_0	__debugbreak();
#endif
#endif

#ifndef btic6a_dbgfault_0
#define		btic6a_dbgfault_0	if(1) { ctx->errorstatus=1; return(0xFFFF); }
#endif

// #define BTIC6A_ENABLE_DECLINT		//Decode time debug linting

typedef struct BTIC6A_DecodeContext_s BTIC6A_DecodeContext;

struct BTIC6A_DecodeContext_s {
	byte *cs;			//current position
	byte *cse;			//end of input
	byte *lcs;			//lst position

	byte *cb_ram;

	byte *cb_2x2_y;
	byte *cb_2x2_c;
	u16 *cb_4x4;
	u16 *cb_8x8;
	u16 *cb_16x16;

	u16 rov_2x2;
	u16 rov_4x4;
	u16 rov_8x8;
	u16 rov_16x16;

	u16 msk_2x2;
	u16 msk_4x4;
	u16 msk_8x8;
	u16 msk_16x16;

	u16 stf_2x2  [128];
	u16 stf_4x4  [128];
	u16 stf_8x8  [128];
	u16 stf_16x16[128];
	byte strov_2x2;
	byte strov_4x4;
	byte strov_8x8;
	byte strov_16x16;

	byte acc_zero_l3;
	byte acc_zero_l2;
	byte acc_zero_l1;
	byte acc_zero_l0;

	byte acc_dcom_l3;
	byte acc_dcom_l2;
	byte acc_dcom_l1;
	byte acc_dcom_l0;

	byte acc_skip_l2;
	byte acc_skip_l1;
	byte acc_skip_l0;

	byte acc_dcmt_l3;

	byte acc_dcmz_l2;
	byte acc_dcmz_l1;
	byte acc_dcmz_l0;

	byte acc_dcmg_l1;
	byte acc_dcmg_l0;

	byte is_pframe;
	byte pad2;

	byte *ppbuf;
	byte *tfzbuf;
	byte *tfz2buf;
	int tfzsz;
	int ppbsz;
	int cb_ram_sz;
	int ppsz;

	byte *cimg2x;		/* image buffer (RGBA) */
	byte *cimg;
	byte *pimg;
	byte *cimg_e;
	int xs, ys;
	int xsr, ysr;
	int xsc, ysc;
	int mv_x, mv_y;
	int c_x, c_y;

	u16 *cixt2x;		/* modified row extent pairs */
	u16 *cixt;
	u16 *pixt;

	u32 *ciskm2x;		/* block pure skip masks */
	u32 *ciskm;
	u32 *piskm;

	/* client destination buffer tracking */
	byte *p0dest;
	byte *p1dest;
	byte *p2dest;
	
	byte clr_y;
	byte clr_u;
	byte clr_v;
	byte errorstatus;
};

/*
 * 0:
 *   0 3
 *   1 2
 * 1:
 *   2 3
 *   1 0
 * 2:
 *   2 1
 *   3 0
 * 3:
 *   0 1
 *   3 2

 */

static const byte bt6a_rotab[4*4]=
	{0, 2, 2, 0,   3, 3, 1, 1,   1, 1, 3, 3,   2, 0, 0, 2};
static const byte bt6a_rstab[4*4]=
	{3, 1, 2, 0,   2, 0, 2, 3,   0, 1, 3, 2,   0, 2, 1, 3};
static const byte bt6a_rttab[4*4]=
	{3, 2, 1, 0,   0, 1, 2, 3,   0, 1, 2, 3,   1, 0, 3, 2};

int btic6a_clamp255(int v)
{
	if(v<0)		return(0);
	if(v>255)	return(255);
	return(v);
}

BTIC6A_DecodeContext *BTIC6A_AllocDecodeContext(void)
{
	BTIC6A_DecodeContext *ctx;
	ctx=malloc(sizeof(BTIC6A_DecodeContext)+256);
	memset(ctx, 0, sizeof(BTIC6A_DecodeContext));
	return(ctx);
}

int BTIC6A_FreeDecodeContext(BTIC6A_DecodeContext *ctx)
{
	if(ctx->cb_ram)
		free(ctx->cb_ram);
	if(ctx->cimg2x)
		free(ctx->cimg2x);
	free(ctx);
	return(0);
}

u32 BTIC6A_DecodeTransColorRGB24(BTIC6A_DecodeContext *ctx)
{
	int cr, cg, cb, ca, cy, cu, cv, px;

	cy=ctx->clr_y;
	cu=ctx->clr_u;
	cv=ctx->clr_v;
	
	cb=((cu-128)*2)+cy;
	cr=((cv-128)*2)+cy;
	cg=(8*cy-3*cr-cb)>>2;
	ca=255;
	
	if((cr|cg|cb)&(~255))
	{
		cr=btic6a_clamp255(cr);
		cg=btic6a_clamp255(cg);
		cb=btic6a_clamp255(cb);
		
		if(cy<12)
		{
			if(	((cu<=120) || (cu>=136)) ||
				((cv<=120) || (cv>=136)) )
					{ ca=0; }
		}
	}
	
	px=(ca<<24)|(cr<<16)|(cg<<8)|cb;
	return(px);
}

#ifdef BTIC6A_ENABLE_DECLINT
void BTIC6A_DecodeCheckOutputRange(BTIC6A_DecodeContext *ctx, void *cibase)
{
	byte *ctb;
	
	ctb=cibase;
	if(ctb<ctx->cimg)
		{ __debugbreak(); }
	if(ctb>=ctx->cimg_e)
		{ __debugbreak(); }
}
#else

#define BTIC6A_DecodeCheckOutputRange(ctx, ptr)

#endif

void BTIC6A_DecodeBlock3Pixels2xIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, int ixi, int rot)
{
	byte *cict[4];
	byte *ctb;
	u32 *ct;
	u32 px;
	byte *cs_y, *cs_c;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk;
	int str1;

	if(ixi&0x8000)
	{
		return;
	}

	msk=ctx->msk_2x2;
	cs_y=ctx->cb_2x2_y+((ixi&msk)*4);
	cs_c=ctx->cb_2x2_c+((ixi&msk)*2);
	
	cy0=cs_y[0];	cy1=cs_y[1];
	cy2=cs_y[2];	cy3=cs_y[3];
	cu=cs_c[0];		cv=cs_c[1];
	cy0=((ctx->clr_y)+cy0)&255;		cy1=(cy0+cy1)&255;
	cy2=(cy1+cy2)&255;				cy3=(cy2+cy3)&255;
	cu=((ctx->clr_u)+cu)&255;		cv=((ctx->clr_v)+cv)&255;
	ctx->clr_y=(byte)cy3;	ctx->clr_u=(byte)cu;	ctx->clr_v=(byte)cv;
	
	cu1=((cu-128)*2);				cv1=((cv-128)*2);
	cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
	cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
	cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
	cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
	
	crcl=(cr0|cr1|cr2|cr3)&(~255);
	cgcl=(cg0|cg1|cg2|cg3)&(~255);
	cbcl=(cb0|cb1|cb2|cb3)&(~255);
	ca0=255;	ca1=255;
	ca2=255;	ca3=255;

	if(crcl|cgcl|cbcl)
	{
		if(crcl)
		{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
			cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
		if(cgcl)
		{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
			cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
		if(cbcl)
		{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
			cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

		cu1=cu-120;		cv1=cv-120;
		if((cu1|cv1)&0xF0)
		{
			if(cy0<12)		ca0=0;
			if(cy1<12)		ca1=0;
			if(cy2<12)		ca2=0;
			if(cy3<12)		ca3=0;
		}
	}
	
	ctb=cibase+2*ystride;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+2*4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+2*4;

	str1=ystride>>2;
	
	ct=(u32 *)(cict[0]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb0|(cg0<<8)|(cr0<<16)|(ca0<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[1]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb1|(cg1<<8)|(cr1<<16)|(ca1<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[2]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb2|(cg2<<8)|(cr2<<16)|(ca2<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[3]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb3|(cg3<<8)|(cr3<<16)|(ca3<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
}

#if 1

void BTIC6A_DecodeScaleAbs2Yto4Y(byte *blki, byte *blko)
{
	blko[ 0]=blki[0];
	blko[ 1]=((5*blki[0])+(3*blki[3]))>>3;
	blko[ 3]=((5*blki[0])+(3*blki[1]))>>3;
	blko[ 4]=((3*blki[0])+(5*blki[1]))>>3;
	blko[ 5]=blki[1];
	blko[ 6]=((5*blki[1])+(3*blki[2]))>>3;
	blko[ 9]=((3*blki[1])+(5*blki[2]))>>3;
	blko[10]=blki[2];
	blko[11]=((3*blki[3])+(5*blki[2]))>>3;
	blko[12]=((5*blki[3])+(3*blki[2]))>>3;
	blko[14]=((3*blki[0])+(5*blki[3]))>>3;
	blko[15]=blki[3];
	blko[ 2]=((5*blko[3])+(3*blko[12]))>>3;
	blko[ 7]=((5*blko[4])+(3*blko[11]))>>3;
	blko[ 8]=((3*blko[4])+(5*blko[11]))>>3;
	blko[13]=((3*blko[3])+(5*blko[12]))>>3;
}

void BTIC6A_DecodeBlock3Pixels2xAbs(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, byte *cs_y, byte *cs_c, int rot)
{
	byte *cict[4];
	byte *ctb;
	u32 *ct;
	u32 px;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk;
	int str1;

	cy0=cs_y[0];	cy1=cs_y[1];
	cy2=cs_y[2];	cy3=cs_y[3];
	cu=cs_c[0];		cv=cs_c[1];
	
	cu1=((cu-128)*2);				cv1=((cv-128)*2);
	cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
	cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
	cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
	cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
	
	crcl=(cr0|cr1|cr2|cr3)&(~255);
	cgcl=(cg0|cg1|cg2|cg3)&(~255);
	cbcl=(cb0|cb1|cb2|cb3)&(~255);
	ca0=255;	ca1=255;
	ca2=255;	ca3=255;

	if(crcl|cgcl|cbcl)
	{
		if(crcl)
		{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
			cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
		if(cgcl)
		{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
			cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
		if(cbcl)
		{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
			cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

		cu1=cu-120;		cv1=cv-120;
		if((cu1|cv1)&0xF0)
		{
			if(cy0<12)		ca0=0;
			if(cy1<12)		ca1=0;
			if(cy2<12)		ca2=0;
			if(cy3<12)		ca3=0;
		}
	}
	
	ctb=cibase+2*ystride;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+2*4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+2*4;

	str1=ystride>>2;
	
	ct=(u32 *)(cict[0]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb0|(cg0<<8)|(cr0<<16)|(ca0<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[1]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb1|(cg1<<8)|(cr1<<16)|(ca1<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[2]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb2|(cg2<<8)|(cr2<<16)|(ca2<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
	
	ct=(u32 *)(cict[3]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb3|(cg3<<8)|(cr3<<16)|(ca3<<24);
	ct[0]=px; ct[1]=px; ct+=str1;
	ct[0]=px; ct[1]=px;
}

void BTIC6A_DecodeBlock3Pixels4xAbs(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, byte *cs_y, byte *cs_c, int rot)
{
	byte *cict[4];
	byte csa_y[16];
	byte *ctb;
	int cy_s0, cy_f0, cy0;
	int cy_s1, cy_f1, cy1;
	int cy_s2, cy_f2, cy2;
	int cy_s3, cy_f3, cy3;
	int cu_s, cu_f;
	int cv_s, cv_f;
	int xst4, yst4;
	int icy, icu, icv;

	yst4=ystride*4;
	xst4=4*4;

	BTIC6A_DecodeScaleAbs2Yto4Y(cs_y, csa_y);

	ctb=cibase+yst4;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+xst4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+xst4;
	
	BTIC6A_DecodeBlock3Pixels2xAbs(ctx,
		cict[0], ystride, csa_y+ 0, cs_c, bt6a_rttab[rot+ 0]);
	BTIC6A_DecodeBlock3Pixels2xAbs(ctx,
		cict[1], ystride, csa_y+ 4, cs_c, bt6a_rttab[rot+ 4]);
	BTIC6A_DecodeBlock3Pixels2xAbs(ctx,
		cict[2], ystride, csa_y+ 8, cs_c, bt6a_rttab[rot+ 8]);
	BTIC6A_DecodeBlock3Pixels2xAbs(ctx,
		cict[3], ystride, csa_y+12, cs_c, bt6a_rttab[rot+12]);
}

void BTIC6A_DecodeBlock3Pixels8xAbs(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, byte *cs_y, byte *cs_c, int rot)
{
	byte *cict[4];
	byte csa_y[16];
	byte csa_c[8];
	byte *ctb;
	int cy_s0, cy_f0;
	int cy_s1, cy_f1;
	int cy_s2, cy_f2;
	int cy_s3, cy_f3;
	int cu_s, cu_f;
	int cv_s, cv_f;
	int xst4, yst4;

	yst4=ystride*8;
	xst4=8*4;

	BTIC6A_DecodeScaleAbs2Yto4Y(cs_y, csa_y);

	ctb=cibase+yst4;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+xst4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+xst4;
	
	BTIC6A_DecodeBlock3Pixels4xAbs(ctx,
		cict[0], ystride, csa_y+ 0, cs_c, bt6a_rttab[rot+ 0]);
	BTIC6A_DecodeBlock3Pixels4xAbs(ctx,
		cict[1], ystride, csa_y+ 4, cs_c, bt6a_rttab[rot+ 4]);
	BTIC6A_DecodeBlock3Pixels4xAbs(ctx,
		cict[2], ystride, csa_y+ 8, cs_c, bt6a_rttab[rot+ 8]);
	BTIC6A_DecodeBlock3Pixels4xAbs(ctx,
		cict[3], ystride, csa_y+12, cs_c, bt6a_rttab[rot+12]);
}
#endif

#if 1
void BTIC6A_DecodeBlock3Pixels4xIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, int ixi, int rot)
{
	byte csa_yc[6];
	byte *cict[4];
	byte *ctb;
	u32 *ct;
	u32 px;
	byte *cs_y, *cs_c;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk;
	int str1;

	if(ixi&0x8000)
	{
		return;
	}

	msk=ctx->msk_2x2;
	cs_y=ctx->cb_2x2_y+((ixi&msk)*4);
	cs_c=ctx->cb_2x2_c+((ixi&msk)*2);

#if 1
	cy0=cs_y[0];	cy1=cs_y[1];
	cy2=cs_y[2];	cy3=cs_y[3];
	cu=cs_c[0];		cv=cs_c[1];
	cy0=((ctx->clr_y)+cy0)&255;		cy1=(cy0+cy1)&255;
	cy2=(cy1+cy2)&255;				cy3=(cy2+cy3)&255;
	cu=((ctx->clr_u)+cu)&255;		cv=((ctx->clr_v)+cv)&255;
	ctx->clr_y=(byte)cy3;	ctx->clr_u=(byte)cu;	ctx->clr_v=(byte)cv;

#if 1
//	if(ixi&0x3000)
	if((ixi&0x3000) && !(msk&0x3000))
	{
		csa_yc[0]=cy0;	csa_yc[1]=cy1;
		csa_yc[2]=cy2;	csa_yc[3]=cy3;
		csa_yc[4]=cu;	csa_yc[5]=cv;
		BTIC6A_DecodeBlock3Pixels4xAbs(ctx, cibase, ystride,
			csa_yc+0, csa_yc+4, rot);
		return;
	}
#endif
	
	cu1=((cu-128)*2);				cv1=((cv-128)*2);
	cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
	cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
	cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
	cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
	
	crcl=(cr0|cr1|cr2|cr3)&(~255);
	cgcl=(cg0|cg1|cg2|cg3)&(~255);
	cbcl=(cb0|cb1|cb2|cb3)&(~255);
	ca0=255;	ca1=255;
	ca2=255;	ca3=255;

	if(crcl|cgcl|cbcl)
	{
		if(crcl)
		{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
			cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
		if(cgcl)
		{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
			cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
		if(cbcl)
		{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
			cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

		cu1=cu-120;		cv1=cv-120;
		if((cu1|cv1)&0xF0)
		{
			if(cy0<12)		ca0=0;
			if(cy1<12)		ca1=0;
			if(cy2<12)		ca2=0;
			if(cy3<12)		ca3=0;
		}
	}
	
	ctb=cibase+4*ystride;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+4*4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+4*4;

	str1=ystride>>2;
	
	ct=(u32 *)(cict[0]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb0|(cg0<<8)|(cr0<<16)|(ca0<<24);
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
	
	ct=(u32 *)(cict[1]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb1|(cg1<<8)|(cr1<<16)|(ca1<<24);
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
	
	ct=(u32 *)(cict[2]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb2|(cg2<<8)|(cr2<<16)|(ca2<<24);
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
	
	ct=(u32 *)(cict[3]);
	BTIC6A_DecodeCheckOutputRange(ctx, ct);
	px=cb3|(cg3<<8)|(cr3<<16)|(ca3<<24);
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
	ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
#endif
}
#endif

#if 1
void BTIC6A_DecodeBlock3Pixels8xIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, int ixi, int rot)
{
	byte csa_yc[6];
	byte *cict[4];
	u32 pxa[4];
	byte *ctb;
	u32 *ct;
	u32 px;
	byte *cs_y, *cs_c;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk;
	int i, str1;

	if(ixi&0x8000)
	{
		return;
	}

	msk=ctx->msk_2x2;
	cs_y=ctx->cb_2x2_y+((ixi&msk)*4);
	cs_c=ctx->cb_2x2_c+((ixi&msk)*2);

#if 1
	cy0=cs_y[0];	cy1=cs_y[1];
	cy2=cs_y[2];	cy3=cs_y[3];
	cu=cs_c[0];		cv=cs_c[1];
	cy0=((ctx->clr_y)+cy0)&255;		cy1=(cy0+cy1)&255;
	cy2=(cy1+cy2)&255;				cy3=(cy2+cy3)&255;
	cu=((ctx->clr_u)+cu)&255;		cv=((ctx->clr_v)+cv)&255;
	ctx->clr_y=(byte)cy3;	ctx->clr_u=(byte)cu;	ctx->clr_v=(byte)cv;

#if 1
	if((ixi&0x3000) && !(msk&0x3000))
	{
		csa_yc[0]=cy0;	csa_yc[1]=cy1;
		csa_yc[2]=cy2;	csa_yc[3]=cy3;
		csa_yc[4]=cu;	csa_yc[5]=cv;
		BTIC6A_DecodeBlock3Pixels8xAbs(ctx, cibase, ystride,
			csa_yc+0, csa_yc+4, rot);
		return;
	}
#endif

	cu1=((cu-128)*2);				cv1=((cv-128)*2);
	cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
	cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
	cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
	cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
	
	crcl=(cr0|cr1|cr2|cr3)&(~255);
	cgcl=(cg0|cg1|cg2|cg3)&(~255);
	cbcl=(cb0|cb1|cb2|cb3)&(~255);
	ca0=255;	ca1=255;
	ca2=255;	ca3=255;

	if(crcl|cgcl|cbcl)
	{
		if(crcl)
		{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
			cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
		if(cgcl)
		{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
			cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
		if(cbcl)
		{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
			cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

		cu1=cu-120;		cv1=cv-120;
		if((cu1|cv1)&0xF0)
		{
			if(cy0<12)		ca0=0;
			if(cy1<12)		ca1=0;
			if(cy2<12)		ca2=0;
			if(cy3<12)		ca3=0;
		}
	}
	
	ctb=cibase+8*ystride;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+8*4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+8*4;

	str1=ystride>>2;

	pxa[0]=cb0|(cg0<<8)|(cr0<<16)|(ca0<<24);
	pxa[1]=cb1|(cg1<<8)|(cr1<<16)|(ca1<<24);
	pxa[2]=cb2|(cg2<<8)|(cr2<<16)|(ca2<<24);
	pxa[3]=cb3|(cg3<<8)|(cr3<<16)|(ca3<<24);
	
	for(i=0; i<4; i++)
	{
		ct=(u32 *)(cict[i]);
		px=pxa[i];

		BTIC6A_DecodeCheckOutputRange(ctx, ct);

		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;

		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
		ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
		ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
		ct+=str1;
	}
#endif
}
#endif

void BTIC6A_DecodeBlock3PixelsIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, int ixi, int rot)
{
	byte *cict[4];
	byte *ctb;
	u32 *ct;
	u32 px;
	byte *cs_y, *cs_c;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk;
	int str1;

	if(ixi&0x8000)
	{
		if(ixi==0xFFFF)
		{
			px=BTIC6A_DecodeTransColorRGB24(ctx);
			ct=(u32 *)cibase;
			str1=ystride>>2;
			ct[0]=px; ct[1]=px; ct+=str1;
			ct[0]=px; ct[1]=px;
			return;
		}

		return;
	}

	msk=ctx->msk_2x2;
	cs_y=ctx->cb_2x2_y+((ixi&msk)*4);
	cs_c=ctx->cb_2x2_c+((ixi&msk)*2);
	
	cy0=cs_y[0];	cy1=cs_y[1];
	cy2=cs_y[2];	cy3=cs_y[3];
	cu=cs_c[0];		cv=cs_c[1];
	
	cy0=((ctx->clr_y)+cy0)&255;
	cy1=(cy0+cy1)&255;
	cy2=(cy1+cy2)&255;
	cy3=(cy2+cy3)&255;
	cu=((ctx->clr_u)+cu)&255;
	cv=((ctx->clr_v)+cv)&255;

	ctx->clr_y=(byte)cy3;
	ctx->clr_u=(byte)cu;
	ctx->clr_v=(byte)cv;
	
	cu1=((cu-128)*2);
	cv1=((cv-128)*2);
	cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
	cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
	cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
	cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
	
	crcl=(cr0|cr1|cr2|cr3)&(~255);
	cgcl=(cg0|cg1|cg2|cg3)&(~255);
	cbcl=(cb0|cb1|cb2|cb3)&(~255);
	ca0=255;	ca1=255;
	ca2=255;	ca3=255;

	if(crcl|cgcl|cbcl)
	{
		if(crcl)
		{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
			cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
		if(cgcl)
		{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
			cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
		if(cbcl)
		{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
			cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

		cu1=cu-120;		cv1=cv-120;
		if((cu1|cv1)&0xF0)
		{
			if(cy0<12)		ca0=0;
			if(cy1<12)		ca1=0;
			if(cy2<12)		ca2=0;
			if(cy3<12)		ca3=0;
		}
	}
	
	ctb=cibase+ystride;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+4;
	
	ctb=cict[0];
	BTIC6A_DecodeCheckOutputRange(ctx, ctb);
	ctb[0]=(byte)cb0; ctb[1]=(byte)cg0; ctb[2]=(byte)cr0; ctb[3]=ca0;

	ctb=cict[1];
	BTIC6A_DecodeCheckOutputRange(ctx, ctb);
	ctb[0]=(byte)cb1; ctb[1]=(byte)cg1; ctb[2]=(byte)cr1; ctb[3]=ca1;

	ctb=cict[2];
	BTIC6A_DecodeCheckOutputRange(ctx, ctb);
	ctb[0]=(byte)cb2; ctb[1]=(byte)cg2; ctb[2]=(byte)cr2; ctb[3]=ca2;

	ctb=cict[3];
	BTIC6A_DecodeCheckOutputRange(ctx, ctb);
	ctb[0]=(byte)cb3; ctb[1]=(byte)cg3; ctb[2]=(byte)cr3; ctb[3]=ca3;
}

void BTIC6A_DecodeBlock2PixelsIndexB(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride, int ixi, int rot)
{
	static const byte rixtab[4*16]={
		 0,  1, 14, 15,	 3,  2, 13, 12,	 4,  7,  8, 11,	 5,  6,  9, 10,
		10, 11, 12, 15,	 9,  8, 13, 14,	 6,  7,  2,  1,	 5,  4,  3,  0,
		10,  9,  6,  5,	11,  8,  7,  4,	12, 13,  2,  3,	15, 14,  1,  0,
		 0,  3,  4,  5,	 1,  2,  7,  6,	14, 13,  8,  9,	15, 12, 11, 10 };
	u32 pxt[16];
	u32 *ct, *cs;
	u32 px;
	u16 *csi;
	byte *cs_y, *cs_c;
	const byte *ics;
	int icy, icu, icv;
	int cy0, cy1, cy2, cy3, cu, cv, cu1, cv1;
	int cr0, cr1, cr2, cr3, crcl;
	int cg0, cg1, cg2, cg3, cgcl;
	int cb0, cb1, cb2, cb3, cbcl;
	int ca0, ca1, ca2, ca3;
	int msk, ix1;
	int str1;
	int i;

	msk=ctx->msk_2x2;
	csi=ctx->cb_4x4+((ixi&(ctx->msk_4x4))*4);
	
	icy=ctx->clr_y;
	icu=ctx->clr_u;
	icv=ctx->clr_v;
	
	ct=pxt;
	for(i=0; i<4; i++)
	{
		ix1=csi[i];

#if 1
		if(ix1&0x8000)
		{
			cu1=((icu-128)*2);			cv1=((icv-128)*2);
			cb0=icy+cu1;				cr0=icy+cv1;
			cg0=(8*icy-cr0*3-cb0)>>2;	ca0=255;
			if((cr0|cg0|cb0)&(~255))
			{
				cr0=btic6a_clamp255(cr0);
				cg0=btic6a_clamp255(cg0);
				cb0=btic6a_clamp255(cb0);
				cu1=icu-120;	cv1=icv-120;
				if((cu1|cv1)&0xF0)
					{	if(icy<12)		ca0=0;	}
			}
			px=(cb0<<0)|(cg0<<8)|(cr0<<16)|(ca0<<24);
			ct[0]=px;	ct[1]=px;	ct[2]=px;	ct[3]=px;
			ct+=4;
			continue;
		}
#endif

		cs_y=ctx->cb_2x2_y+((ix1&msk)*4);
		cs_c=ctx->cb_2x2_c+((ix1&msk)*2);
		
		cy0=cs_y[0];	cy1=cs_y[1];
		cy2=cs_y[2];	cy3=cs_y[3];
		cu=cs_c[0];		cv=cs_c[1];

		cy0=(icy+cy0)&255;	cy1=(cy0+cy1)&255;
		cy2=(cy1+cy2)&255;	cy3=(cy2+cy3)&255;
		cu=(icu+cu)&255;	cv=(icv+cv)&255;

		icy=cy3;	icu=cu;		icv=cv;

		cu1=((cu-128)*2);		cv1=((cv-128)*2);
		cb0=cy0+cu1;	cr0=cy0+cv1;	cb1=cy1+cu1;	cr1=cy1+cv1;
		cb2=cy2+cu1;	cr2=cy2+cv1;	cb3=cy3+cu1;	cr3=cy3+cv1;
		cg0=(8*cy0-cr0*3-cb0)>>2;		cg1=(8*cy1-cr1*3-cb1)>>2;
		cg2=(8*cy2-cr2*3-cb2)>>2;		cg3=(8*cy3-cr3*3-cb3)>>2;
		
		crcl=(cr0|cr1|cr2|cr3)&(~255);
		cgcl=(cg0|cg1|cg2|cg3)&(~255);
		cbcl=(cb0|cb1|cb2|cb3)&(~255);
		ca0=255;	ca1=255;
		ca2=255;	ca3=255;

		if(crcl|cgcl|cbcl)
		{
			if(crcl)
			{	cr0=btic6a_clamp255(cr0);	cr1=btic6a_clamp255(cr1);
				cr2=btic6a_clamp255(cr2);	cr3=btic6a_clamp255(cr3);	}
			if(cgcl)
			{	cg0=btic6a_clamp255(cg0);	cg1=btic6a_clamp255(cg1);
				cg2=btic6a_clamp255(cg2);	cg3=btic6a_clamp255(cg3);	}
			if(cbcl)
			{	cb0=btic6a_clamp255(cb0);	cb1=btic6a_clamp255(cb1);
				cb2=btic6a_clamp255(cb2);	cb3=btic6a_clamp255(cb3);	}

			cu1=cu-120;		cv1=cv-120;
			if((cu1|cv1)&0xF0)
			{
				if(cy0<12)		ca0=0;
				if(cy1<12)		ca1=0;
				if(cy2<12)		ca2=0;
				if(cy3<12)		ca3=0;
			}
		}
		ct[0]=(cb0<<0)|(cg0<<8)|(cr0<<16)|(ca0<<24);
		ct[1]=(cb1<<0)|(cg1<<8)|(cr1<<16)|(ca1<<24);
		ct[2]=(cb2<<0)|(cg2<<8)|(cr2<<16)|(ca2<<24);
		ct[3]=(cb3<<0)|(cg3<<8)|(cr3<<16)|(ca3<<24);
		ct+=4;
	}
	ctx->clr_y=(byte)icy;
	ctx->clr_u=(byte)icu;
	ctx->clr_v=(byte)icv;

	ics=rixtab+(rot<<4);

	str1=ystride>>2;
	ct=(u32 *)cibase;

	cy0=ics[0];		cy1=ics[1];		cy2=ics[2];		cy3=ics[3];
	cy0=pxt[cy0];	cy1=pxt[cy1];	cy2=pxt[cy2];	cy3=pxt[cy3];
	ct[0]=cy0;		ct[1]=cy1;		ct[2]=cy2;		ct[3]=cy3;
	ct+=str1;
	cy0=ics[4];		cy1=ics[5];		cy2=ics[6];		cy3=ics[7];
	cy0=pxt[cy0];	cy1=pxt[cy1];	cy2=pxt[cy2];	cy3=pxt[cy3];
	ct[0]=cy0;		ct[1]=cy1;		ct[2]=cy2;		ct[3]=cy3;
	ct+=str1;
	cy0=ics[8];		cy1=ics[9];		cy2=ics[10];	cy3=ics[11];
	cy0=pxt[cy0];	cy1=pxt[cy1];	cy2=pxt[cy2];	cy3=pxt[cy3];
	ct[0]=cy0;		ct[1]=cy1;		ct[2]=cy2;		ct[3]=cy3;
	ct+=str1;
	cy0=ics[12];	cy1=ics[13];	cy2=ics[14];	cy3=ics[15];
	cy0=pxt[cy0];	cy1=pxt[cy1];	cy2=pxt[cy2];	cy3=pxt[cy3];
	ct[0]=cy0;		ct[1]=cy1;		ct[2]=cy2;		ct[3]=cy3;
}

void BTIC6A_DecodeBlock2PixelsIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, byte *pibase, int ystride, int ixi, int rot)
{
	byte *cict[4];
	byte *ctb;
	u32 *ct, *cs;
	u32 px;
	u16 *csi;
	int str1, xst4, yst4;

	if(ixi&0x8000)
	{
		if(ixi==0xFFFF)
		{
			px=BTIC6A_DecodeTransColorRGB24(ctx);
			ct=(u32 *)cibase;		str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
			ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
			ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px; ct+=str1;
			ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
			return;
		}
		if(ixi==0xFFFC)
		{
			ct=(u32 *)cibase;	cs=(u32 *)pibase;	str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			ct[0]=cs[0]; ct[1]=cs[1]; ct[2]=cs[2]; ct[3]=cs[3]; ct+=str1;
			ct[0]=cs[0]; ct[1]=cs[1]; ct[2]=cs[2]; ct[3]=cs[3]; ct+=str1;
			ct[0]=cs[0]; ct[1]=cs[1]; ct[2]=cs[2]; ct[3]=cs[3]; ct+=str1;
			ct[0]=cs[0]; ct[1]=cs[1]; ct[2]=cs[2]; ct[3]=cs[3];
			return;
		}

		return;
	}

	if(ixi&0x4000)
	{
		BTIC6A_DecodeBlock3Pixels2xIndex(ctx, cibase, ystride, ixi, rot);
		return;
	}

	BTIC6A_DecodeBlock2PixelsIndexB(ctx, cibase, ystride, ixi, rot);

#if 0
	csi=ctx->cb_4x4+((ixi&(ctx->msk_4x4))*4);
	yst4=ystride*2;
	xst4=2*4;

	ctb=cibase+yst4;
	cict[bt6a_rotab[rot+ 0]]=cibase+0;
	cict[bt6a_rotab[rot+ 4]]=cibase+xst4;
	cict[bt6a_rotab[rot+ 8]]=ctb;
	cict[bt6a_rotab[rot+12]]=ctb+xst4;
	
	BTIC6A_DecodeBlock3PixelsIndex(ctx,
		cict[0], ystride, csi[0], bt6a_rttab[rot+ 0]);
	BTIC6A_DecodeBlock3PixelsIndex(ctx,
		cict[1], ystride, csi[1], bt6a_rttab[rot+ 4]);
	BTIC6A_DecodeBlock3PixelsIndex(ctx,
		cict[2], ystride, csi[2], bt6a_rttab[rot+ 8]);
	BTIC6A_DecodeBlock3PixelsIndex(ctx,
		cict[3], ystride, csi[3], bt6a_rttab[rot+12]);
#endif
}

void BTIC6A_DecodeBlock1PixelsIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, byte *pibase, int ystride, int ixi, int rot)
{
	int ciof[4];
	u32 *ct, *cs;
	u32 px;
	u16 *csi;
	int i, str1, xst4, yst4;

	if(ixi&0x8000)
	{
		if(ixi==0xFFFF)
		{
			px=BTIC6A_DecodeTransColorRGB24(ctx);
			ct=(u32 *)cibase;		str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			for(i=0; i<8; i++)
			{
				ct[0]=px; ct[1]=px; ct[2]=px; ct[3]=px;
				ct[4]=px; ct[5]=px; ct[6]=px; ct[7]=px;
				ct+=str1;
			}
			return;
		}
		if(ixi==0xFFFC)
		{
			ct=(u32 *)cibase;	cs=(u32 *)pibase;	str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			for(i=0; i<8; i++)
			{
				ct[0]=cs[0]; ct[1]=cs[1]; ct[2]=cs[2]; ct[3]=cs[3];
				ct[4]=cs[4]; ct[5]=cs[5]; ct[6]=cs[6]; ct[7]=cs[7];
				ct+=str1; cs+=str1;
			}
			return;
		}

		return;
	}

	if(ixi&0x4000)
	{
		BTIC6A_DecodeBlock3Pixels4xIndex(ctx, cibase, ystride, ixi, rot);
		return;
	}

	csi=ctx->cb_8x8+((ixi&(ctx->msk_8x8))*4);
	yst4=ystride*4;
	xst4=4*4;
	
	ciof[bt6a_rotab[rot+ 0]]=0;
	ciof[bt6a_rotab[rot+ 4]]=xst4;
	ciof[bt6a_rotab[rot+ 8]]=yst4;
	ciof[bt6a_rotab[rot+12]]=yst4+xst4;
	
	i=ciof[0];
	BTIC6A_DecodeBlock2PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[0], bt6a_rttab[rot+ 0]);
	i=ciof[1];
	BTIC6A_DecodeBlock2PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[1], bt6a_rttab[rot+ 4]);
	i=ciof[2];
	BTIC6A_DecodeBlock2PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[2], bt6a_rttab[rot+ 8]);
	i=ciof[3];
	BTIC6A_DecodeBlock2PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[3], bt6a_rttab[rot+12]);
}

void BTIC6A_DecodeBlock0PixelsIndex(BTIC6A_DecodeContext *ctx,
	byte *cibase, byte *pibase, int ystride, int ixi, int rot)
{
	int ciof[4];
	u32 *ct, *cs;
	u32 px;
	u16 *csi;
	int i, str1, xst4, yst4;

	if(ixi&0x8000)
	{
		if(ixi==0xFFFF)
		{
			px=BTIC6A_DecodeTransColorRGB24(ctx);
			ct=(u32 *)cibase;		str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			for(i=0; i<16; i++)
			{
				ct[ 0]=px; ct[ 1]=px; ct[ 2]=px; ct[ 3]=px;
				ct[ 4]=px; ct[ 5]=px; ct[ 6]=px; ct[ 7]=px;
				ct[ 8]=px; ct[ 9]=px; ct[10]=px; ct[11]=px;
				ct[12]=px; ct[13]=px; ct[14]=px; ct[15]=px;
				ct+=str1;
			}
			return;
		}

		if(ixi==0xFFFC)
		{
			ct=(u32 *)cibase;	cs=(u32 *)pibase;	str1=ystride>>2;
			BTIC6A_DecodeCheckOutputRange(ctx, ct);
			for(i=0; i<16; i++)
			{
				ct[ 0]=cs[ 0]; ct[ 1]=cs[ 1]; ct[ 2]=cs[ 2]; ct[ 3]=cs[ 3];
				ct[ 4]=cs[ 4]; ct[ 5]=cs[ 5]; ct[ 6]=cs[ 6]; ct[ 7]=cs[ 7];
				ct[ 8]=cs[ 8]; ct[ 9]=cs[ 9]; ct[10]=cs[10]; ct[11]=cs[11];
				ct[12]=cs[12]; ct[13]=cs[13]; ct[14]=cs[14]; ct[15]=cs[15];
				ct+=str1;	cs+=str1;
			}
			return;
		}

		return;
	}

	if(ixi&0x4000)
	{
		BTIC6A_DecodeBlock3Pixels8xIndex(ctx, cibase, ystride, ixi, rot);
		return;
	}

	csi=ctx->cb_16x16+((ixi&(ctx->msk_16x16))*4);
	yst4=ystride*8;
	xst4=8*4;
	
	ciof[bt6a_rotab[rot+ 0]]=0;
	ciof[bt6a_rotab[rot+ 4]]=xst4;
	ciof[bt6a_rotab[rot+ 8]]=yst4;
	ciof[bt6a_rotab[rot+12]]=yst4+xst4;
	
	i=ciof[0];
	BTIC6A_DecodeBlock1PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[0], bt6a_rttab[rot+ 0]);
	i=ciof[1];
	BTIC6A_DecodeBlock1PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[1], bt6a_rttab[rot+ 4]);
	i=ciof[2];
	BTIC6A_DecodeBlock1PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[2], bt6a_rttab[rot+ 8]);
	i=ciof[3];
	BTIC6A_DecodeBlock1PixelsIndex(ctx,
		cibase+i, pibase+i, ystride, csi[3], bt6a_rttab[rot+12]);
}

void BTIC6A_DecodeBlockSoftenLeft(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride)
{
	byte *ct;
	int y;
	
	ct=cibase;
	for(y=0; y<16; y++)
	{
		ct[0]=((3*ct[-4])+(1*ct[ 0]))>>2;
		ct[1]=((3*ct[-3])+(1*ct[ 1]))>>2;
		ct[2]=((3*ct[-2])+(1*ct[ 2]))>>2;

		ct[4]=((2*ct[-4])+(2*ct[ 4]))>>2;
		ct[5]=((2*ct[-3])+(2*ct[ 5]))>>2;
		ct[6]=((2*ct[-2])+(2*ct[ 6]))>>2;

		ct[ 8]=((1*ct[-4])+(3*ct[ 8]))>>2;
		ct[ 9]=((1*ct[-3])+(3*ct[ 9]))>>2;
		ct[10]=((1*ct[-2])+(3*ct[10]))>>2;

		ct+=ystride;
	}
}

void BTIC6A_DecodeBlockSoftenTop(BTIC6A_DecodeContext *ctx,
	byte *cibase, int ystride)
{
	byte *ct_n1;
	byte *ct_p0;
	byte *ct_p1;
	byte *ct_p2;
	int x;
	
	ct_n1=cibase-ystride;
	ct_p0=cibase;
	ct_p1=cibase+ystride;
	ct_p2=ct_p1+ystride;
	for(x=0; x<16; x++)
	{
		ct_p0[0]=((3*ct_n1[0])+(1*ct_p0[0]))>>2;
		ct_p0[1]=((3*ct_n1[1])+(1*ct_p0[1]))>>2;
		ct_p0[2]=((3*ct_n1[2])+(1*ct_p0[2]))>>2;
		ct_p1[0]=((2*ct_n1[0])+(2*ct_p1[0]))>>2;
		ct_p1[1]=((2*ct_n1[1])+(2*ct_p1[1]))>>2;
		ct_p1[2]=((2*ct_n1[2])+(2*ct_p1[2]))>>2;
		ct_p2[0]=((1*ct_n1[0])+(3*ct_p2[0]))>>2;
		ct_p2[1]=((1*ct_n1[1])+(3*ct_p2[1]))>>2;
		ct_p2[2]=((1*ct_n1[2])+(3*ct_p2[2]))>>2;
		ct_n1+=4;	ct_p0+=4;
		ct_p1+=4;	ct_p2+=4;
	}
}

void BTIC6A_DecodeMacroblockPixelsIndex(BTIC6A_DecodeContext *ctx, int ixi)
{
	byte *cimg, *cibase;
	byte *pimg, *pibase;
	int ystride;
	int mx, my, bx, by, px, py, xs, ys;

	xs=ctx->xs;		ys=ctx->ys;
	mx=ctx->mv_x;	my=ctx->mv_y;
	cimg=ctx->cimg;	pimg=ctx->pimg;
	bx=ctx->c_x*16;	by=ctx->c_y*16;
	px=bx+mx;		py=by+my;
	ystride=xs*4;
	
	if(((u16)(px|py))>xs)
	{
		if(px<(-15))	px=-15;
		if(py<(-14))	py=-14;
		if(px>(xs+15))	px=xs+15;
		if(py>(ys+15))	py=ys+14;
	}
	
	cibase=cimg+(by*xs+bx)*4;
	pibase=pimg+(py*xs+px)*4;
	BTIC6A_DecodeBlock0PixelsIndex(ctx, cibase, pibase, ystride, ixi, 0);

#if 0
	if(!ctx->is_pframe)
	{
		if(((ixi&0xC000)==0x4000) || (ixi==0xFFFF))
		{
			if(bx)
				{ BTIC6A_DecodeBlockSoftenLeft(ctx, cibase, ystride); }
			if(by)
				{ BTIC6A_DecodeBlockSoftenTop(ctx, cibase, ystride); }
		}
	}
#endif
}

#ifndef BTIC6A_ENABLE_DECLINT

#define BTIC6A_DecodeLintCheckIndexL3(ctx, ix2)
#define BTIC6A_DecodeLintCheckIndexL2(ctx, ix2)
#define BTIC6A_DecodeLintCheckIndexL1(ctx, ix2)
#define BTIC6A_DecodeLintCheckIndexL0(ctx, ix2)

#else

void BTIC6A_DecodeLintCheckIndexL3(BTIC6A_DecodeContext *ctx, int ix2)
{
	byte *ct_y, *ct_c;
	int j;

	if(ix2&0x8000)
	{
		if(ix2==0xFFFF)		return;
//		if(ix2==0xFFFC)		return;
		__debugbreak();
	}

	j=ix2&(ctx->msk_2x2);
	ct_y=ctx->cb_2x2_y+(j*4);
	ct_c=ctx->cb_2x2_c+(j*2);
	
	if(	(ct_y[0]==0xBB) && (ct_y[1]==0xBB) &&
		(ct_y[2]==0xBB) && (ct_y[3]==0xBB) &&
		(ct_c[0]==0xBB) && (ct_c[1]==0xBB))
	{
		__debugbreak();
	}
}

void BTIC6A_DecodeLintCheckIndexL2(BTIC6A_DecodeContext *ctx, int ix2)
{
	u16 *ici;
	int j;

	if(ix2&0x8000)
	{
		if(ix2==0xFFFF)		return;
		if(ix2==0xFFFC)		return;
		__debugbreak();
	}

	if(ix2&0x4000)
	{
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return;
	}

	j=ix2&(ctx->msk_4x4);
	ici=ctx->cb_4x4+(j*4);
	if(ici[0]==0xBBBB)
		{ __debugbreak(); }
}

void BTIC6A_DecodeLintCheckIndexL1(BTIC6A_DecodeContext *ctx, int ix2)
{
	u16 *ici;
	int j;

	if(ix2&0x8000)
	{
		if(ix2==0xFFFF)		return;
		if(ix2==0xFFFC)		return;
		__debugbreak();
	}

	if(ix2&0x4000)
	{
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return;
	}

	j=ix2&(ctx->msk_8x8);
	ici=ctx->cb_8x8+(j*4);
	if(ici[0]==0xBBBB)
		{ __debugbreak(); }
}

void BTIC6A_DecodeLintCheckIndexL0(BTIC6A_DecodeContext *ctx, int ix2)
{
	u16 *ici;
	int j;

	if(ix2&0x8000)
	{
		if(ix2==0xFFFF)		return;
		if(ix2==0xFFFC)		return;
		__debugbreak();
	}

	if(ix2&0x4000)
	{
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return;
	}

	j=ix2&(ctx->msk_16x16);
	ici=ctx->cb_16x16+(j*4);
	if(ici[0]==0xBBBB)
		{ __debugbreak(); }
}

#endif

int BTIC6A_DecodeMacroblockL3(BTIC6A_DecodeContext *ctx, byte **rcs)
{
	byte *cs, *ct_y, *ct_c, *cs_y, *cs_c;
	u64 tg;
	int ix0, ix1, ix2, ix3;
	int j, k;
	
	if(ctx->acc_zero_l3)
	{
		ctx->acc_zero_l3--;
		return(0xFFFF);
	}
	
	cs=*rcs;
	if(ctx->acc_dcom_l3)
	{
		ix2=ctx->rov_2x2;
		ctx->rov_2x2=(ctx->rov_2x2+1)&0x0FFF;
		j=ix2&(ctx->msk_2x2);
		ct_y=ctx->cb_2x2_y+(j*4);
		ct_c=ctx->cb_2x2_c+(j*2);

//		k=ctx->acc_dcom_l3;
//		ctx->acc_dcom_l3=(byte)((k>=8)?(k-4):0);

		k=ctx->acc_dcmt_l3;
		ctx->acc_dcom_l3--;

		if(k==0)
		{
			ct_y[0]=cs[0];
			ct_y[1]=cs[1];
			ct_y[2]=cs[2];
			ct_y[3]=cs[3];
			ct_c[0]=cs[4];
			ct_c[1]=cs[5];
			cs+=6;
		}else
			if(k==1)
		{
			ct_y[0]=((cs[0]&15)-8)<<2;
			ct_y[1]=((cs[0]>>4)-8)<<2;
			ct_y[2]=((cs[1]&15)-8)<<2;
			ct_y[3]=((cs[1]>>4)-8)<<2;
			ct_c[0]=((cs[2]&15)-8)<<2;
			ct_c[1]=((cs[2]>>4)-8)<<2;
			cs+=3;
		}else
			if(k==2)
		{
			tg=btpic_getu32(cs);
			j=tg&3;
			ct_y[0]=(((tg>> 2)&31)-16)<<j;
			ct_y[1]=(((tg>> 7)&31)-16)<<j;
			ct_y[2]=(((tg>>12)&31)-16)<<j;
			ct_y[3]=(((tg>>17)&31)-16)<<j;
			ct_c[0]=(((tg>>22)&31)-16)<<j;
			ct_c[1]=(((tg>>27)&31)-16)<<j;
			cs+=4;
		}else
			if(k==3)
		{
			ct_y[0]=((cs[0]&15)-8)<<3;
			ct_y[1]=((cs[0]>>4)-8)<<3;
			ct_y[2]=((cs[1]&15)-8)<<3;
			ct_y[3]=((cs[1]>>4)-8)<<3;
			ct_c[0]=((cs[2]&15)-8)<<3;
			ct_c[1]=((cs[2]>>4)-8)<<3;
			cs+=3;
		}else
			if(k==4)
		{
			tg=btpic_getu16(cs);
			j=(tg&1)<<1;
			ct_y[0]=(((tg>> 1)&31)-16)<<j;
			ct_y[1]=0;
			ct_y[2]=0;
			ct_y[3]=0;
			ct_c[0]=(((tg>> 6)&31)-16)<<j;
			ct_c[1]=(((tg>>11)&31)-16)<<j;
			cs+=2;
		}else
			if(k==5)
		{
			ct_y[0]=cs[0];	ct_y[1]=0;
			ct_y[2]=0;		ct_y[3]=0;
			ct_c[0]=0;		ct_c[1]=0;
			cs++;
		}
		
		*rcs=cs;
		return(ix2);
	}
	
	tg=btpic_getu64(cs);

	if(!(tg&0x01))
	{
		cs++;

		ix0=((tg>>1)&127);
		ix1=(ix0*7)>>3;
		ix0=(ix0+ctx->strov_2x2)&127;
		ix1=(ix1+ctx->strov_2x2)&127;
		ix2=ctx->stf_2x2[ix0];			ix3=ctx->stf_2x2[ix1];
		ctx->stf_2x2[ix0]=(u16)ix3;		ctx->stf_2x2[ix1]=(u16)ix2;
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return(ix2);
	}else
		if(!(tg&0x02))
	{
		if(!(tg&0x0C))
		{
			cs++;
			ctx->acc_zero_l3=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFF);
		}else
			if(tg&0x04)
		{
			cs+=5;

			ix2=ctx->rov_2x2;
			ctx->rov_2x2=(ctx->rov_2x2+1)&0x0FFF;
			j=ix2&(ctx->msk_2x2);
			ct_y=ctx->cb_2x2_y+(j*4);
			ct_c=ctx->cb_2x2_c+(j*2);

			j=(tg&8)?2:1;
			ct_y[0]=(((tg>> 4)&63)-32)<<j;
			ct_y[1]=(((tg>>10)&63)-32)<<j;
			ct_y[2]=(((tg>>16)&63)-32)<<j;
			ct_y[3]=(((tg>>22)&63)-32)<<j;
			ct_c[0]=(((tg>>28)&63)-32)<<j;
			ct_c[1]=(((tg>>34)&63)-32)<<j;

			*rcs=cs;
			return(ix2);
		}else
		{
			cs+=2;
			ix2=(ctx->rov_2x2-(((tg>>4)&4095)+1))&0x0FFF;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);

			j=ix2&(ctx->msk_2x2);
			cs_y=ctx->cb_2x2_y+(j*4);
			cs_c=ctx->cb_2x2_c+(j*2);

			ix2=ctx->rov_2x2;
			ctx->rov_2x2=(ctx->rov_2x2+1)&0x0FFF;
			j=ix2&(ctx->msk_2x2);
			ct_y=ctx->cb_2x2_y+(j*4);
			ct_c=ctx->cb_2x2_c+(j*2);

			btpic_setu32(ct_y, btpic_getu32(cs_y));
			btpic_setu16(ct_c, btpic_getu16(cs_c));

			ctx->strov_2x2--;
			ctx->stf_2x2[ctx->strov_2x2&127]=(u16)ix2;

			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
			return(ix2);
		}
	}else	
		if(!(tg&0x04))
	{
		if(!(tg&0x08))
		{
			cs+=2;
			ix2=(ctx->rov_2x2-(((tg>>4)&4095)+1))&0x0FFF;
			ctx->strov_2x2--;
			ctx->stf_2x2[ctx->strov_2x2&127]=(u16)ix2;

			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
			return(ix2);
		}else
		{
			cs+=5;

			ix2=ctx->rov_2x2;
			ctx->rov_2x2=(ctx->rov_2x2+1)&0x0FFF;
			j=ix2&(ctx->msk_2x2);
			ct_y=ctx->cb_2x2_y+(j*4);
			ct_c=ctx->cb_2x2_c+(j*2);

			ct_y[0]=((tg>> 4)&63)-32;
			ct_y[1]=((tg>>10)&63)-32;
			ct_y[2]=((tg>>16)&63)-32;
			ct_y[3]=((tg>>22)&63)-32;
			ct_c[0]=((tg>>28)&63)-32;
			ct_c[1]=((tg>>34)&63)-32;

			*rcs=cs;
			return(ix2);
		}
	}else
		if(!(tg&0x08))
	{
		cs++;
//		ctx->acc_dcom_l3=((tg>>4)&15)+4;
		ctx->acc_dcom_l3=((tg>>6)&3)+1;
		ctx->acc_dcmt_l3=(tg>>4)&3;
		ix2=BTIC6A_DecodeMacroblockL3(ctx, &cs);
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return(ix2);
	}else
		if(!(tg&0x10))
	{
		cs++;
//		ctx->acc_dcom_l3=((tg>>4)&15)+4;
		ctx->acc_dcom_l3=((tg>>6)&3)+1;
		ctx->acc_dcmt_l3=((tg>>5)&1)+4;
		ix2=BTIC6A_DecodeMacroblockL3(ctx, &cs);
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
		return(ix2);
	}

	btic6a_dbgfault_0
	return(0);
}

int BTIC6A_DecodeMacroblockL2(BTIC6A_DecodeContext *ctx, byte **rcs)
{
	byte *cs;
	u16 *ct_i, *cs_i;
	int tg, ix0, ix1, ix2, ix3, ix4;
	int i;
	
	if(ctx->acc_zero_l2)
	{
		ctx->acc_zero_l2--;
		return(0xFFFF);
	}

	if(ctx->acc_skip_l2)
	{
		ctx->acc_skip_l2--;
		return(0xFFFC);
	}

	cs=*rcs;

	if(ctx->acc_dcom_l2)
	{
		ctx->acc_dcom_l2--;
		if(ctx->acc_dcmz_l2)
		{
			ix4=BTIC6A_DecodeMacroblockL3(ctx, &cs);
			ix4|=0x4000;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix4);
			return(ix4);
		}

		ix4=ctx->rov_4x4;
		ctx->rov_4x4=(ix4+1)&0x3FFF;
		ct_i=ctx->cb_4x4+((ix4&(ctx->msk_4x4))*4);
		for(i=0; i<4; i++)
		{
			ix2=BTIC6A_DecodeMacroblockL3(ctx, &cs);
			ct_i[i]=(u16)ix2;
		}
		*rcs=cs;
		return(ix4);
	}

	tg=btpic_getu32(cs);
	
	if(!(tg&0x01))
	{
		cs++;
		ix0=((tg>>1)&127);
		ix1=(ix0*7)>>3;
		ix0=(ix0+ctx->strov_4x4)&127;
		ix1=(ix1+ctx->strov_4x4)&127;
		ix2=ctx->stf_4x4[ix0];	ix3=ctx->stf_4x4[ix1];
		ctx->stf_4x4[ix0]=(u16)ix3;	ctx->stf_4x4[ix1]=(u16)ix2;
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL2(ctx, ix2);
		return(ix2);
	}else
		if(!(tg&0x02))
	{
		if(!(tg&0x0C))
		{
			cs++;
			ctx->acc_zero_l2=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFF);
		}else
			if(!(tg&4))
		{
			cs+=2;
			ix2=(ctx->rov_4x4-(((tg>>4)&4095)+1))&0x3FFF;
			BTIC6A_DecodeLintCheckIndexL2(ctx, ix2);

			cs_i=ctx->cb_4x4+((ix2&(ctx->msk_4x4))*4);

			ix2=ctx->rov_4x4;
			ctx->rov_4x4=(ix2+1)&0x3FFF;
			ct_i=ctx->cb_4x4+((ix2&(ctx->msk_4x4))*4);

			ct_i[0]=cs_i[0];	ct_i[1]=cs_i[1];
			ct_i[2]=cs_i[2];	ct_i[3]=cs_i[3];

			ctx->strov_4x4--;
			ctx->stf_4x4[ctx->strov_4x4&127]=(u16)ix2;
			*rcs=cs;
			return(ix2);
		}else
			if(!(tg&8))
		{
			cs++;
			ctx->acc_skip_l2=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFC);
		}else
		{
			cs+=2;
			ix2=(ctx->rov_2x2-(((tg>>4)&4095)+1))&0x0FFF;
			ix2|=0x4000;
			ctx->strov_4x4--;
			ctx->stf_4x4[ctx->strov_4x4&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
			return(ix2);
		}
	}else
		if(!(tg&0x04))
	{
		if(!(tg&0x08))
		{
			cs+=2;
			ix2=(ctx->rov_4x4-(((tg>>4)&4095)+1))&0x3FFF;
			ctx->strov_4x4--;
			ctx->stf_4x4[ctx->strov_4x4&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL2(ctx, ix2);
			return(ix2);
		}else
		{
			btic6a_dbgfault_0
		}
	}else
		if(!(tg&0x08))
	{
		cs++;
		if(!(tg&0x10))
		{
			ctx->acc_dcom_l2=((tg>>5)&7)+1;
			ctx->acc_dcmz_l2=0;
		}else
		{
			btic6a_dbgfault_0
		}
		ix4=BTIC6A_DecodeMacroblockL2(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}else
		if(!(tg&0x10))
	{
		cs++;
		if(!(tg&0x20))
		{
			ctx->acc_dcom_l2=((tg>>6)&3)+1;
			ctx->acc_dcmz_l2=1;
		}else
		{
//			btic6a_dbgfault_0
			/* Gradient Mode, Ignore for L2 for now. */
		}
		ix4=BTIC6A_DecodeMacroblockL2(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}

	btic6a_dbgfault_0
	return(0);
}

int BTIC6A_DecodeMacroblockL1(BTIC6A_DecodeContext *ctx, byte **rcs)
{
	byte *cs;
	u16 *ct_i, *cs_i;
	int tg, ix0, ix1, ix2, ix3, ix4;
	int i;
	
	if(ctx->acc_zero_l1)
	{
		ctx->acc_zero_l1--;
		return(0xFFFF);
	}

	if(ctx->acc_skip_l1)
	{
		ctx->acc_skip_l1--;
		return(0xFFFC);
	}
	
	cs=*rcs;

	if(ctx->acc_dcom_l1)
	{
		ctx->acc_dcom_l1--;
		if(ctx->acc_dcmz_l1)
		{
			ix4=BTIC6A_DecodeMacroblockL3(ctx, &cs);
//			ix4|=0x4000;
			ix4|=0x4000|((ctx->acc_dcmg_l1&3)<<12);
			*rcs=cs;
			return(ix4);
		}

		ix4=ctx->rov_8x8;
		ctx->rov_8x8=(ix4+1)&0x3FFF;
		ct_i=ctx->cb_8x8+((ix4&(ctx->msk_8x8))*4);
		for(i=0; i<4; i++)
			ct_i[i]=(u16)(BTIC6A_DecodeMacroblockL2(ctx, &cs));
		*rcs=cs;
		return(ix4);
	}
	
	tg=btpic_getu32(cs);

	if(!(tg&0x01))
	{
		cs++;
		ix0=((tg>>1)&127);
		ix1=(ix0*7)>>3;
		ix0=(ix0+ctx->strov_8x8)&127;
		ix1=(ix1+ctx->strov_8x8)&127;
		ix2=ctx->stf_8x8[ix0];		ix3=ctx->stf_8x8[ix1];
		ctx->stf_8x8[ix0]=(u16)ix3;	ctx->stf_8x8[ix1]=(u16)ix2;
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL1(ctx, ix2);
		return(ix2);
	}else
		if(!(tg&0x02))
	{
		if(!(tg&0x0C))
		{
			cs++;
			ctx->acc_zero_l1=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFF);
		}else
			if(!(tg&0x04))
		{
			cs+=2;
			ix2=(ctx->rov_8x8-(((tg>>4)&4095)+1))&0x3FFF;

			BTIC6A_DecodeLintCheckIndexL1(ctx, ix2);

			cs_i=ctx->cb_8x8+((ix2&(ctx->msk_8x8))*4);

			ix2=ctx->rov_8x8;
			ctx->rov_8x8=(ix2+1)&0x3FFF;
			ct_i=ctx->cb_8x8+((ix2&(ctx->msk_8x8))*4);

			ct_i[0]=cs_i[0];	ct_i[1]=cs_i[1];
			ct_i[2]=cs_i[2];	ct_i[3]=cs_i[3];

			ctx->strov_8x8--;
			ctx->stf_8x8[ctx->strov_8x8&127]=(u16)ix2;
			*rcs=cs;
			return(ix2);
		}else
			if(!(tg&0x08))
		{
			cs++;
			ctx->acc_skip_l1=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFC);
		}else
		{
			cs+=2;
			ix2=(ctx->rov_2x2-(((tg>>4)&4095)+1))&0x0FFF;
//			ix2|=0x4000;
			ix2|=0x4000|((ctx->acc_dcmg_l1&3)<<12);
			ctx->strov_8x8--;
			ctx->stf_8x8[ctx->strov_8x8&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
			return(ix2);
		}
	}else
		if(!(tg&0x04))
	{
		if(!(tg&0x08))
		{
			cs+=2;
			ix2=(ctx->rov_8x8-(((tg>>4)&4095)+1))&0x3FFF;
			ctx->strov_8x8--;
			ctx->stf_8x8[ctx->strov_8x8&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL1(ctx, ix2);
			return(ix2);
		}else
		{
			btic6a_dbgfault_0
		}
	}else
		if(!(tg&0x08))
	{
		cs++;
		if(!(tg&0x10))
			{ ctx->acc_dcom_l1=((tg>>5)&7)+1; }
		else
		{	ctx->acc_dcom_l2=((tg>>5)&7)+1;
			ctx->acc_dcom_l1=1+(ctx->acc_dcom_l2>>2);	}
		ctx->acc_dcmz_l1=0;

		ix4=BTIC6A_DecodeMacroblockL1(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}else
		if(!(tg&0x10))
	{
		cs++;
		if(!(tg&0x20))
		{
			ctx->acc_dcom_l1=((tg>>6)&3)+1;
			ctx->acc_dcmz_l1=1;
		}else
		{
//			ctx->acc_dcom_l1=((tg>>6)&3)+1;
//			ctx->acc_dcmz_l1=3;
			ctx->acc_dcmg_l1=((tg>>6)&3);
			if(ctx->msk_2x2&0x3000)
				ctx->acc_dcmg_l1=0;
		}
		ix4=BTIC6A_DecodeMacroblockL1(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}
	btic6a_dbgfault_0
	return(0);
}

int BTIC6A_DecodeMacroblockL0(BTIC6A_DecodeContext *ctx, byte **rcs)
{
	byte *cs;
	u16 *ct_i;
	int tg, ix0, ix1, ix2, ix3, ix4;
	int i;
	
	if(ctx->acc_zero_l0)
	{
		ctx->acc_zero_l0--;
		return(0xFFFF);
	}

	if(ctx->acc_skip_l0)
	{
		ctx->acc_skip_l0--;
		return(0xFFFC);
	}

	cs=*rcs;

	if(ctx->acc_dcom_l0)
	{
		ctx->acc_dcom_l0--;
		if(ctx->acc_dcmz_l0)
		{
			ix4=BTIC6A_DecodeMacroblockL3(ctx, &cs);
//			ix4|=0x4000;
			ix4|=0x4000|((ctx->acc_dcmg_l0&3)<<12);
			*rcs=cs;
			return(ix4);
		}

		ix4=ctx->rov_16x16;
		ctx->rov_16x16=(ix4+1)&0x3FFF;
		ct_i=ctx->cb_16x16+((ix4&(ctx->msk_16x16))*4);
		for(i=0; i<4; i++)
		{
			ct_i[i]=(u16)(BTIC6A_DecodeMacroblockL1(ctx, &cs));
			BTIC6A_DecodeLintCheckIndexL1(ctx, ct_i[i]);
		}
		*rcs=cs;
		return(ix4);
	}

	tg=btpic_getu32(cs);
	
	if(!(tg&0x01))
	{
		cs++;
		ix0=((tg>>1)&127);
		ix1=(ix0*7)>>3;
		ix0=(ix0+ctx->strov_16x16)&127;
		ix1=(ix1+ctx->strov_16x16)&127;
		ix2=ctx->stf_16x16[ix0];		ix3=ctx->stf_16x16[ix1];
		ctx->stf_16x16[ix0]=(u16)ix3;	ctx->stf_16x16[ix1]=(u16)ix2;
		*rcs=cs;
		BTIC6A_DecodeLintCheckIndexL0(ctx, ix2);
		return(ix2);
	}else
		if(!(tg&0x02))
	{
		if(!(tg&0x0C))
		{
			cs++;
			ctx->acc_zero_l0=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFF);
		}else
			if(!(tg&0x04))
		{
			btic6a_dbgfault_0
		}else
			if(!(tg&0x08))
		{
			cs++;
			ctx->acc_skip_l0=(tg>>4)&15;
			*rcs=cs;
			return(0xFFFC);
		}else
		{
			cs+=2;
			ix2=(ctx->rov_2x2-(((tg>>4)&4095)+1))&0x0FFF;
//			ix2|=0x4000;
			ix2|=0x4000|((ctx->acc_dcmg_l0&3)<<12);
			ctx->strov_16x16--;
			ctx->stf_16x16[ctx->strov_16x16&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL3(ctx, ix2);
			return(ix2);
		}
	}else
		if(!(tg&0x04))
	{
		if(!(tg&0x08))
		{
			cs+=2;
			ix2=(ctx->rov_16x16-(((tg>>4)&4095)+1))&0x3FFF;
			ctx->strov_16x16--;
			ctx->stf_16x16[ctx->strov_16x16&127]=(u16)ix2;
			*rcs=cs;
			BTIC6A_DecodeLintCheckIndexL0(ctx, ix2);
			return(ix2);
		}else
		{
			cs+=2;
			ctx->mv_x=((tg>> 4)&63)-32;
			ctx->mv_y=((tg>>10)&63)-32;
			ix4=BTIC6A_DecodeMacroblockL0(ctx, &cs);
			*rcs=cs;
			return(ix4);
		}
	}else
		if(!(tg&0x08))
	{
		cs++;
		if(!(tg&0x10))
			{ ctx->acc_dcom_l0=((tg>>5)&7)+1; }
		else
		{	ctx->acc_dcom_l1=((tg>>5)&7)+1;
			ctx->acc_dcom_l0=1+(ctx->acc_dcom_l2>>2);	}
		ctx->acc_dcmz_l0=0;
		ix4=BTIC6A_DecodeMacroblockL0(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}else
		if(!(tg&0x10))
	{
		cs++;
		if(!(tg&0x20))
		{
			ctx->acc_dcom_l0=((tg>>6)&3)+1;
			ctx->acc_dcmz_l0=1;
		}else
		{
//			ctx->acc_dcom_l0=((tg>>6)&3)+1;
//			ctx->acc_dcmz_l0=3;
			ctx->acc_dcmg_l0=((tg>>6)&3);
			if(ctx->msk_2x2&0x3000)
				ctx->acc_dcmg_l0=0;
		}
		ix4=BTIC6A_DecodeMacroblockL0(ctx, &cs);
		*rcs=cs;
		return(ix4);
	}
	
	btic6a_dbgfault_0
	return(0);
}

int BTIC6A_DecodeMacroblock(BTIC6A_DecodeContext *ctx)
{
	byte *cs;
	int ix, x, y, z;

	x=ctx->c_x;
	y=ctx->c_y;
	z=y*ctx->xsc+x;

	if(ctx->acc_skip_l0)
	{
		ctx->acc_skip_l0--;
		
		if(!ctx->mv_x && !ctx->mv_y)
		{
			if(ctx->ciskm[z>>5]&ctx->piskm[z>>5]&(1U<<(z&31)))
			{
				/* already up to date. */
				return(0);
			}
		
			/* Plain Skip */
			ctx->ciskm[z>>5]|=(1U<<(z&31));
		}else
		{
			/* Not plain skip. */
			ctx->ciskm[z>>5]&=~(1U<<(z&31));
		}

		/* Contents changed. */
		if(x<ctx->cixt[y*2+0])
			ctx->cixt[y*2+0]=x;
		if(x>ctx->cixt[y*2+1])
			ctx->cixt[y*2+1]=x;
		
		BTIC6A_DecodeMacroblockPixelsIndex(ctx, 0xFFFC);
		return(0);
	}

	/* Mark block as changed. */
	if(x<ctx->cixt[y*2+0])
		ctx->cixt[y*2+0]=x;
	if(x>ctx->cixt[y*2+1])
		ctx->cixt[y*2+1]=x;

//	z=y*ctx->cxs+x;
	ctx->ciskm[z>>5]&=~(1U<<(z&31));

	if(ctx->acc_zero_l0)
	{
		ctx->acc_zero_l0--;
		BTIC6A_DecodeMacroblockPixelsIndex(ctx, 0xFFFF);
		return(0);
	}
	
	cs=ctx->cs;
	if(cs>=ctx->cse)
	{
		ctx->errorstatus=1;
		return(-1);
	}
	
	ix=BTIC6A_DecodeMacroblockL0(ctx, &cs);
	BTIC6A_DecodeMacroblockPixelsIndex(ctx, ix);
	ctx->cs=cs;
	return(0);
}

int BTIC6A_DecodeFrameInner(BTIC6A_DecodeContext *ctx, byte *idat, int szidat)
{
	byte *cs, *cse;
	int x, y, xs, ys, cxs, cys;

	xs=ctx->xs;			ys=ctx->ys;
	cxs=(xs+15)>>4;		cys=(ys+15)>>4;
	
	ctx->rov_2x2=0;		ctx->rov_4x4=0;
	ctx->rov_8x8=0;		ctx->rov_16x16=0;

	ctx->strov_2x2=0;	ctx->strov_4x4=0;
	ctx->strov_8x8=0;	ctx->strov_16x16=0;

	ctx->acc_zero_l3=0;	ctx->acc_zero_l2=0;
	ctx->acc_zero_l1=0;	ctx->acc_zero_l0=0;
	ctx->acc_dcom_l3=0;	ctx->acc_dcom_l2=0;
	ctx->acc_dcom_l1=0;	ctx->acc_dcom_l0=0;

	ctx->acc_skip_l0=0;	ctx->acc_skip_l1=0;
	ctx->acc_skip_l2=0; ctx->acc_dcmz_l0=0;
	ctx->acc_dcmz_l1=0; ctx->acc_dcmz_l2=0;
	ctx->acc_dcmg_l0=0; ctx->acc_dcmg_l1=0;
	ctx->acc_dcmt_l3=0;
	
	ctx->clr_y=0x80;	ctx->clr_u=0x80;	ctx->clr_v=0x80;
	ctx->mv_x=0;		ctx->mv_y=0;

	ctx->errorstatus=0;

	if(ctx->ppbuf && (ctx->ppsz>0))
	{
		cs=ctx->ppbuf;
		cse=cs+(ctx->ppsz);
		while(cs<cse)
			{ BTIC6A_DecodeMacroblockL0(ctx, &cs); }
		if(cs>cse)
		{
//			__debugbreak();
			btic6a_dbgfault_0
			return(-1);
		}
	}

	ctx->cs=idat;
	ctx->cse=idat+szidat;
	for(y=0; y<cys; y++)
	{
		ctx->cixt[y*2+0]=0xFFFF;
		ctx->cixt[y*2+1]=0x0000;
		for(x=0; x<cxs; x++)
		{
			ctx->c_x=x;		ctx->c_y=y;
			BTIC6A_DecodeMacroblock(ctx);
			if(ctx->errorstatus)
				return(-1);
		}
	}
	return(0);
}

void BTIC6A_DecodeCopyFrameClrs(BTIC6A_DecodeContext *ctx,
	byte *oimg, int oystr, int clrs)
{
	byte *cimg;
	byte *ycs, *yct, *cs, *ct;
	int cr, cg, cb, ca, px;
	int x, y, y1, yn, xs, ys, xsr, ysr, iystr, ystr2, oystra;
	int cx0, cx1, xco, xcsz;
	int ocn, rgflip, cdblbfr;
	
	/* client is using single or double buffering. */
	cdblbfr=(ctx->p2dest==ctx->p0dest);
	
	ocn=4; rgflip=0;
	if(	(clrs==BTIC4B_CLRS_RGB) ||
		(clrs==BTIC4B_CLRS_BGR))
			ocn=3;
	if(	(clrs==BTIC4B_CLRS_RGB) ||
		(clrs==BTIC4B_CLRS_RGBA) ||
		(clrs==BTIC4B_CLRS_RGBX))
			rgflip=2;
	
	xs=ctx->xs;			ys=ctx->ys;
	xsr=ctx->xsr;		ysr=ctx->ysr;
	cimg=ctx->cimg;		iystr=xs*4;
	
	oystra=oystr;
	if(oystr<0)
	{
		oystra=-oystr;
//		oimg+=(ysr-1)*oystra;
	}
	
	if(clrs==BTIC4B_CLRS_RGB555)
	{
		ycs=cimg;	yct=oimg;
		for(y=0; y<ysr; y++)
		{
			cs=ycs;
			ct=yct;
			for(x=0; x<xsr; x++)
			{
				cb=cs[0]; cg=cs[1]; cr=cs[2]; ca=cs[3];
				cr>>=3;	cg>>=3;	cb>>=3;
				px=(cr<<10)|(cg<<5)|cb;
				if(ca<128)
					px=0x8000;
				btpic_setu16(ct, (u16)px);
				cs+=4; ct+=2;
			}
			ycs+=iystr;
			yct+=oystr;
		}
		return;
	}
	
	if((ocn==4) && !rgflip)
	{
#if 0
		if(oystr==iystr)
		{
			memcpy(oimg, cimg, ys*oystr);
			return;
		}
#endif
		ystr2=oystra;
		if(iystr<ystr2)
			ystr2=iystr;

#if 1
		if(cdblbfr)
		{
			for(y=0; y<ysr; y+=16)
			{
				cx0=ctx->cixt[(y>>4)*2+0];
				cx1=ctx->cixt[(y>>4)*2+1];
				if(cx0>cx1)
					continue;
				yn=y+16;
				if(yn>ysr)	yn=ysr;
				xco=cx0*64;
				xcsz=((cx1-cx0)+1)*64;
				if((xco+xcsz)>ystr2)
					xcsz=ystr2-xco;
				for(y1=y; y1<yn; y1++)
					{ memcpy(oimg+y1*oystr+xco, cimg+y1*iystr+xco, xcsz); }
			}
			return;
		}
#endif
	
		for(y=0; y<ysr; y++)
			{ memcpy(oimg+y*oystr, cimg+y*iystr, ystr2); }
		return;
	}
	
	ycs=cimg;	yct=oimg;
	for(y=0; y<ysr; y++)
	{
		cs=ycs;
		ct=yct;
		for(x=0; x<xsr; x++)
		{
			ct[0]=cs[0^rgflip];
			ct[1]=cs[1];
			ct[2]=cs[2^rgflip];
			if(ocn==4)
				ct[3]=cs[3];
			cs+=4; ct+=ocn;
		}
		ycs+=iystr;
		yct+=oystr;
	}
}

int BTIC6A_DecodeFrame(BTIC6A_DecodeContext *ctx,
	byte *cibuf, int cisz,
	void *cimg, int cystr, int clrs)
{
	byte *cs, *cs0, *cs1, *cse, *cs0e, *z3dat, *ppdat;
	byte *idat, *pdat;
	u16 *pixt0, *pixt1;
	u32 *pixm0, *pixm1;

	int ix0, ix1, ix2, ix3;
	int tg, sz, ipsz, zsz, dsz, ppsz;
	int j, k;
	
	cs=cibuf;
	cse=cibuf+cisz;
	idat=NULL;
	pdat=NULL;
	z3dat=NULL;
	ppdat=NULL;
	
	while(cs<cse)
	{
		tg=btpic_getu32(cs+0);
		sz=btpic_getu32(cs+4);
		if(tg&0x80808080)
		{
			tg=btpic_getu16(cs+0);
			sz=btpic_getu16(cs+2);
			if((tg&0x8080) || !(sz&0x8000))
				break;
			sz^=0xFFFF;
			if(sz<4)
				break;
			cs0=cs+4;
		}else
		{
			sz=~sz;
			if(sz<8)
				break;
			cs0=cs+8;
		}

		cs0e=cs+sz;
		cs=cs0e;

		if(tg==BTPIC_TCC_IX)
			{ idat=cs0; ipsz=cs0e-cs0; continue; }
		if(tg==BTPIC_TCC_PX)
			{ pdat=cs0; ipsz=cs0e-cs0; continue; }
		if(tg==BTPIC_TCC_PP)
			{ ppdat=cs0; ppsz=cs0e-cs0; continue; }

		if(tg==BTPIC_TCC_Z3)
			{ z3dat=cs0; zsz=cs0e-cs0; continue; }
		
		if(tg==BTPIC_TCC_HX)
		{
			if(!ctx->cb_2x2_y)
			{
				ctx->xsr=btpic_getu16(cs0+0);
				ctx->ysr=btpic_getu16(cs0+2);
				ctx->xsc=(ctx->xsr+15)>>4;
				ctx->ysc=(ctx->ysr+15)>>4;
				ctx->xs=ctx->xsc<<4;
				ctx->ys=ctx->ysc<<4;

				k=btpic_getu16(cs0+6);
				
				ix3=1<<((k>> 0)&15);
				ix2=1<<((k>> 4)&15);
				ix1=1<<((k>> 8)&15);
				ix0=1<<((k>>12)&15);

				j=((ix2+ix1+ix0+16)*8)+((ix3+8)*6);

				ctx->cb_ram=malloc(j);
				ctx->cb_ram_sz=j;
				memset(ctx->cb_ram, 0x00, j);
				
				ctx->cb_2x2_y=ctx->cb_ram+(4*6);
				ctx->cb_2x2_c=ctx->cb_2x2_y+(ix3*4);

				ctx->cb_4x4=(u16 *)(ctx->cb_ram+((ix3+4)*6));
				ctx->cb_8x8=ctx->cb_4x4+(ix2*4);
				ctx->cb_16x16=ctx->cb_8x8+(ix1*4);

				ctx->msk_2x2=(u16)(ix3-1);
				ctx->msk_4x4=(u16)(ix2-1);
				ctx->msk_8x8=(u16)(ix1-1);
				ctx->msk_16x16=(u16)(ix0-1);
			
				/* current and backbuffer images, padded out */
				if(!ctx->cimg2x)
				{
					ctx->cimg2x=malloc(ctx->xs*((ctx->ys+48)*2)*4);
					memset(ctx->cimg2x, 0x00, ctx->xs*((ctx->ys+48)*2)*4);

					ctx->cimg=ctx->cimg2x+(ctx->xs*24)*4;
					ctx->pimg=ctx->cimg+(ctx->xs*(ctx->ys+24))*4;

					j=ctx->ysc*2*4;
					ctx->cixt2x=malloc(j);
					memset(ctx->cixt2x, 0, j);

					ctx->cixt=ctx->cixt2x;
					ctx->pixt=ctx->cixt2x+ctx->ysc*2;

					j=(((ctx->xsc*ctx->ysc*2)+127)/128)*16;
					ctx->ciskm2x=malloc(j);
					memset(ctx->ciskm2x, 0, j);
					ctx->ciskm=ctx->ciskm2x;
					ctx->piskm=ctx->ciskm2x+(((ctx->xsc*ctx->ysc+63)/64)*2);
				}
			}else
			{
				if(	(ctx->xsr!=btpic_getu16(cs0+0)) ||
					(ctx->ysr!=btpic_getu16(cs0+2)) )
				{
					__debugbreak();
				}

				k=btpic_getu16(cs0+6);

				ix3=1<<((k>> 0)&15);
				ix2=1<<((k>> 4)&15);
				ix1=1<<((k>> 8)&15);
				ix0=1<<((k>>12)&15);

				if(	(ctx->msk_2x2  !=(u16)(ix3-1)) ||
					(ctx->msk_4x4  !=(u16)(ix2-1)) ||
					(ctx->msk_8x8  !=(u16)(ix1-1)) ||
					(ctx->msk_16x16!=(u16)(ix0-1)) )
						{ __debugbreak(); }

#ifdef BTIC6A_ENABLE_DECLINT
				j=ctx->cb_ram_sz;
//				memset(ctx->cb_ram, 0x00, j);
				memset(ctx->cb_ram, 0xBB, j);
#endif
			}
		}
	}

#ifdef RP2POST_RP2AUTO_C
	if(z3dat)
	{
		dsz=btpic_getu32(z3dat+0);
		
		if(!ctx->tfzbuf)
		{
			sz=4096;
			while(sz<=(dsz+512))
				sz=sz+(sz>>1);
			ctx->tfzsz=sz;
			ctx->tfzbuf=malloc(sz);
			ctx->tfz2buf=malloc(sz);
		}

		zsz=ctx->tfzsz;
		
		if(((z3dat[4]&0x0F)==0x00) && (z3dat[5]==0x00))
		{
			sz=PostRp2_DecodeBufferPostRp2(
				ctx->tfz2buf, z3dat+4, ctx->tfzsz, zsz);
			PostRp2Stf_DecodeRP2(ctx->tfzbuf, ctx->tfz2buf, dsz, sz);
		}else
		{
//			PostRp2_DecodeBufferRp2Full(ctx->tfzbuf, z3dat, dsz, zsz);
			PostRp2Stf_DecodeRP2(ctx->tfzbuf, z3dat+4, dsz, zsz);
		}
		return(BTIC6A_DecodeFrame(ctx, ctx->tfzbuf, dsz, cimg, cystr, clrs));
	}
#endif

	if(ppdat)
	{
		if(ctx->ppbuf && (ppsz>ctx->ppbsz))
		{
			free(ctx->ppbuf);
			ctx->ppbuf=NULL;
		}
	
		if(!ctx->ppbuf)
		{
			k=4096;
			while(ppsz>=k)
				{ k=k+(k>>1); }
			ctx->ppbuf=malloc(k);
			ctx->ppbsz=k;
		}
		
		memcpy(ctx->ppbuf, ppdat, ppsz);
		ctx->ppsz=ppsz;
	}else
	{
		if(idat)
			ctx->ppsz=0;
	}

	ctx->p2dest=ctx->p1dest;
	ctx->p1dest=ctx->p0dest;
	ctx->p0dest=cimg;

	if(idat)
	{
		if(!ctx->cimg2x)
			return(-1);
		ctx->cimg_e=ctx->cimg+(ctx->xs*ctx->ys*4);
		ctx->is_pframe=0;
		BTIC6A_DecodeFrameInner(ctx, idat, ipsz);
		BTIC6A_DecodeCopyFrameClrs(ctx, cimg, cystr, clrs);
	}

	if(pdat)
	{
		if(!ctx->cimg2x)
			return(-1);

		cs0=ctx->cimg;	cs1=ctx->pimg;
		ctx->cimg=cs1;	ctx->pimg=cs0;
		ctx->cimg_e=ctx->cimg+(ctx->xs*ctx->ys*4);

		pixt0=ctx->cixt;	pixt1=ctx->pixt;
		ctx->cixt=pixt1;	ctx->pixt=pixt0;

		pixm0=ctx->ciskm;	pixm1=ctx->piskm;
		ctx->ciskm=pixm1;	ctx->piskm=pixm0;
		
		ctx->is_pframe=1;

		BTIC6A_DecodeFrameInner(ctx, pdat, ipsz);
		BTIC6A_DecodeCopyFrameClrs(ctx, cimg, cystr, clrs);
	}
	return(0);
}
