#pragma once

inline int BitByte(int bits)
{
	return (bits + 7) >> 3;
}

namespace bitbuf
{
	inline uint32_t ZigZagEncode32(int32_t n)
	{
		return(n << 1) ^ (n >> 31);
	}

	inline int32_t ZigZagDecode32(uint32_t n)
	{
		return(n >> 1) ^ -static_cast<int32_t>(n & 1);
	}

	inline uint64_t ZigZagEncode64(int64_t n)
	{
		return(n << 1) ^ (n >> 63);
	}

	inline int64_t ZigZagDecode64(uint64_t n)
	{
		return(n >> 1) ^ -static_cast<int64_t>(n & 1);
	}

	const int kMaxVarintBytes = 10;
	const int kMaxVarint32Bytes = 5;
}

class bf_write
{
public:
	bf_write();

	bf_write(void* pData, int nBytes, int nMaxBits = -1);
	bf_write(const char* pDebugName, void* pData, int nBytes, int nMaxBits = -1);

	void			StartWriting(void* pData, int nBytes, int iStartBit = 0, int nMaxBits = -1);
	void			Reset();

	unsigned char*  GetBasePointer() { return (unsigned char*)m_pData; }

	void			SetAssertOnOverflow(bool bAssert);

	const char*		GetDebugName();
	void			SetDebugName(const char* pDebugName);

public:
	void			SeekToBit(int bitPos);

public:
	void			WriteOneBit(int nValue);
	void			WriteOneBitNoCheck(int nValue);
	void			WriteOneBitAt(int iBit, int nValue);
	void			WriteUBitLong(unsigned int data, int numbits, bool bCheckRange = true);
	void			WriteSBitLong(int data, int numbits);
	void			WriteBitLong(unsigned int data, int numbits, bool bSigned);
	bool			WriteBits(const void* pIn, int nBits);
	void			WriteUBitVar(unsigned int data);
	void			WriteVarInt32(uint32_t data);
	void			WriteVarInt64(uint64_t data);
	void			WriteSignedVarInt32(int32_t data);
	void			WriteSignedVarInt64(int64_t data);
	int				ByteSizeVarInt32(uint32_t data);
	int				ByteSizeVarInt64(uint64_t data);
	int				ByteSizeSignedVarInt32(int32_t data);
	int				ByteSizeSignedVarInt64(int64_t data);

	bool			WriteBitsFromBuffer(class bf_read* pIn, int nBits);

	void			WriteBitAngle(float fAngle, int numbits);
	void			WriteBitCoord(const float f);
	void			WriteBitCoordMP(const float f, bool bIntegral, bool bLowPrecision);
	void			WriteBitFloat(float val);
	void			WriteBitVec3Coord(const Vector& fa);
	void			WriteBitNormal(float f);
	void			WriteBitVec3Normal(const Vector& fa);
	void			WriteBitAngles(const Angle& fa);

public:
	void			WriteChar(int val);
	void			WriteByte(int val);
	void			WriteShort(int val);
	void			WriteWord(int val);
	void			WriteLong(long val);
	void			WriteLongLong(int64_t val);
	void			WriteFloat(float val);
	bool			WriteBytes(const void* pBuf, int nBytes);

	bool			WriteString(const char* pStr);

public:
	int				GetNumBytesWritten() const;
	int				GetNumBitsWritten() const;
	int				GetMaxNumBits();
	int				GetNumBitsLeft();
	int				GetNumBytesLeft();

	unsigned char*	GetData();
	const unsigned char* GetData() const;

	bool			CheckForOverflow(int nBits);
	inline bool		IsOverflowed() const { return m_bOverflow; }

	void			SetOverflowFlag();

public:
	unsigned long*  m_pData;
	int				m_nDataBytes;
	int				m_nDataBits;

	int				m_iCurBit;

private:

	bool			m_bOverflow;
	bool			m_bAssertOnOverflow;

	const char*		m_pDebugName;
};

inline int bf_write::GetNumBytesWritten() const
{
	return BitByte(m_iCurBit);
}

inline int bf_write::GetNumBitsWritten() const
{
	return m_iCurBit;
}

inline int bf_write::GetMaxNumBits()
{
	return m_nDataBits;
}

inline int bf_write::GetNumBitsLeft()
{
	return m_nDataBits - m_iCurBit;
}

inline int bf_write::GetNumBytesLeft()
{
	return GetNumBitsLeft() >> 3;
}

inline unsigned char* bf_write::GetData()
{
	return (unsigned char*)m_pData;
}

inline const unsigned char* bf_write::GetData()	const
{
	return (unsigned char*)m_pData;
}

inline bool bf_write::CheckForOverflow(int nBits)
{
	if (m_iCurBit + nBits > m_nDataBits)
	{
		SetOverflowFlag();
	}

	return m_bOverflow;
}

inline void bf_write::SetOverflowFlag()
{
	m_bOverflow = true;
}

inline void bf_write::WriteOneBitNoCheck(int nValue)
{
	extern unsigned long g_LittleBits[32];

	if (nValue)
		m_pData[m_iCurBit >> 5] |= g_LittleBits[m_iCurBit & 31];
	else
		m_pData[m_iCurBit >> 5] &= ~g_LittleBits[m_iCurBit & 31];

	++m_iCurBit;
}

inline void bf_write::WriteOneBit(int nValue)
{
	if (m_iCurBit >= m_nDataBits)
	{
		SetOverflowFlag();

		return;
	}
	WriteOneBitNoCheck(nValue);
}


inline void	bf_write::WriteOneBitAt(int iBit, int nValue)
{
	if (iBit >= m_nDataBits)
	{
		SetOverflowFlag();

		return;
	}

	extern unsigned long g_LittleBits[32];

	if (nValue)
		m_pData[iBit >> 5] |= g_LittleBits[iBit & 31];
	else
		m_pData[iBit >> 5] &= ~g_LittleBits[iBit & 31];
}

inline void bf_write::WriteUBitLong(unsigned int curData, int numbits, bool bCheckRange)
{
	if (GetNumBitsLeft() < numbits)
	{
		m_iCurBit = m_nDataBits;
		SetOverflowFlag();

		return;
	}

	int iCurBitMasked = m_iCurBit & 31;
	int iDWord = m_iCurBit >> 5;
	m_iCurBit += numbits;

	unsigned long* pOut = &m_pData[iDWord];

	curData = (curData << iCurBitMasked) | (curData >> (32 - iCurBitMasked));

	unsigned int temp = 1 << (numbits - 1);
	unsigned int mask1 = (temp * 2 - 1) << iCurBitMasked;
	unsigned int mask2 = (temp - 1) >> (31 - iCurBitMasked);

	int i = mask2 & 1;
	unsigned long dword1 = LoadLittleDWord(pOut, 0);
	unsigned long dword2 = LoadLittleDWord(pOut, i);

	dword1 ^= (mask1 & (curData ^ dword1));
	dword2 ^= (mask2 & (curData ^ dword2));

	StoreLittleDWord(pOut, i, dword2);
	StoreLittleDWord(pOut, 0, dword1);
}

inline void bf_write::WriteUBitVar(unsigned int data)
{
	int n = (data < 0x10u ? -1 : 0) + (data < 0x100u ? -1 : 0) + (data < 0x1000u ? -1 : 0);

	WriteUBitLong(data * 4 + n + 3, 6 + n * 4 + 12);

	if (data >= 0x1000u)
	{
		WriteUBitLong(data >> 16, 16);
	}
}

inline void bf_write::WriteBitFloat(float val)
{
	long intVal;

	intVal = *((long*)&val);
	WriteUBitLong(intVal, 32);
}

template<int SIZE>

class old_bf_write_static : public bf_write
{
public:
	inline old_bf_write_static() : bf_write(m_StaticData, SIZE) {}

	char m_StaticData[SIZE];
};

class bf_read
{
public:
	bf_read();

	bf_read(const void* pData, int nBytes, int nBits = -1);
	bf_read(const char* pDebugName, const void* pData, int nBytes, int nBits = -1);

	void			StartReading(const void* pData, int nBytes, int iStartBit = 0, int nBits = -1);

	void			Reset();

	void			SetAssertOnOverflow(bool bAssert);

	const char*		GetDebugName() const { return m_pDebugName; }
	void			SetDebugName(const char* pName);

	void			ExciseBits(int startbit, int bitstoremove);

public:
	int				ReadOneBit();


protected:
	unsigned int	CheckReadUBitLong(int numbits);
	int				ReadOneBitNoCheck();			
	bool			CheckForOverflow(int nBits);


public:
	const unsigned char* GetBasePointer() { return m_pData; }

	inline int TotalBytesAvailable(void) const
	{
		return m_nDataBytes;
	}

	void            ReadBits(void* pOut, int nBits);

	int             ReadBitsClamped_ptr(void* pOut, size_t outSizeBytes, size_t nBits);

	template <typename T, size_t N>

	int ReadBitsClamped(T(&pOut)[N], size_t nBits)
	{
		return ReadBitsClamped_ptr(pOut, N * sizeof(T), nBits);
	}

	float			ReadBitAngle(int numbits);

	unsigned int	ReadUBitLong(int numbits);
	unsigned int	ReadUBitLongNoInline(int numbits);
	unsigned int	PeekUBitLong(int numbits);
	int				ReadSBitLong(int numbits);

	unsigned int	ReadUBitVar();
	unsigned int	ReadUBitVarInternal(int encodingType);

	uint32_t		ReadVarInt32();
	uint64_t		ReadVarInt64();
	int32_t			ReadSignedVarInt32();
	int64_t			ReadSignedVarInt64();

	unsigned int	ReadBitLong(int numbits, bool bSigned);

	float			ReadBitCoord();
	float			ReadBitCoordMP(bool bIntegral, bool bLowPrecision);
	float			ReadBitFloat();
	float			ReadBitNormal();
	void			ReadBitVec3Coord(Vector& fa);
	void			ReadBitVec3Normal(Vector& fa);
	void			ReadBitAngles(Angle& fa);

	unsigned int	ReadBitCoordBits();
	unsigned int	ReadBitCoordMPBits(bool bIntegral, bool bLowPrecision);

public:
	inline int		ReadChar() { return (char)ReadUBitLong(8); }
	inline int		ReadByte() { return ReadUBitLong(8); }
	inline int		ReadShort() { return (short)ReadUBitLong(16); }
	inline int		ReadWord() { return ReadUBitLong(16); }
	inline long		ReadLong() { return ReadUBitLong(32); }
	int64_t			ReadLongLong();
	float			ReadFloat();
	bool			ReadBytes(void* pOut, int nBytes);


	bool			ReadString(char* pStr, int bufLen, bool bLine = false, int* pOutNumChars = NULL);

	char*			ReadAndAllocateString(bool* pOverflow = 0);

	int				CompareBits(bf_read* other, int bits);
	int				CompareBitsAt(int offset, bf_read* other, int otherOffset, int bits);

public:
	int				GetNumBytesLeft();
	int				GetNumBytesRead();
	int				GetNumBitsLeft();
	int				GetNumBitsRead() const;

	inline bool		IsOverflowed() const { return m_bOverflow; }

	inline bool		Seek(int iBit);					
	inline bool		SeekRelative(int iBitDelta);	

	void			SetOverflowFlag();

public:
	const unsigned char*	m_pData;
	int						m_nDataBytes;
	int						m_nDataBits;

	int				m_iCurBit;

private:
	bool			m_bOverflow;
	bool			m_bAssertOnOverflow;

	const char*		m_pDebugName;
};

inline int bf_read::GetNumBytesRead()
{
	return BitByte(m_iCurBit);
}

inline int bf_read::GetNumBitsLeft()
{
	return m_nDataBits - m_iCurBit;
}

inline int bf_read::GetNumBytesLeft()
{
	return GetNumBitsLeft() >> 3;
}

inline int bf_read::GetNumBitsRead() const
{
	return m_iCurBit;
}

inline bool bf_read::Seek(int iBit)
{
	if (iBit < 0 || iBit > m_nDataBits)
	{
		SetOverflowFlag();
		m_iCurBit = m_nDataBits;
		return false;
	}
	else
	{
		m_iCurBit = iBit;
		return true;
	}
}

inline bool	bf_read::SeekRelative(int iBitDelta)
{
	return Seek(m_iCurBit + iBitDelta);
}

inline bool bf_read::CheckForOverflow(int nBits)
{
	if (m_iCurBit + nBits > m_nDataBits)
	{
		SetOverflowFlag();
	}

	return m_bOverflow;
}

inline int bf_read::ReadOneBitNoCheck()
{
	unsigned char value = m_pData[m_iCurBit >> 3] >> (m_iCurBit & 7);

	++m_iCurBit;

	return value & 1;
}

inline int bf_read::ReadOneBit()
{
	if (GetNumBitsLeft() <= 0)
	{
		SetOverflowFlag();

		return 0;
	}

	return ReadOneBitNoCheck();
}

inline float bf_read::ReadBitFloat()
{
	union { uint32_t u; float f; } c = { ReadUBitLong(32) };
	return c.f;
}

inline unsigned int bf_read::ReadUBitVar()
{
	unsigned int sixbits = ReadUBitLong(6);
	unsigned int encoding = sixbits & 3;

	if (encoding)
	{
		return ReadUBitVarInternal(encoding);
	}

	return sixbits >> 2;
}

inline unsigned int bf_read::ReadUBitLong(int numbits)
{
	if (GetNumBitsLeft() < numbits)
	{
		m_iCurBit = m_nDataBits;

		SetOverflowFlag();

		return 0;
	}

	unsigned int iStartBit = m_iCurBit & 31u;

	int iLastBit = m_iCurBit + numbits - 1;

	unsigned int iWordOffset1 = m_iCurBit >> 5;
	unsigned int iWordOffset2 = iLastBit >> 5;

	m_iCurBit += numbits;

	extern unsigned long g_ExtraMasks[33];

	unsigned int bitmask = g_ExtraMasks[numbits];

	unsigned int dw1 = LoadLittleDWord((unsigned long*)m_pData, iWordOffset1) >> iStartBit;
	unsigned int dw2 = LoadLittleDWord((unsigned long*)m_pData, iWordOffset2) << (32 - iStartBit);

	return (dw1 | dw2) & bitmask;
}

inline int bf_read::CompareBits(bf_read* other, int numbits)
{
	return (ReadUBitLong(numbits) != other->ReadUBitLong(numbits));
}
