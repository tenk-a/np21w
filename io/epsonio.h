
typedef struct {
	UINT8	cpumode;
	UINT8	bankioen;
	UINT8	port0c06;
	UINT8	port0c07;
	UINT8	grph256;
	UINT8	grcg8;
	UINT8	tile8[8];
	UINT8	pal256[256*4];
} _EPSONIO;


#ifdef __cplusplus
extern "C" {
#endif

void epsonio_reset(const NP2CFG *pConfig);
void epsonio_bind(void);
void epsonio_gdcmode(REG8 dat);
void epsonio_setpal256(int color, REG8 dat);

#ifdef __cplusplus
}
#endif

