#pragma once

enum soundlevel_t {
	SNDLVL_NONE = 0,

	SNDLVL_20dB = 20,			
	SNDLVL_25dB = 25,			
	SNDLVL_30dB = 30,			
	SNDLVL_35dB = 35,
	SNDLVL_40dB = 40,
	SNDLVL_45dB = 45,			

	SNDLVL_50dB = 50,	
	SNDLVL_55dB = 55,	

	SNDLVL_IDLE = 60,	
	SNDLVL_60dB = 60,	

	SNDLVL_65dB = 65,	
	SNDLVL_STATIC = 66,	

	SNDLVL_70dB = 70,	

	SNDLVL_NORM = 75,
	SNDLVL_75dB = 75,	

	SNDLVL_80dB = 80,	
	SNDLVL_TALKING = 80,
	SNDLVL_85dB = 85,	
	SNDLVL_90dB = 90,	
	SNDLVL_95dB = 95,
	SNDLVL_100dB = 100,
	SNDLVL_105dB = 105,
	SNDLVL_110dB = 110,
	SNDLVL_120dB = 120,
	SNDLVL_130dB = 130,

	SNDLVL_GUNFIRE = 140,	
	SNDLVL_140dB = 140,	

	SNDLVL_150dB = 150,	

	SNDLVL_180dB = 180,			
};

struct SoundInfo_t {
	int				 	nSequenceNumber;
	int				 	nEntityIndex;
	int				 	nChannel;
	const char*		 	pszName;
	Vector			 	vOrigin;
	Vector			 	vDirection;
	float			 	fVolume;
	soundlevel_t	 	Soundlevel;
	bool			 	bLooping;
	int				 	nPitch;
	int				 	nSpecialDSP;
	Vector			 	vListenerOrigin;
	int				 	nFlags;
	int 			 	nSoundNum;
	float			 	fDelay;
	bool			 	bIsSentence;
	bool			 	bIsAmbient;
	int				 	nSpeakerEntity;
};

struct SpatializationInfo_t {
	typedef enum {
		SI_INCREATION = 0,
		SI_INSPATIALIZATION
	} SPATIALIZATIONTYPE;

	SPATIALIZATIONTYPE	type;
	SoundInfo_t			info;
	Vector*				pOrigin;
	Angle*				pAngles;
	float*				pflRadius;
};