#pragma once

typedef enum _fieldtypes {
	FIELD_VOID = 0,			// No type or value
	FIELD_FLOAT,			// Any floating point value
	FIELD_STRING,			// A string ID (return from ALLOC_STRING)
	FIELD_VECTOR,			// Any vector, QAngle, or AngularImpulse
	FIELD_QUATERNION,		// A quaternion
	FIELD_INTEGER,			// Any integer or enum
	FIELD_BOOLEAN,			// boolean, implemented as an int, I may use this as a hint for compression
	FIELD_SHORT,			// 2 byte integer
	FIELD_CHARACTER,		// a byte
	FIELD_COLOR32,			// 8-bit per channel r,g,b,a (32bit color)
	FIELD_EMBEDDED,			// an embedded object with a datadesc, recursively traverse and embedded class/structure based on an additional typedescription
	FIELD_CUSTOM,			// special type that contains function pointers to it's read/write/parse functions

	FIELD_CLASSPTR,			// CBaseEntity *
	FIELD_EHANDLE,			// Entity handle
	FIELD_EDICT,			// edict_t *

	FIELD_POSITION_VECTOR,	// A world coordinate (these are fixed up across level transitions automagically)
	FIELD_TIME,				// a floating point time (these are fixed up automatically too!)
	FIELD_TICK,				// an integer tick count( fixed up similarly to time)
	FIELD_MODELNAME,		// Engine string that is a model name (needs precache)
	FIELD_SOUNDNAME,		// Engine string that is a sound name (needs precache)

	FIELD_INPUT,			// a list of inputed data fields (all derived from CMultiInputVar)
	FIELD_FUNCTION,			// A class function pointer (Think, Use, etc)

	FIELD_VMATRIX,			// a vmatrix (output coords are NOT worldspace)

	// NOTE: Use float arrays for local transformations that don't need to be fixed up.
	FIELD_VMATRIX_WORLDSPACE,// A VMatrix that maps some local space to world space (translation is fixed up on level transitions)
	FIELD_MATRIX3X4_WORLDSPACE,	// matrix3x4_t that maps some local space to world space (translation is fixed up on level transitions)

	FIELD_INTERVAL,			// a start and range floating point interval ( e.g., 3.2->3.6 == 3.2 and 0.4 )
	FIELD_MODELINDEX,		// a model index
	FIELD_MATERIALINDEX,	// a material index (using the material precache string table)

	FIELD_VECTOR2D,			// 2 floats

	FIELD_TYPECOUNT,		// MUST BE LAST
} fieldtype_t;

enum {
	TD_OFFSET_NORMAL = 0,
	TD_OFFSET_PACKED = 1,
	TD_OFFSET_COUNT,
};

class ISaveRestoreOps;

struct datamap_t;

struct typedescription_t {
	fieldtype_t					fieldType;
	const char*					fieldName;
	int							fieldOffset[TD_OFFSET_COUNT]; 
	unsigned short				fieldSize;
	short						flags;
	const char*					externalName;
	ISaveRestoreOps*			pSaveRestoreOps;
	void*						inputFunc;
	datamap_t*					td;
	int							fieldSizeInBytes;
	struct typedescription_t*	override_field;
	int							override_count;
	float						fieldTolerance;
};

struct datamap_t {
	typedescription_t*	dataDesc;
	int					dataNumFields;
	char const*			dataClassName;
	datamap_t*			baseMap;
	bool				chains_validated;
	bool				packed_offsets_computed;
	int					packed_size;
};

struct mstudiobonecontroller_t {
	int					bone;	
	int					type;	
	float				start;
	float				end;
	int					rest;	
	int					inputfield;	
	int					unused[8];
};

struct mstudiobone_t {
	int			sznameindex;
	int		 	parent;		
	int			bonecontroller[6];	
	Vector		pos;
	Quaternion	quat;
	RadianEuler	rot;
	Vector		posscale;
	Vector		rotscale;
	matrix3x4_t poseToBone;
	Quaternion	qAlignment;
	int			flags;
	int			proctype;
	int			procindex;		
	mutable int	physicsbone;	
	int			surfacepropidx;
	int			contents;		
	int			unused[8];		

	inline char* const GetName(void) const { 
		return ((char*)this) + sznameindex; 
	}

	inline void* GetProcedure() const { 
		if (procindex == 0) 
			return 0; 
		else 
			return (void*)(((unsigned char*)this) + procindex); 
	};

	inline char* const GetSurfaceProp(void) const { 
		return ((char*)this) + surfacepropidx; 
	}

private:
	mstudiobone_t(const mstudiobone_t& vOther);
};

struct mstudiobbox_t {
	int         bone;
	int         group;
	Vector		bbmin;
	Vector		bbmax;
	int         hitboxnameindex;
	int	        unused[8];
};

struct mstudiohitboxset_t {
	int			sznameindex;
	int			numhitboxes;
	int			hitboxindex;

	inline char* const GetName(void) const {
		return ((char*)this) + sznameindex;
	}

	inline mstudiobbox_t* GetHitbox(int i) const {
		return (mstudiobbox_t*)(((unsigned char*)this) + hitboxindex) + i;
	};
};

struct studiohdr_t {
	int         id;
	int         version;
	int			checksum;
	char        name[64];
	int         length;

	Vector		eyepos;
	Vector		illumposition;
	Vector		hullmin;
	Vector		hullmax;
	Vector		viewbbmin;
	Vector		viewbbmax;

	int         flags;
	int         numbones;
	int         boneindex;
	int         numbonecontrollers;
	int         bonecontrollerindex;
	int         numhitboxsets;
	int         hitboxsetindex;

	inline mstudiobone_t* GetBone(int i) const {
		return (mstudiobone_t*)(((unsigned char*)this) + boneindex) + i;
	};

	inline mstudiobonecontroller_t* GetBoneController(int i) const { 
		return (mstudiobonecontroller_t*)(((unsigned char*)this) + bonecontrollerindex) + i;
	};

	inline mstudiohitboxset_t* GetHitboxSet(int i) const {
		return (mstudiohitboxset_t*)(((unsigned char*)this) + hitboxsetindex) + i;
	};
};

class CModelInfo {
public:
	studiohdr_t* GetStudioModel(const model_t* model) {
		return vmt::call<studiohdr_t*>(this, 28, model);
	}
};