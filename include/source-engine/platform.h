#pragma once

template <typename T>

inline T WordSwapC(T w)
{
	uint16_t temp;

	temp = ((*((uint16_t*)&w) & 0xff00) >> 8);
	temp |= ((*((uint16_t*)&w) & 0x00ff) << 8);

	return *((T*)&temp);
}

template <typename T>

inline T DWordSwapC(T dw)
{
	uint32_t temp;

	temp = *((uint32_t*)&dw) >> 24;
	temp |= ((*((uint32_t*)&dw) & 0x00FF0000) >> 8);
	temp |= ((*((uint32_t*)&dw) & 0x0000FF00) << 8);
	temp |= ((*((uint32_t*)&dw) & 0x000000FF) << 24);

	return *((T*)&temp);
}

template <typename T>

inline T QWordSwapC(T dw)
{
	uint64_t temp;

	temp = *((uint64_t*)&dw) >> 56;
	temp |= ((*((uint64_t*)&dw) & 0x00FF000000000000ull) >> 40);
	temp |= ((*((uint64_t*)&dw) & 0x0000FF0000000000ull) >> 24);
	temp |= ((*((uint64_t*)&dw) & 0x000000FF00000000ull) >> 8);
	temp |= ((*((uint64_t*)&dw) & 0x00000000FF000000ull) << 8);
	temp |= ((*((uint64_t*)&dw) & 0x0000000000FF0000ull) << 24);
	temp |= ((*((uint64_t*)&dw) & 0x000000000000FF00ull) << 40);
	temp |= ((*((uint64_t*)&dw) & 0x00000000000000FFull) << 56);

	return *((T*)&temp);
}

#define WordSwap  WordSwapC
#define DWordSwap DWordSwapC
#define QWordSwap QWordSwapC

#define SafeSwapFloat( pOut, pIn ) (*((unsigned int*)pOut) = DWordSwap( *((unsigned int*)pIn) ))

inline short	BigShort(short val) { int test = 1; return (*(char*)&test == 1) ? WordSwap(val) : val; }
inline uint16_t BigWord(uint16_t val) { int test = 1; return (*(char*)&test == 1) ? WordSwap(val) : val; }
inline long		BigLong(long val) { int test = 1; return (*(char*)&test == 1) ? DWordSwap(val) : val; }
inline uint32_t BigDWord(uint32_t val) { int test = 1; return (*(char*)&test == 1) ? DWordSwap(val) : val; }
inline short	LittleShort(short val) { int test = 1; return (*(char*)&test == 1) ? val : WordSwap(val); }
inline uint16_t LittleWord(uint16_t val) { int test = 1; return (*(char*)&test == 1) ? val : WordSwap(val); }
inline long		LittleLong(long val) { int test = 1; return (*(char*)&test == 1) ? val : DWordSwap(val); }
inline uint32_t LittleDWord(uint32_t val) { int test = 1; return (*(char*)&test == 1) ? val : DWordSwap(val); }
inline uint64_t LittleQWord(uint64_t val) { int test = 1; return (*(char*)&test == 1) ? val : QWordSwap(val); }
inline short	SwapShort(short val) { return WordSwap(val); }
inline uint16_t SwapWord(uint16_t val) { return WordSwap(val); }
inline long		SwapLong(long val) { return DWordSwap(val); }
inline uint32_t SwapDWord(uint32_t val) { return DWordSwap(val); }

inline void		BigFloat(float* pOut, const float* pIn) { int test = 1; (*(char*)&test == 1) ? SafeSwapFloat(pOut, pIn) : (*pOut = *pIn); }
inline void		LittleFloat(float* pOut, const float* pIn) { int test = 1; (*(char*)&test == 1) ? (*pOut = *pIn) : SafeSwapFloat(pOut, pIn); }
inline void		SwapFloat(float* pOut, const float* pIn) { SafeSwapFloat(pOut, pIn); }

inline unsigned long LoadLittleDWord(const unsigned long* base, unsigned int dwordIndex)
{
	return LittleDWord(base[dwordIndex]);
}

inline void StoreLittleDWord(unsigned long* base, unsigned int dwordIndex, unsigned long dword)
{
	base[dwordIndex] = LittleDWord(dword);
}