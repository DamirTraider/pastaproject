#pragma once
#include "Utils.h"
#include <Windows.h>
#include "Vector.h"
#include "Render.h"

#define BIT64(x)  (1ull << (x))
#ifdef _DEBUG
#define ILINE _inline
#else
#define ILINE __forceinline
#endif


typedef signed char      int8;
typedef signed short     int16;
typedef signed int		 int32;
typedef signed __int64	 int64;
typedef unsigned char	 uint8;
typedef unsigned short	 uint16;
typedef unsigned int	 uint32;
typedef unsigned __int64 uint64;
typedef char             s_char;
typedef const char* c_char;
typedef const wchar_t* c_char_w;

//#define z_ptr            nullptr
//#define ret              return 
//#define r_false          ret false
//#define r_true           ret true
//#define t64              this
//#define t_call           __thiscall
//#define f_call           __fastcall
#define dev_8(c)         c/8

typedef float f32;
typedef double f64;
#define zero_buffer ""
inline f32 f32_zero = 0.000f;
inline f32 m_pi_32 = 3.14159f;
inline f64 m_pi_64 = 3.14159265358979323846264;
ILINE f32 __fsel(const f32 _a, const f32 _b, const f32 _c) { return (_a < 0.0f) ? _c : _b; }
ILINE f64 __fsel(const f64 _a, const f64 _b, const f64 _c) { return (_a < 0.0f) ? _c : _b; }
ILINE f32 __fself(const f32 _a, const f32 _b, const f32 _c) { return (_a < 0.0f) ? _c : _b; }
ILINE f32 __fsels(const f32 _a, const f32 _b, const f32 _c) { return (_a < 0.0f) ? _c : _b; }
ILINE f32 __fres(const f32 _a) { return 1.f / _a; }

#define CanMove_offset 0x186290 // either can't move or is spectat: pseudo first func


#define pRender_offset  0x283B920 // 48 8B 01 FF 90 ? ? ? ? 48 8B 0B 4C 8D 45 17
#define pEntity_offset  0x283B8D0 // 48 8B 0D ? ? ? ? 48 8B 11 4C 8B 82 ? ? ? ? 48 8D 15 ? ? ? ? 
#define pGameFramework_offset  0x283B8C0// 48 8B 0D ? ? ? ? 48 8B 01 FF 90 ? ? ? ? 48 8B 54 24 ? 4C 8D 0D ? ? ? ? 
#define pAISystem 0x283B8F8 // sv_AISystem if ( qword_14283B8F8 ){ if (byte_14283BA49)

ILINE int32                  int_round(f32 f) { return f < 0.f ? int32(f - 0.5f) : int32(f + 0.5f); }
typedef __int64 EntityId;

class IEntity;
class IInventory;
class IEntityClass;
class IItem;
class IActor;
class IWeapon;
class IPhisicalEntity;
struct IEntityIt;
struct KillParams;
class iItemSys {
public:
	IItem* GetItem(EntityId id) {
		return CallVFunction<IItem*(__thiscall*)(void*, EntityId)>(this, 21)(this, id);
	}
};

struct pe_params
{
	int type;
};
struct pe_player_dynamics : pe_params
{

	float            kInertia;
	float            kInertiaAccel;
	float            kAirControl;
	float            kAirResistance;
	Vector3          gravity;
	float            nodSpeed;
	int              bSwimming;
	float            mass;
	int              surface_idx;
	float            minSlideAngle;
	float            maxClimbAngle;
	float            maxJumpAngle;
	float            minFallAngle;
	float            maxVelGround;                        //!< player cannot stand of surfaces that are moving faster than this
	float            timeImpulseRecover;                  //!< forcefully turns on inertia for that duration after receiving an impulse
	int              collTypes;                           //!< entity types to check collisions against
	void*			 pLivingEntToIgnore;                  //!< ignore collisions with this *living entity* (doesn't work with other entity types)
	int              bNetwork;                            //!< uses extended history information (obsolete)
	int              bActive;                             //!< 0 disables all simulation for the character, apart from moving along the requested velocity
	int              iRequestedTime;                      //!< requests that the player rolls back to that time and re-executes pending actions during the next step
	int              bReleaseGroundColliderWhenNotActive; //!< when not 0, if the living entity is not active, the ground collider, if any, will be explicitly released during the simulation step.
};

class IPhysicalEntity {
public:
	void SetParams(pe_player_dynamics* pd) {
		CallVFunction<void* (__thiscall*)(void*, pe_player_dynamics*)>(this, 86)(this, pd);
	};
	pe_player_dynamics* GetParams() {
		return CallVFunction<pe_player_dynamics * (__thiscall*)(void*)>(this, 86)(this);
	};
};

class IActorIterator
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual IActor* Next();
	virtual void IncreaseIndex();
	virtual int Count();

};//Size=0x0004

class IActorSystem
{
public:
	IActor* GetActor(EntityId id)
	{
		typedef IActor* (__thiscall* OriginalFunc)(void* self, EntityId id);
		return CallVFunction<OriginalFunc>(this, 3)(this, id);
	}
	int GetActorCount()
	{
		typedef int(__thiscall* OriginalFunc)(void* self);
		return CallVFunction<OriginalFunc>(this, 6)(this);
	}
	void create_actor_interator(IActorIterator** ptr) {
		CallVFunction<void(__thiscall*)(void*, IActorIterator**)>(this, 7)(this, ptr);
	}
};


class CGameRulesMPDamageHandling {
public:
	static CGameRulesMPDamageHandling* GetInstance() {
		typedef CGameRulesMPDamageHandling* (__fastcall* getInstanceF)();
		getInstanceF func = (getInstanceF)((uintptr_t)GetModuleHandle("Game.dll") + (uintptr_t)0x26869); //E8 ? ? ? ? 48 8B C8 4C 8B F0 
		return func();
	}
};

class CFunctionHandler {
public:
	union {
		DEFINE_MEMBER_0(void** VTable);
	};

	const char* GetFuncName()
	{
		return CallVFunction<const char* (__fastcall*)(CFunctionHandler*)>(this, 4)(this);
	}
};

class IFunctionHandler {
public:
	union {
		DEFINE_MEMBER_0(void** VTable);
	};

	const char* GetFuncName()
	{
		return CallVFunction<const char* (__fastcall*)(IFunctionHandler*)>(this, 4)(this);
	}
};

class IConsoleVar
{
public:
	char* str_desciption; //0x0010 
	union {
		DEFINE_MEMBER_0(void* VFTable);
		DEFINE_MEMBER_N(char* StrName, 0x8);
		DEFINE_MEMBER_N(char* StrDescription, 0x10);

	};

	int64& Flags()
	{
		return *reinterpret_cast<int64*>(uintptr_t(this) + 0x18);
	}
	/*int get_i_val()
	{
		return f_virtual<int(__fastcall*)(PVOID)>(this, virtual_console_var::f_get_i_val)(this);
	}

	float get_f_val()
	{
		return f_virtual<float(__fastcall*)(PVOID)>(this, virtual_console_var::f_get_f_val)(this);
	}

	const char* get_string()
	{
		return f_virtual<const char* (__fastcall*)(PVOID)>(this, virtual_console_var::f_get_string)(this);
	}

	void set(const float f)
	{
		return f_virtual<void(__fastcall*)(PVOID, const float)>(this, virtual_console_var::f_set_f)(this, f);
	}

	void set(const int i)
	{
		return f_virtual<void(__fastcall*)(PVOID, const int)>(this, virtual_console_var::f_set_i)(this, i);
	}

	void set(const char* s)
	{
		return f_virtual<void(__fastcall*)(PVOID, const char*)>(this, virtual_console_var::f_set_c)(this, s);
	}

	template<typename type>
	type get_val()
	{
		return **(type**)(this + 0x48);
	}

	template<typename type>
	void set_val(type value)
	{
		**(type**)(this + 0x48) = value;
	}

	void* value_ptr()
	{
		return *(void**)(this + 0x48);
	}

	e_c_var_type get_type()
	{
		return f_virtual<e_c_var_type(__fastcall*)(void*)>(this, virtual_console_var::f_get_type)(this);
	}*/
	char* cmdd; //0x0008
	char* descp; //0x0010
	char pad_0018[40]; //0x0018
};
enum ECVarType : int
{
	Invalid = 0,
	Int = 1,
	Float = 2,
	String = 3,
	Int64 = 4
};

enum EVarFlags : uint32_t
{
	VF_NULL = 0x00000000,      //!< Just to have one recognizable spot where the flags are located in the Register call.
	VF_CHEAT = 0x00000002,      //!< Stays in the default state when cheats are disabled.
	VF_DEV_ONLY = 0x00000004,      //!< Cvar is only registered with the console in non release builds.
	VF_DEDI_ONLY = 0x00000008,      //!< Cvar is only registered with the console in non release or dedicated server builds.
	VF_NET_SYNCED = 0x00000080,      //!< Synchronised between server and client(s); server is authoritative.
	VF_DUMPTODISK = 0x00000100,
	VF_READONLY = 0x00000800,      //!< Can not be changed by the user.
	VF_REQUIRE_LEVEL_RELOAD = 0x00001000,
	VF_REQUIRE_APP_RESTART = 0x00002000,
	VF_WARNING_NOTUSED = 0x00004000,      //!< Shows warning that this var was not used in config file.
	VF_COPYNAME = 0x00008000,      //!< (Deprecated) Otherwise the const char * to the name will be stored without copying the memory.
	VF_MODIFIED = 0x00010000,      //!< Set when variable value modified.
	VF_WASINCONFIG = 0x00020000,      //!< Set when variable was present in config file.
	VF_BITFIELD = 0x00040000,      //!< Allow bitfield setting syntax.
	VF_RESTRICTEDMODE = 0x00080000,      //!< Is visible and usable in restricted (normal user) console mode.
	VF_INVISIBLE = 0x00100000,      //!< Invisible to the user in console.
	VF_ALWAYSONCHANGE = 0x00200000,      //!< Always accept variable value and call on change callback even if variable value didnt change.
	VF_BLOCKFRAME = 0x00400000,      //!< Blocks the execution of console commands for one frame.
	VF_CONST_CVAR = 0x00800000,      //!< Set if it is a const cvar not to be set inside cfg-files.
	VF_CHEAT_ALWAYS_CHECK = 0x01000000,      //!< This variable is critical to check in every hash, since it's extremely vulnerable.
	VF_CHEAT_NOCHECK = 0x02000000,      //!< This variable is set as VF_CHEAT but doesn't have to be checked/hashed since it's harmless to hack.
	VF_SYSSPEC_OVERWRITE = 0x04000000,      //!< This variable is specified by system.cfg with the intention to overwrite all subsequent settings.
	VF_CVARGRP_IGNOREINREALVAL = 0x08000000,      //!< This variable will be ignored when cvar group's real val is checked (Needed for cvars which are in a group but change in various situations).
	VF_LIVE_CREATE_SYNCED = 0x10000000,      //!< This variable will be synced with LiveCreate clients.
	VF_RENDERER_CVAR = 0x20000000,      //!< The update of this variable will be done in render thread.
	VF_DEPRECATED = 0x40000000,      //!< Deprecated cvars use default values which cannot be modified outside the code.
	VF_EXPERIMENTAL = 0x80000000,      //!< This variable is used by WIP or experimental feature.
};


class ICVar
{
public:
	char* cmdd; //0x0008
	char* descp; //0x0010
	char pad_0018[40]; //0x0018
	enum EConsoleLogMode
	{
		eCLM_Off,               //!< Off.
		eCLM_ConsoleAndFile,    //!< Normal info to console and file.
		eCLM_FileOnly,          //!< Normal info to file only.
		eCLM_FullInfo           //!< Full info to file only.
	};

	int64& flags()
	{
		return *reinterpret_cast<int64*>(uintptr_t(this) + 0x18);
	}

	//! \return Value of the variable as an integer.
	virtual int GetIVal() const = 0;

	//! \return The 64-bit integer value of the variable.
	virtual uint64_t GetI64Val() const = 0;

	//! \return The float value of the variable.
	virtual float GetFVal() const = 0;

	//! \note Don't store pointer as multiple calls to this function might return same memory ptr.
	//! \return The string value of the variable.
	virtual const char* GetString() const = 0;

	//! \note Don't store pointer as multiple calls to this function might return same memory ptr.
	//! \return The data probe string value of the variable.
	virtual const char* GetDataProbeString() const = 0;

	//! Set the string value of the variable.
	//! \param s String representation the value.
	virtual void Set(const char* s) = 0;

	//! Force to set the string value of the variable - can only be called from inside code.
	//! \param s String representation the value.
	virtual void ForceSet(const char* s) = 0;

	//! Set the float value of the variable.
	//! \param s Float representation the value.
	virtual void Set(float f) = 0;

	//! Set the int value of the variable.
	//! \param s integer representation the value.
	virtual void Set(int i) = 0;

	//! Set the int64 value of the variable.
	//! \param s integer representation the value.
	virtual void Set(uint64_t i) = 0;

	//! Sets the value of the variable regardless of type
	//! \param s String representation of the value.
	virtual void SetFromString(const char* szValue) = 0;

	//! Clear the specified bits in the flag field.
	virtual void ClearFlags(int flags) = 0;

	//! Return the variable's flags.
	//! \return the variable's flags.
	virtual int GetFlags() const = 0;

	//! Set the variable's flags.
	virtual int SetFlags(int flags) = 0;

	//! \return the primary variable's type, e.g. ECVarType::Int, ECVarType::Float, ECVarType::String.
	virtual ECVarType GetType() const = 0;

	//! \return The variable's name.
	virtual const char* GetName() const = 0;

	//! \return The variable's help text, can be NULL if no help is available.
	virtual const char* GetHelp() const = 0;

	//! \return true if the variable may be modified in config files.
	virtual bool  IsConstCVar() const = 0;

	//! Adds a new on change callback function to the cvar.
	//! \return an ID associated with the function that is never invalidated
	virtual uint64_t AddOnChange(void* callback) = 0;

	//! Returns The number of registered on change functors.
	virtual uint64_t GetNumberOfOnChangeFunctors() const = 0;

	//! Returns the on change functor from id
	virtual void* GetOnChangeFunctor(uint64_t id) const = 0;

	//! Removes an on change functor.
	//! \return true if removal was successful.
	virtual bool RemoveOnChangeFunctor(const uint64_t id) = 0;

	virtual void GetMemoryUsage(class ICrySizer* pSizer) const = 0;

	//! Only useful for CVarGroups, other types return GetIVal().
	//! CVarGroups set multiple other CVars and this function returns
	//! the integer value the CVarGroup should have, when looking at the controlled cvars.
	//! \return Value that would represent the state, -1 if the state cannot be found
	virtual int GetRealIVal() const = 0;

	//! Log difference between expected state and real state. Only useful for CVarGroups.
	virtual void DebugLog(const int iExpectedValue, const EConsoleLogMode mode) const {}
	// </interfuscator:shuffle>

#if defined(DEDICATED_SERVER)
	//! Set the data probe string value of the variable.
	virtual void SetDataProbeString(const char* pDataProbeString) = 0;
#endif

	//! Set the minimum value that is allowed for this CVar.
	virtual void SetMinValue(int min) = 0;
	virtual void SetMinValue(uint64_t min) = 0;
	virtual void SetMinValue(float min) = 0;

	//! Set the maximum value that is allowed for this CVar.
	virtual void SetMaxValue(int max) = 0;
	virtual void SetMaxValue(uint64_t max) = 0;
	virtual void SetMaxValue(float max) = 0;

	//! Set the allowed values for this CVar
	virtual void SetAllowedValues(std::initializer_list<int> values) = 0;
	virtual void SetAllowedValues(std::initializer_list<uint64_t> values) = 0;
	virtual void SetAllowedValues(std::initializer_list<float> values) = 0;
	virtual void SetAllowedValues(std::initializer_list<std::string> values) = 0;

	//! Indicates whether the console owns the CVar and should delete it
	virtual bool IsOwnedByConsole() const = 0;

protected:
	friend class CXConsole;
	// <interfuscator:shuffle>
	virtual ~ICVar() {}
};

enum e_srwi_flags
{
	e_melee = 0x307,
	e_ammo_flags = 0x31F,
	e_ammo_wall_shot = 0x10,
	e_ammo_wall_shot_f = 0x75,
	e_ammo_wall_shot_e = 0x7E,
	e_ammo_wall_shot_o = 0x14,
	e_actors_flags = 0x100 | 1
};
struct EventPhysRWIResult;
struct SCollisionClass
{
	uint32 type;     //!< Collision_class flags to identify the entity.
	uint32 ignore;   //!< Another entity will be ignored if *any* of these bits are set in its type.

	SCollisionClass() {}

	SCollisionClass(uint32 t, uint32 i)
	{
		type = t;
		ignore = i;
	}
};
struct ray_hit
{
	float            dist;
	IPhysicalEntity* pCollider;
	int              ipart;
	int              partid;
	short            surface_idx;
	short            idmatOrg; 
	int              foreignIdx;
	int              iNode; 
	Vector3             pt;
	Vector3             n;        
	int              bTerrain; 
	int              iPrim;    
	ray_hit* next;     
};
struct ray_hit_cached   
{
	ray_hit_cached() { pCollider = 0; ipart = 0; }
	ray_hit_cached(const ray_hit& hit) { pCollider = hit.pCollider; ipart = hit.ipart; iNode = hit.iNode; }
	ray_hit_cached& operator=(const ray_hit& hit) { pCollider = hit.pCollider; ipart = hit.ipart; iNode = hit.iNode; return *this; }

	IPhysicalEntity* pCollider;
	int              ipart;
	int              iNode;
};

struct SRWIParams {
public:
	void* pForeignData;
	int               iForeignData;
	int               (*OnEvent)(const EventPhysRWIResult*);
	Vector3              org;
	Vector3              dir;
	int               objtypes;
	unsigned int      flags;
	ray_hit* hits;
	int               nMaxHits;
	ray_hit_cached* phitLast;
	int               nSkipEnts;
	IPhysicalEntity** pSkipEnts;
	SCollisionClass   collclass;
	IPhysicalEntity** pPortals;	   
	int               nMaxPortals; 
};





class IConsole {
public:
	void ExecuteString(const char* command, const bool bSilentMode = false, const bool bDeferExecution = false)
	{
		return CallVFunction<void(__fastcall*)(PVOID, const char*, const bool, const bool)>(this, 25)(this, command, bSilentMode, bDeferExecution);
	}


	IConsoleVar* GetCVar(const char* name) {
		auto var = CallVFunction<IConsoleVar * (__fastcall*)(PVOID, const char*)>(this, 15)(this, name);
		if (var)
			var->Flags() = 0;
		return var;
		//return CallVFunction<CGameRulesMPDamageHandling * (__thiscall*)(void*, const char*, bool)>(this, 8)(this, "MPDamageHandling", false);
	}
	ICVar* GetVar(const char* name) {
		ICVar* cvar = CallVFunction<ICVar * (__thiscall*)(void*, const char*)>(this, 15)(this, name);
		if (cvar)
			cvar->flags() = VF_NULL;
		return cvar;
	}

};

class IScriptSystem {
public:

};

class SystemEnvironment {

};

class IGameRules {
public:

};

class CGamesRulesModulesManager {
public:
	static CGamesRulesModulesManager* GetInstance() {
		typedef CGamesRulesModulesManager* (__fastcall* getInstanceF)(bool create);
		getInstanceF func = (getInstanceF)((uintptr_t)GetModuleHandle("Game.dll") + (uintptr_t)0x546B); //E8 ? ? ? ? 48 8B C8 4C 8B F0 
		return func(true);
	}

	template<typename T>
	T* GetRules(int i) {
		return CallVFunction<CGameRulesMPDamageHandling * (__thiscall*)(void*, int)>(this, 18)(this, i);
	}

	CGameRulesMPDamageHandling* GetDamageHandlingClass() {
		return CallVFunction<CGameRulesMPDamageHandling * (__thiscall*)(void*, const char*, bool)>(this, 7)(this, "MPDamageHandling", false);
	}
};

class IGameFramework {
public:
	iItemSys* GetItemSysytem() {
		return CallVFunction<iItemSys * (__thiscall*)(void*)>(this, 27)(this);
	}
	IActor* get_client_actor() {
		return CallVFunction<IActor * (__thiscall*)(void*)>(this, 64)(this);
	}
	IEntity* GetClientEntity() {
		return CallVFunction<IEntity * (__thiscall*)(void*)>(this, 69)(this);
	}
	IActorSystem* GetActorSystem() {
		return CallVFunction<IActorSystem * (__thiscall*)(void*)>(this, 26)(this);
	}
	IGameRules* GetGameRules() {
		return CallVFunction<IGameRules * (__thiscall*)(void*)>(this, 33)(this);
	}
};

class ISkeletonPose {
public:
	QuatT& GetAbsJointByID(__int64 id) {
		typedef QuatT& (__thiscall* OriginalFunc)(void* self, __int64);
		return CallVFunction<OriginalFunc>(this, 24)(this, id);
	}
};
class IDefaultSkeleton {
public:
	__int64 GetJointIDByName(const char* name) {
		typedef __int64(__thiscall* get_join_)(void*, const char*);
		return CallVFunction<get_join_>(this, 9)(this, name);
	}
	QuatT& GetDefaultAbsJointByID(__int64 nJointIdx) {
		typedef QuatT& (__thiscall* get_abs_)(void*, __int64);
		return CallVFunction<get_abs_>(this, 11)(this, nJointIdx);
	}
};
class ICharacterInstance {
public:
	ISkeletonPose* GetISkeletonPose() {
		typedef ISkeletonPose* (__thiscall* OriginalFunc)(void* self);
		return CallVFunction<OriginalFunc>(this, 17)(this);
	}
	IDefaultSkeleton* GetIDefaultSkeleton() {
		typedef IDefaultSkeleton* (__thiscall* get_default_)(void*);
		return CallVFunction<get_default_>(this, 21)(this);
	}
};

class IRender {
public:

	bool ProjectToScreen(float ptx, float pty, float ptz, float* sx, float* sy, float* sz)
	{
		static DWORD64 game_base = (DWORD64)(GetModuleHandleA(0));
		typedef bool(__thiscall* oFunc)(void*, float, float, float, float*, float*, float*);
		bool ret = CallVFunction< oFunc >(this, 71)(this, ptx, pty, ptz, sx, sy, sz);
		*sx *= ((float)Render::RenderWidth / 100.0f);
		*sy *= ((float)Render::RenderHeight / 100.0f);
		*sz *= 1.0f;

		return (*sz < 1.0f);
	}

	Vector3 ProjectToScreen(Vector3 in) {
		Vector3 out;
		this->ProjectToScreen(in, &out);
		return out;
	}

	bool ProjectToScreen(Vector3 in, Vector3* out) {
		float x, y, z;
		if (!ProjectToScreen(in.x, in.y, in.z, &x, &y, &z))
			return false;
		out->x = x;
		out->y = y;
		out->z = z;
		return true;
	}

	int window_width() {
		return *(int*)(uintptr_t(this) + 0xAC30);
	}

	int window_height() {
		return *(int*)(uintptr_t(this) + 0xAC34);
	}

	int render_width() {
		return *(int*)(uintptr_t(this) + 0xA9F0);
	}

	int render_height() {
		return *(int*)(uintptr_t(this) + 0xA9F4);
	}

	bool is_full_screen() {
		return *(bool*)(uintptr_t(this) + 0xB5A8);
	}

	char* title_name() {
		return (char*)(uintptr_t(this) + 0xC8E1);
	}

	HANDLE window_handle() {
		return *(HANDLE*)(uintptr_t(this) + 0xC938);
	}
};
enum ERenderNodeFlags : uint64
{
	ERF_GOOD_OCCLUDER = BIT64(0),
	ERF_PROCEDURAL = BIT64(1),
	ERF_CLONE_SOURCE = BIT64(2), //!< set if this object was cloned from another one
	ERF_CASTSHADOWMAPS = BIT64(3), //!< if you ever set this flag, be sure also to set ERF_HAS_CASTSHADOWMAPS
	ERF_RENDER_ALWAYS = BIT64(4),
	ERF_DYNAMIC_DISTANCESHADOWS = BIT64(5),
	ERF_HIDABLE = BIT64(6),
	ERF_HIDABLE_SECONDARY = BIT64(7),
	ERF_HIDDEN = BIT64(8),
	ERF_SELECTED = BIT64(9),
	ERF_GI_MODE_BIT0 = BIT64(10), //!< Bit0 of GI mode.
	ERF_OUTDOORONLY = BIT64(11),
	ERF_NODYNWATER = BIT64(12),
	ERF_EXCLUDE_FROM_TRIANGULATION = BIT64(13),
	ERF_REGISTER_BY_BBOX = BIT64(14),
	ERF_PICKABLE = BIT64(15),
	ERF_GI_MODE_BIT1 = BIT64(16), //!< Bit1 of GI mode.
	ERF_NO_PHYSICS = BIT64(17),
	ERF_NO_DECALNODE_DECALS = BIT64(18),
	ERF_REGISTER_BY_POSITION = BIT64(19),
	ERF_STATIC_INSTANCING = BIT64(20),
	ERF_RECVWIND = BIT64(21),
	ERF_COLLISION_PROXY = BIT64(22), //!< Collision proxy is a special object that is only visible in editor and used for physical collisions with player and vehicles.
	ERF_GI_MODE_BIT2 = BIT64(23), //!< Bit2 of GI mode.
	ERF_SPEC_BIT0 = BIT64(24), //!< Bit0 of min config specification.
	ERF_SPEC_BIT1 = BIT64(25), //!< Bit1 of min config specification.
	ERF_SPEC_BIT2 = BIT64(26), //!< Bit2 of min config specification.
	ERF_RAYCAST_PROXY = BIT64(27), //!< raycast proxy is only used for raycasting
	ERF_HUD = BIT64(28), //!< Hud object that can avoid some visibility tests
	ERF_RAIN_OCCLUDER = BIT64(29), //!< Is used for rain occlusion map
	ERF_HAS_CASTSHADOWMAPS = BIT64(30), //!< at one point had ERF_CASTSHADOWMAPS set
	ERF_ACTIVE_LAYER = BIT64(31), //!< the node is on a currently active layer

	ERF_ENABLE_ENTITY_RENDER_CALLBACK = BIT64(32),  //!< Enables render nodes to send a special render callback to their entity owner

	ERF_CUSTOM_VIEW_DIST_RATIO = BIT64(33), //!< Override normal view dist ratio for this node with the one from the cvar e_ViewDistRatioCustom (AI/Vehicles use it)
	ERF_FORCE_POST_3D_RENDER = BIT64(34), //!< Enables this node to be rendered in the special post 3d render pass
	ERF_DISABLE_MOTION_BLUR = BIT64(35), //!< Disable motion blur effect for this render node
	ERF_SHADOW_DISSOLVE = BIT64(36), //!< Clocking effect require shadow to also dissolve to simulate disappearance of the object
	ERF_HUD_REQUIRE_DEPTHTEST = BIT64(37), //!< If 3D HUD Object requires to be rendered at correct depth (i.e. behind weapon)

	ERF_MOVES_EVERY_FRAME = BIT64(38), //!< Set on Render Nodes that are highly dynamic, for optimization reasons
	ERF_NO_3DENGINE_REGISTRATION = BIT64(39), //!< Prevents render nodes from being registered in the 3DEngine octree (currently only supported by CBrush and CCharacterRenderNode)

	// Special additional flags that are set on CRenderObject flags
	ERF_FOB_RENDER_AFTER_POSTPROCESSING = BIT64(40), //!< Set FOB_RENDER_AFTER_POSTPROCESSING on the CRenderObject flags
	ERF_FOB_NEAREST = BIT64(41), //!< Set FOB_NEAREST on the CRenderObject flags
	ERF_PENDING_DELETE = BIT64(42),
	ERF_FOB_ALLOW_TERRAIN_LAYER_BLEND = BIT64(43), //!< Set FOB_ALLOW_TERRAIN_LAYER_BLEND on the the CRenderObject flags
	ERF_FOB_ALLOW_DECAL_BLEND = BIT64(44), //!< Set FOB_ALLOW_DECAL_BLEND on the the CRenderObject flags
	ERF_HIDDEN_FROM_RECURSION = BIT64(45), //!< Don't render object in recursive passes (currently only supported by CBrush and CCharacterRenderNode)
	ERF_HIDDEN_FROM_CAMERA = BIT64(46), //!< Don't render object in camera passes (currently only supported by CBrush and CCharacterRenderNode)
};

class IRenderNode {
public:
	void SetSiluettes(uint32 siluetts) {
		*(uint32*)((uintptr_t)this + 0x3C) = siluetts;
	}
	void SetRenderparams(uint64 flags) {
		*(uint64*)((uintptr_t)this + 0x28) = flags;
	}
	uint32 GetSiluette() {
		return *(uint32*)((uintptr_t)this + 0x3C);
	}
	uint64 GetRenderParams() {
		return *(uint64*)((uintptr_t)this + 0x28);
	}
};
class IPhysicalWorld {
public:
	union {

	};
	int RayWorldIntersection(SRWIParams& srwi, const char* p_name_tag, int32 i) {
		return CallVFunction<int(__thiscall*)(void*, SRWIParams&, const char*, int32)>(this, 11)(this, srwi, p_name_tag, i);
	}
	

};

enum ObjectiveType {


};
class IEntity
{
public:
	union {
		DEFINE_MEMBER_N(char* Name, 0x10);
		DEFINE_MEMBER_N(Vector3 Position, 0xDC);
		DEFINE_MEMBER_N(Quat Rotation, 0xD0);
		DEFINE_MEMBER_N(Matrix34 m_worldTM, 0x90);
	};

	
	int64 GetTeam();

	bool IsInfected() {
		return this->GetTeam() == 2;
	}
	IPhysicalEntity* GetPhisicalEntity() {
		return CallVFunction<IPhysicalEntity * (__thiscall*)(void*)>(this, 86)(this);
	}
	ICharacterInstance* get_character(DWORD64 id) { // 48 89 5C 24 ? 56 48 81 EC ? ? ? ? 48 8B DA E8 ? ? ? ? 48 8B F0  //CScriptObjectWeapon::GetBonePos
		typedef ICharacterInstance* (__thiscall* OriginalFunc)(void* self, DWORD64);
		return CallVFunction<OriginalFunc>(this, 122)(this, id); // 48 89 5C 24 ? 56 48 81 EC ? ? ? ? 48 8B DA E8 ? ? ? ? 48 8B F0
	}

	IActor* GetActor();

	std::string GetClass() {
		uintptr_t entityInfo = *(uintptr_t*)((uintptr_t)this + 0x18);
		auto entityPtr = *(char**)(entityInfo + 0x10);
		return std::string(entityPtr);
	}
	
	//Matrix34& get_world_tm() {
	//	typedef Matrix34& (__thiscall* OriginalFunc)(void* self);
	//	return CallVFunction<OriginalFunc>(this, 29)(this);
	//}
	//void GetWorldBounds(AABB* aabb) {
	//	CallVFunction<void(__thiscall*)(void*, AABB*)>(this, 31)(this, aabb);
	//}
	//void get_local_bounds(AABB* aabb) {
	//	CallVFunction<void(__thiscall*)(void*, AABB*)>(this, 32)(this, aabb);
	//}
	IEntity* get_entity_render() {
		return CallVFunction<IEntity* (__thiscall*)(void*)>(this, 40)(this);
	}

	const char* get_name() {
		return CallVFunction<const char* (__thiscall*)(void*)>(this, 14)(this);
	}

	void set_name(const char* name) {
		CallVFunction<void(__thiscall*)(void*, const char*)>(this, 13)(this, name);
	}

	void set_invisible(bool b_invisible) {
		CallVFunction<void(__thiscall*)(void*, bool)>(this, 56)(this, b_invisible);
	}

	bool is_invisible() {
		return CallVFunction<bool(__thiscall*)(void*)>(this, 57)(this);
	}
	
	
	EntityId GetId() {
		//0xFFFFFFFFFFFFFFFF
		auto func = CallVFunction<EntityId(__thiscall*)(void*)>(this, 1);
		if ((unsigned long long)func == 0xFFFFFFFFFFFFFFFF || func == 0 || (unsigned long long)func > 0x0000FFFFFFFFFFFF)
			return 0;
		return func(this);
	}
	IEntityClass* get_class() {
		return CallVFunction<IEntityClass * (__thiscall*)(void*)>(this, 3)(this);
	}

	void SetPosition(Vector3 vPos) {
		int check = 0;
		CallVFunction<IEntityClass* (__thiscall*)(void*, Vector3, int* unkwn)>(this, 37)(this, vPos, &check);
	}

	Ang3 get_angle() {
		return Ang3(quat_to_matrix33(this->Rotation));
	}

	Vector3 getBonePosition(__int64 id) {
		ICharacterInstance* pCharacterInstance = this->get_character(0);
		if (pCharacterInstance != 0) {
			ISkeletonPose* pSkeletonPose = pCharacterInstance->GetISkeletonPose();
			if (pSkeletonPose != 0) {
				QuatT bitch = pSkeletonPose->GetAbsJointByID(id);
				Matrix34 World = this->m_worldTM;
				Matrix34 SkeletonAbs = Matrix34(bitch);
				return (World * SkeletonAbs).GetTranslation();
			}
		}
		return Vector3(0, 0, 0);
	}

	Vector3 getBonePosition(const char* name) {
		ICharacterInstance* Character = this->get_character(0);
		if (!Character)
			return Vector3(0, 0, 0);
		IDefaultSkeleton* DefaultSkeleton = Character->GetIDefaultSkeleton();
		if (!DefaultSkeleton)
			return Vector3(0, 0, 0);
		__int64 id = DefaultSkeleton->GetJointIDByName(name);

		return getBonePosition(id);
	}

	/*bool IsAlive(IGameFramework* pGameFramework) {
		IActorSystem* sys = pGameFramework->GetActorSystem();
		IActor* actor = sys->GetActor(this->get_id());

		if (!actor || actor->Health <= 0)
			return false;
		return true;
	}*/


	void set_position(Vector3 pos);
	//char pad_0x0000[0x10]; //0x0000
	//char* Name; //0x00010
	//char pad_0x0010[0x30]; //0x0010
	//Vector3 m_position; //0x0040 
	////Quat m_rotation; //0x004C 
	//Vector3 m_scale; //0x005C 
	; //0x0068 

}; //Size=0x004C

class IEntityIt
{
public:
	// <interfuscator:shuffle>
	virtual ~IEntityIt() {}

	virtual void AddRef() = 0;

	//! Deletes this iterator and frees any memory it might have allocated.
	virtual void Release() = 0;

	//! Checks whether current iterator position is the end position.
	//! \return true if iterator at end position.
	virtual bool IsEnd() = 0;

	//! Retrieves next entity.
	//! \return Pointer to the entity that the iterator points to before it goes to the next.
	virtual IEntity* Next() = 0;

	//! Retrieves current entity.
	//! \return Entity that the iterator points to.
	virtual IEntity* This() = 0;

	//! Positions the iterator at the beginning of the entity list.
	virtual void MoveFirst() = 0;
	// </interfuscator:shuffle>
};

class IEntitySystem {
public:
	//IEntityClassRegistry* GetClassRegistry() {
	//	return CallVFunction< IEntityClassRegistry * (__thiscall*)(void*)>(this, 8)(this);
	//}

	IEntityIt* GetEntityNum() {
		return CallVFunction<IEntityIt * (__thiscall*)(void*)>(this, 16)(this);
	}

	IEntityIt* GetEntityIterator() {
		uintptr_t outAddr = NULL;
		return CallVFunction<IEntityIt * (__thiscall*)(void*, void*)>(this, 17)(this, &outAddr);
	}

	std::vector<IEntity*> GetPlayers() {
		std::vector<IEntity*> rez;
		IEntityIt* it = *(IEntityIt**)this->GetEntityIterator();
		int i = 0;
		if (it)
		{
			for (; IEntity * entity = it->Next();) {
				if (!entity)
					continue;

				std::string entityClass = entity->GetClass();

				if (entityClass == "Player")
					rez.push_back(entity);
			}
		}

		return rez;
	}

	std::vector<IEntity*> GetAll(std::string className = "") {
		std::vector<IEntity*> rez;
		IEntityIt* it = *(IEntityIt**)this->GetEntityIterator();
		int i = 0;
		if (it)
		{
			for (; IEntity * entity = it->Next();) {
				if (!entity)
					continue;

				if (className != "") {
					auto entityClass = entity->GetClass();
					if (entityClass != className)
						continue;
				}
				rez.push_back(entity);
			}
		}

		return rez;
	}
};

class CPlayerInput {

};
class CEntity : public IEntity {
public:
	IRenderNode* GetRenderNode() {
		return CallVFunction < IRenderNode * (__thiscall*)(void*, int)>(this, 143)(this, -1);
	}
};
class SActorStats {

};
class SPlayerStats : public SActorStats
{

	

	float flashBangStunMult;
	float flashBangStunTimer;
	float flashBangStunLength;

	float zeroVelocityForTime;

	float inMovement;//for how long the player is moving


	float stuckTimeout;

	float partialCameraAnimFactor;
	float partialCameraAnimBlendRate;
	float partialCameraAnimTarget;

	// falling things
	float fallSpeed;
	float downwardsImpactVelocity;

	bool isThirdPerson;
	bool isInPickAndThrowMode;
	bool isScoped;
	bool bIsInSmoke;
	bool bIgnoreSprinting;
	bool bDisableTranslationPinning;

	enum EForceSTAP
	{
		eFS_None = 0,
		eFS_Off,
		eFS_On,
	};
	EForceSTAP forceSTAP;

	EntityId animationControlledID;

	//cheating stuff
#if !defined(_RELEASE) || defined(PERFORMANCE_BUILD)
	uint8 flyMode;//0 no fly, 1 fly mode, 2 fly mode + noclip
#endif
	uint8 cinematicFlags;
	uint8 isAnimatedSlave;	// Don't serialize. Local.

	uint64 followCharacterHead;

	EntityId pickAndThrowEntity; // entity that is being hold in PickAndThrowMode (0 when is not in pickandthrow mode )
	EntityId prevPickAndThrowEntity; // Last entity that was being held in PickAndThrowMode
	uint64 spectatorInfo;

	EntityId recentKiller;
	EntityId lastAttacker;
	int killedByDamageType;

	float	fInSmokeTime;

};


class IActor {
public:
	union {
		DEFINE_MEMBER_N(float Health, 0x88);
		DEFINE_MEMBER_N(IEntity* entity, 0x0010);
		DEFINE_MEMBER_N(int64 team_id, 0x4D8);
		DEFINE_MEMBER_N(CPlayerInput* playerInput, 0x1228);
	};

	char _0x0004[4];
	IEntity* LinkedEntity; //0x0008 
	DWORD GameObject; //0x000C 
	DWORD EntityID; //0x0010 
	IInventory* get_inventory() {
		return CallVFunction< IInventory * (__thiscall*)(void*)>(this, 68)(this);
	}
	IItem* GetCurrentItem(bool includeVehicle = false) {
		if (!this)
			return nullptr;
		return CallVFunction <IItem * (__thiscall*)(void*, bool)>(this, 71)(this, includeVehicle);
	}
	bool is_player() {
		return CallVFunction<bool(__thiscall*)(void*)>(this, 81)(this);
	}
	void toggle_thirdperson() {
		return CallVFunction<void(__thiscall*)(void*)>(this, 75)(this);
	}
	bool is_thirdperson() {
		return CallVFunction<bool(__thiscall*)(void*)>(this, 74)(this);
	}

	bool IsFallen()
	{
		return CallVFunction<int(__thiscall*)(void*)>(this, 46)(this);
	}

	bool IsDead()
	{
		return CallVFunction<bool(__thiscall*)(void*)>(this, 48)(this);
	}

	void simle_net_kill() {
		return CallVFunction<void(__thiscall*)(void*)>(this, 180)(this);
	}
	void NetKill(KillParams* param) {
		CallVFunction<void(__thiscall*)(void*, KillParams*)>(this, 124)(this, param);
	}
	

	std::string GetCharacterName() {
		if (!((char*)((uintptr_t)this + 0xBF8)))
			return std::string("");
		std::string str = std::string(*(char**)((uintptr_t)this + 0xBF8));

		if (str.size() > 0) {
			auto exploded = explode(str, '/');

			if (exploded.size() > 2) {
				return exploded[2];
			}
			else {
				return std::string("");
			}
		}
		else
			return std::string("");
	}
};
class CActor : public IActor {
public:
	float GetHealth() {
		return CallVFunction<float(__thiscall*)(void*)>(this, 40)(this);
	}
};
class CPlayer : public IActor {
	SPlayerStats* GetPlayerStats() {
		return CallVFunction<SPlayerStats*(__thiscall*)(void*)>(this, 159)(this);
	}
};


enum type_zero { _zero };
enum type_min { v_min };
enum type_max { v_max };
enum type_identity { _identity };

typedef void* win_hwnd;
typedef void* win_hinstance;
typedef void* win_hdc;
typedef void* win_hglrc;

struct s_spread_mod_params
{
	f32 min_mod;
	f32 max_mod;
	f32 attack_mod;
	f32 decay_mod;
	f32 end_decay_mod;
	f32 speed_m_mod;
	f32 speed_holdBreathActive_m_mod;
	f32 rotation_m_mod;
	f32 spread_crouch_m_mod;
	f32 spread_jump_m_mod;
	f32 spread_slide_m_mod;
	f32 spread_holdBreathActive_m_mod;
};

struct s_recoil_mod_params
{
	f32 max_recoil_mod;
	f32 attack_mod;
	f32 first_attack_mod;
	f32 decay_mod;
	f32 end_decay_mod;
	Vector2 max_mod;
	f32 impulse_mod;
	f32 recoil_crouch_m_mod;
	f32 recoil_jump_m_mod;
	f32 recoil_holdBreathActive_m_mod;
};

struct s_weapon_ammo
{
	IEntity* p_ammo_class;
	int32 count;
};

enum virtual_fire_mode : int32
{
	f_set_spread_param = 496 / 8,
	f_set_recoil_param = 512 / 8,
	f_start_fire_fm = 216 / 8,
	f_stop_fire_fm = 224 / 8,
	f_is_fire = 232 / 8,
	f_net_shoot = 296 / 8,
};

enum virtual_item : int32
{
	f_get_weapon = 720 / 8, // %s: Weapon not available (EntId %i)
};

class IItem
{
public:
	std::string GetName() {
		char* nameP = (char*)(*(uintptr_t*)(*(uintptr_t*)(this + 0x10) + 0x10));
		return std::string(nameP);
	}
	int GetOwner() {
		int id = CallVFunction<int(__thiscall*)(void*)>(this, 40)(this);
		
		return id;
	};

	IWeapon* GetWeapon()
	{
		return CallVFunction<IWeapon * (__fastcall*)(void*)>(this, virtual_item::f_get_weapon)(this);
	}

	IEntity* get_weapon_entity()
	{
		return *(IEntity**)(this + 0x10);
	}
};

struct IFireMode
{
	f32 __fastcall get_fire_rate()
	{
		return (f32) * (int16*)(*(uint64*)(*(uint64*)(this + 0x10) + 8) + 0x90);
	}

	void set_fire_rate(int16 r)
	{
		auto addr1 = *(uint64*)((uintptr_t)this + 0x10);
		if (!addr1)
			return;
		auto addr2 = *(uint64*)(addr1 + 8);
		auto addr3 = (int32*)((uintptr_t)((int16*)(addr2)) + 0x92);
		*addr3 = r;
		addr3 = (int32*)((uintptr_t)((int16*)(addr2)) + 0x96);
		*addr3 = r;
	}

	void set_spread_param(s_spread_mod_params* s_smp, f32 mod_multiplier)
	{
		CallVFunction<void(__fastcall*)(void*, s_spread_mod_params*, f32)>(this, virtual_fire_mode::f_set_spread_param)(this, s_smp, mod_multiplier);
	}

	void set_recoil_param(s_recoil_mod_params* s_rmp, f32 mod_multiplier)
	{
		CallVFunction<void(__fastcall*)(void*, s_recoil_mod_params*, f32)>(this, virtual_fire_mode::f_set_recoil_param)(this, s_rmp, mod_multiplier);
	}

	void start_fire()
	{
		CallVFunction<void(__fastcall*)(void*)>(this, virtual_fire_mode::f_start_fire_fm)(this);
	}

	void stop_fire()
	{
		CallVFunction<void(__fastcall*)(void*)>(this, virtual_fire_mode::f_stop_fire_fm)(this);
	}

	bool is_fire()
	{
		return CallVFunction<bool(__fastcall*)(void*)>(this, virtual_fire_mode::f_is_fire)(this);
	}

	void net_shoot(Vector3* bullshit, int bullshit2)
	{
		CallVFunction<void(__fastcall*)(void*, Vector3*, int)>(this, virtual_fire_mode::f_net_shoot)(this, bullshit, bullshit2);
	}

	char pad_0x0000[0x90]; //0x0000
	f32 N000000FA; //0x0090 
	char pad_0x0094[0x14]; //0x0094
	f32 N000000FD; //0x00A8 
	char pad_0x00AC[0x74]; //0x00AC
	f32 fl_min_spread; //0x0120 
	f32 fl_max_spread; //0x0124 
};

class IMeleeParam {
public:
	union {
		DEFINE_MEMBER_N(float Range, 0x08);
		DEFINE_MEMBER_N(float Delay, 0x28);
		DEFINE_MEMBER_N(float Duration, 0x30);
	};
};

class IMelee {
public:
	union {
		DEFINE_MEMBER_N(IMeleeParam* MeleeParam, 0x18);
	};
};

enum virtual_weapon : int32
{
	f_get_ammo_count = 200 / 8,
	f_set_ammo_count = 208 / 8,
	f_start_fire = 96 / 8, //%s: Weapon not available (EntId %i)
	f_stop_fire = 104 / 8,
};

class IWeapon
{
public:
	union {
		DEFINE_MEMBER_N(IMelee* Melee, 0x40);
	};

	int32 get_ammo_count(IEntity* type)
	{
		return CallVFunction<int32(__fastcall*)(void*, IEntity*)>(this, virtual_weapon::f_get_ammo_count)(this, type);
	}

	void set_ammo_count(IEntity* type, int32 count)
	{
		return CallVFunction<void(__fastcall*)(void*, IEntity*, int32)>(this, virtual_weapon::f_start_fire)(this, type, count);
	}

	void start_fire_to_vector()
	{
		return CallVFunction<void(__fastcall*)(void*)>(this, virtual_weapon::f_start_fire)(this);
	}

	void start_fire()
	{
		return CallVFunction<void(__fastcall*)(void*)>(this, virtual_weapon::f_start_fire)(this);
	}

	void stop_fire()
	{
		return CallVFunction<void(__fastcall*)(void*)>(this, virtual_weapon::f_stop_fire)(this);
	}

	char pad_0x0000[0x38]; //0x0000
	IFireMode* m_fm; //0x0038 
	char pad_0x0040[0xA0]; //0x0040
	s_weapon_ammo* m_ammo; //0x00E0 
	s_weapon_ammo* m_bonusammo; //0x00E8 
	unsigned char m_fire_alternation; //0x00F0 
	unsigned char m_restart_zoom; //0x00F1 
};
