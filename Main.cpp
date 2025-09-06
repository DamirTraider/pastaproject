#include "Main.h"
#include "Structs.h"
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <fstream>
#include <mutex>
#include "Globals.h"
#include "Hooks/ultimate_hooks.h"
#include <list>


using namespace std;

#define baseAddr ((uintptr_t)GetModuleHandle(NULL))
#define gameAddr ((uintptr_t)GetModuleHandle("Game.dll"))
#define GetAsyncKeyStateN(key) GetAsyncKeyState(key) & 0x8000

uintptr_t injectAddress = gameAddr + 0x518477;

//283B8D0

int AimFov = 150;
float AimSpeed = 2;
bool aimlock = false;
bool TpToBlood = false;
bool doLog = false;
bool menu1 = false;
bool hos = false;
bool knife = false;
bool arc = false;
bool mansion = false;
bool sawmill = false;
bool forest = false;
bool polet = false;
bool speed = false;
bool letal = false;
bool sp = false;
bool inter = false;
bool nock = false;
bool GLOW = false;
bool blood = false;
bool Aim2 = false;
bool TpFuse = false;
bool TpBox = false;
int flag = 0;
int flag1 = 0;
int flag2 = 0;
int flag3 = 0;
int flag4 = 0;
int a = 0;
int b = 0;
int c = 0;
int s = 0;
uintptr_t o_rwi = 0;
typedef signed int		 int32;
//s_rwi_params
std::map<IActor*, string> realName;


struct s_rwi_params
{
	char pad_0x0000[0x18]; //0x0000
	Vector3 dir; //0x0018 
	Vector3 org; //0x0024 
	int32 obj_types; //0x0030 
}; //Size=0x0840

typedef int32(__fastcall* m_rwi)(IPhysicalWorld*, s_rwi_params&, char*, int32);
m_rwi p_rwi = nullptr;

//typedef int32(__fastcall* ftGetSpectatorMode)(IEntity*);
//m_rwi p_rwi = nullptr;

typedef int64(__fastcall* ftCryLog)(void*, uintptr_t, const char*, va_list);
ftCryLog pCryLog = nullptr;

typedef __int64(__fastcall* m_ClProcessHit)(__int64, char*, unsigned int, unsigned int, int, int, unsigned __int8);
m_ClProcessHit p_ClProcessHit = nullptr;

IEntity* aimbotTarget;
IEntity* localPlayer = nullptr;

std::list<string> console;

std::mutex fileWrite;

void writeToFile(string FileName, string text) {
	fileWrite.lock();
	ofstream myfile;
	myfile.open(FileName, std::ios_base::app);
	myfile << text << "\n";
	myfile.close();
	fileWrite.unlock();
}

bool ret0 = false;

int32 __fastcall h_rwi(IPhysicalWorld* a1, s_rwi_params& srwi, char* p_name_tag, int32 i)
{
	//if (srwi.obj_types == e_srwi_flags::e_melee)
	//writeToFile("h_rwi.txt", to_hex(srwi.obj_types));
	if (srwi.obj_types == e_srwi_flags::e_ammo_flags || srwi.obj_types == 0x11f)
	{
		if (aimbotTarget)
		{
			//if (Settings::Aimbot::WallShot)
			srwi.obj_types = e_srwi_flags::e_ammo_wall_shot;

			//Vector3 AimPos = pRender->ProjectToScreen(aimbotTarget->getBonePosition("Bip01 Head"));
			srwi.dir = aimbotTarget->getBonePosition("Bip01 Neck") - srwi.org;
		}
	}
	auto resp = p_rwi(a1, srwi, p_name_tag, i);

	return resp;
}

int64 __fastcall hCryLog(void* a1, uintptr_t a2, const char* a3, va_list a4) {
	if (doLog && strlen(a3) > 0) {
		string str = string(a3);
		char buff[0x5000];
		vsprintf(buff, a3, a4);
		str = string(buff);

		string skipText[] = { "---Shader Cache:", "CryAnimation:: Trying to load", "Loading ", "<Flash>" };
		bool skip = false;
		for (auto text : skipText)
		{
			if (str.find(text) != string::npos) {
				skip = true;
				break;
			}
		}

		if (!skip) {

			console.insert(console.begin(), str);
			writeToFile("log.txt", str);
		}
	}
	return pCryLog(a1, a2, a3, a4);
}


void* origGetEntitiesAround = nullptr;

class twoVectors {
public:
	twoVectors(Vector3 v1, Vector3 v2) {
		this->v1 = v1;
		this->v2 = v2;
	}

	Vector3 v1;
	Vector3 v2;
};

std::vector<twoVectors> entitiesAround;

__int64 HookFunc(__int64 a1, Vector3* ptmin, Vector3* ptmax, uintptr_t* pList, int objtypes, __int64 pPetitioner, int szListPrealoc, unsigned int iCaller) {

	typedef __int64(__fastcall* func)(__int64, Vector3*, Vector3*, uintptr_t*, int, __int64, int, unsigned int);

	auto resp = ((func)origGetEntitiesAround)(a1, ptmin, ptmax, pList, objtypes, pPetitioner, szListPrealoc, iCaller);

	return resp;
}

__int64 __fastcall h_ClProcessHit(
	__int64 a1,
	char* a2,
	unsigned int shooterId,
	unsigned int weaponId,
	int a5,
	int a6,
	unsigned __int8 a7) {

	string shooterName = "";
	string itemName = "";
	for (auto player : pEntitySystem->GetPlayers()) {
		if (player->GetId() == shooterId) {
			auto name = player->Name;
			if (name)
			{
				auto actor = player->GetActor();
				if (actor) {
					shooterName = string(name) + " | " + actor->GetCharacterName();
					auto item = actor->GetCurrentItem();
					if (item)
						itemName = item->GetName();
				}
			}

			break;
		}
	}

	console.insert(console.begin(), "[" + (shooterName != "" ? shooterName : to_string(shooterId)) + "] shooted you with " + to_string(weaponId) + (itemName != "" ? (" - " + itemName) : ""));

	return p_ClProcessHit(a1, a2, shooterId, weaponId, a5, a6, a7);
}

bool con;
bool con2;

typedef void(__fastcall* ExecuteString)(void*, const char*, const bool, const bool);
ExecuteString oExecuteString = nullptr;
string connectingstr = "";

void hExecuteString(void* _this, const char* command, const bool bSilentMode, const bool bDeferExecution) {

	if ((string(command).find("connect") != string::npos) && (string(command).find("disconnect") == string::npos)) {
		connectingstr = command;
		con = bSilentMode;
		con2 = bDeferExecution;
	}

	console.insert(console.begin(), "ExecuteString: " + string(command));
	writeToFile("ExecuteString.txt", "ExecuteString: " + string(command));
	return oExecuteString(_this, command, bSilentMode, bDeferExecution);
}
//
//typedef int(__fastcall* EndFunction)(CFunctionHandler*);
//typedef bool(__fastcall* EndFunction1)(CFunctionHandler*, const uintptr_t&);
//typedef void* (__fastcall* EndFunction2)(CFunctionHandler*);
//typedef void* (__fastcall* EndFunction3)(CFunctionHandler*);
//
//
//EndFunction oEndFunction = nullptr;
//EndFunction1 oEndFunction1 = nullptr;
//EndFunction2 oEndFunction2 = nullptr;
//EndFunction3 oEndFunction3 = nullptr;
//
//int hEndFunction(CFunctionHandler* _this) {
//	auto str = _this->GetFuncName();
//	if (str) {
//		console.push_back("EndFunction: " + string(str));
//		writeToFile("EndFunction.txt", "EndFunction: " + string(str));
//	}
//	return oEndFunction(_this);
//}
//
//
//bool hEndFunction1(CFunctionHandler* _this, const uintptr_t& a2) {
//	console.push_back("EndFunction1: " + string(_this->GetFuncName()));
//	writeToFile("EndFunction.txt", "EndFunction1: " + string(_this->GetFuncName()));
//	return oEndFunction2(_this);
//}
//
//void* hEndFunction2(CFunctionHandler* _this) {
//	console.push_back("EndFunction2: " + string(_this->GetFuncName()));
//	writeToFile("EndFunction.txt", "EndFunction2: " + string(_this->GetFuncName()));
//	return oEndFunction2(_this);
//}
//
//void* hEndFunction3(CFunctionHandler* _this) {
//	console.push_back("EndFunction3: " + string(_this->GetFuncName()));
//	writeToFile("EndFunction.txt", "EndFunction3: " + string(_this->GetFuncName()));
//	return oEndFunction3(_this);
//}

//typedef int(__fastcall* CScriptSystem__BeginCall1)(void*, void*);
//typedef int(__fastcall* CScriptSystem__BeginCall2)(void*, const char*);
//typedef int(__fastcall* CScriptSystem__BeginCall3)(void*, void*, const char*);
//typedef int(__fastcall* CScriptSystem__BeginCall4)(void*, const char*, const char*);
//
//CScriptSystem__BeginCall1 oCScriptSystem__BeginCall1 = nullptr;
//CScriptSystem__BeginCall2 oCScriptSystem__BeginCall2 = nullptr;
//CScriptSystem__BeginCall3 oCScriptSystem__BeginCall3 = nullptr;
//CScriptSystem__BeginCall4 oCScriptSystem__BeginCall4 = nullptr;
//
//int hCScriptSystem__BeginCall1(void* _this, void* hFunc) {
//	console.insert(console.begin(), "BeginCall1: " + to_hex(hFunc));
//	writeToFile("BeginCall.txt", "BeginCall1: " + to_hex(hFunc));
//	return oCScriptSystem__BeginCall1(_this, hFunc);
//}
//
//int hCScriptSystem__BeginCall2(void* _this, const char* sFuncName) {
//	console.insert(console.begin(), "BeginCall2: " + string(sFuncName));
//	writeToFile("BeginCall.txt", "BeginCall2: " + string(sFuncName));
//	return oCScriptSystem__BeginCall2(_this, sFuncName);
//}
//
//int hCScriptSystem__BeginCall3(void* _this, void* pTable, const char* sFuncName) {
//	console.insert(console.begin(), "BeginCall3: " + string(sFuncName));
//	writeToFile("BeginCall.txt", "BeginCall3: " + string(sFuncName));
//	return oCScriptSystem__BeginCall3(_this, pTable, sFuncName);
//}
//
//int hCScriptSystem__BeginCall4(void* _this, const char* sTableName, const char* sFuncName) {
//	console.insert(console.begin(), "BeginCall4: " + string(sFuncName));
//	writeToFile("BeginCall.txt", "BeginCall4: " + string(sFuncName));
//	return oCScriptSystem__BeginCall4(_this, sTableName, sFuncName);
//}
bool prot = true;

void Main::Init() {
	System = *(SystemEnvironment**)(gameAddr + (uintptr_t)0xCEC558);
	pScriptSystem = *(IScriptSystem**)(baseAddr + 0x283B868);
	Console = *(IConsole**)(baseAddr + 0x283B8D8);
	pGameFramework = *(IGameFramework**)(baseAddr + pGameFramework_offset);
	pEntitySystem = *(IEntitySystem**)(baseAddr + pEntity_offset);
	pRender = *(IRender**)(baseAddr + pRender_offset);
	pPhysicalWorld = *(IPhysicalWorld**)(baseAddr + 0x283B870);
	pGameRules = pGameFramework->GetGameRules();

	pGameRulesMPDamageHandling = CGameRulesMPDamageHandling::GetInstance();

	p_rwi = (m_rwi)HookVTableFunction(pPhysicalWorld, &h_rwi, 288 / 8);
	p_ClProcessHit = (m_ClProcessHit)HookVTableFunction(pGameRulesMPDamageHandling, &h_ClProcessHit, 11);
	pCryLog = (ftCryLog)HookVTableFunction(*(uintptr_t /* LogSystem */**)(System + 0xC0), &hCryLog, 8 / 8);

	oExecuteString = (ExecuteString)HookVTableFunction(Console, &hExecuteString, 25);

	//oCScriptSystem__BeginCall1 = (CScriptSystem__BeginCall1)HookVTableFunction(pScriptSystem, &hCScriptSystem__BeginCall1, 8 / 8);
	//oCScriptSystem__BeginCall2 = (CScriptSystem__BeginCall2)HookVTableFunction(pScriptSystem, &hCScriptSystem__BeginCall2, 120 / 8);
	//oCScriptSystem__BeginCall3 = (CScriptSystem__BeginCall3)HookVTableFunction(pScriptSystem, &hCScriptSystem__BeginCall3, 104 / 8);
	//oCScriptSystem__BeginCall4 = (CScriptSystem__BeginCall4)HookVTableFunction(pScriptSystem, &hCScriptSystem__BeginCall4, 112 / 8);

	//oEndFunction = (EndFunction)HookVTableFunction(&functionHandler, &hEndFunction, 11);
	//oEndFunction1 = (EndFunction1)HookVTableFunction(&functionHandler, &hEndFunction1, 10);
	//oEndFunction2 = (EndFunction2)HookVTableFunction(&functionHandler, &hEndFunction2, 9);
	//oEndFunction3 = (EndFunction3)HookVTableFunction(&functionHandler, &hEndFunction3, 8);

	//int* CanMoveF = (int*)((uintptr_t)GetModuleHandle(L"Game.dll") + (uintptr_t)CanMove_offset);// = 0xC300B0; ret 1

	//VirtualProtect(CanMoveF, sizeof(int), 0x40, &old);
	//*CanMoveF = 0xC301B0;
	//VirtualProtect(CanMoveF, sizeof(int), old, &old);
	char* vf_cheat = (char*)((uintptr_t)GetModuleHandle(NULL) + 0x247E03);

	DWORD old;

	VirtualProtect(vf_cheat, 1, 0x40, &old);
	vf_cheat[0] = 0xEB;
	VirtualProtect(vf_cheat, 1, old, &old);
}

void Main::Deinit() {

	HookVTableFunction(pPhysicalWorld, (void*)p_rwi, 288 / 8);
	HookVTableFunction(pGameRulesMPDamageHandling, (void*)p_ClProcessHit, 11);
	HookVTableFunction(Console, (void*)oExecuteString, 25);
	HookVTableFunction(*(SystemEnvironment**)(*(uintptr_t*)((uintptr_t)GetModuleHandle("Game.dll") + (uintptr_t)0xCEC558) + 0xC0), (void*)pCryLog, 8 / 8);
	//uintptr_t GetEntitiesAroundFunc = baseAddr + GetEntitiesAround;

	DWORD old;
	/*VirtualProtect((void*)GetEntitiesAroundFunc, 16, 0x40, &old);
	memcpy((char*)((uintptr_t)GetEntitiesAroundFunc), origGetEntitiesAround, 15);
	VirtualProtect((void*)GetEntitiesAroundFunc, 16, old, &old);*/

}

void CopyToClipboard(char* str) {
	const size_t len = strlen(str) + 1;
	HGLOBAL hMem = GlobalAlloc(GMEM_MOVEABLE, len);
	memcpy(GlobalLock(hMem), str, len);
	GlobalUnlock(hMem);
	OpenClipboard(0);
	EmptyClipboard();
	SetClipboardData(CF_TEXT, hMem);
	CloseClipboard();
}

std::vector<IEntity*> detectedBags;
std::vector<IEntity*> detectedPlayers;


bool ShowAllNames = false;


bool DrankBlood(IEntity* player) {
	return std::find(detectedPlayers.begin(), detectedPlayers.end(), player) != detectedPlayers.end();
}

int lastSetPos = 0;

bool ESP = true;
bool Aim = true;
bool ShowInfect = true;
bool ThirdParty = false;
IEntity* closestPlayerToAim(float distance) {
	Vector3 center = Vector3(Render::RenderWidth / 2, Render::RenderHeight / 2, 0);
	float closest = FLT_MAX;
	IEntity* closestPlayer = nullptr;

	for (auto player : pEntitySystem->GetAll()) {
		IActorSystem* sys = pGameFramework->GetActorSystem();
		IActor* actor = sys->GetActor(player->GetId());

		if (!actor || actor->IsDead())
			continue;

		Vector3 in = player->getBonePosition("Bip01 Neck");
		Vector3 out;
		if (!pRender->ProjectToScreen(in, &out))
			continue;
		out.z = 0;

		float dist = center.distanceTo(out);

		if (dist > distance)
			continue;

		if (dist < closest) {
			closest = dist;
			closestPlayer = player;
		}
	}
	return closestPlayer;
}

char commandBuffer[1000];

void Patch(uintptr_t adress, vector<BYTE> bytes, int size) {
	DWORD oldprotect;
	VirtualProtect((BYTE*)adress, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	for (int i = 0; i < size; i++) {
		*((BYTE*)(adress + i)) = bytes[i];
	}
	VirtualProtect((BYTE*)adress, size, oldprotect, &oldprotect);

}

void Patch1(uintptr_t adress, vector<BYTE> bytes, int size) {
	DWORD oldprotect;
	VirtualProtect((BYTE*)adress, size, PAGE_EXECUTE_READWRITE, &oldprotect);
	for (int i = 0; i < size; i++) {
		*((BYTE*)(adress + i)) = bytes[i];
	}
	VirtualProtect((BYTE*)adress, size, oldprotect, &oldprotect);

}

uintptr_t GetModuleBase(const char* moduleName) {
	HANDLE hProcess = GetCurrentProcess();
	HMODULE hModule = GetModuleHandleA(moduleName);
	return reinterpret_cast<uintptr_t>(hModule);
}

bool Alex;
bool Nina;
bool Hans;
bool Rachel;
bool ThirdP = true;
bool protect = false;
void Main::MainWindow() {

	if (localPlayer)
	{
		auto weapon = localPlayer->GetActor()->GetCurrentItem();
		if (weapon) {
			auto aaa = weapon->GetWeapon();
			if (aaa) {
				auto name = weapon->GetName();
				if (string(name).find("DeceitKnife") != string::npos) {
					auto melee = weapon->GetWeapon()->Melee->MeleeParam;
					melee->Delay = 0;
					melee->Duration = 0;
					//melee->Range = 9999;


					if (GetAsyncKeyState('F')) {

						auto entity = closestPlayerToAim(AimFov);
						aimbotTarget = entity;
						if (entity) {
							aaa->start_fire();
						}
						else
							aimbotTarget = nullptr;
					}
				}
			}
		}
	}
	if (GetAsyncKeyState(VK_HOME) & 1)
		menu1 = !menu1;
	Console->GetVar("sys_DeactivateConsole")->Set(0);
	if (menu1) {
		ImGui::SetNextWindowSize({ 320.f,400.f });
		ImGui::Begin("Pasta", NULL, ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoCollapse);
		if (ImGui::CollapsingHeader("Visual")) {
			ImGui::Checkbox("Skelet", &ESP);
			ImGui::Checkbox("Glow", &GLOW);
			ImGui::Checkbox("Wh blood", &blood);
			ImGui::Checkbox("Show infect window", &ShowInfect);
			ImGui::Checkbox("Show names: ", &ShowAllNames);
			ImGui::Checkbox("ThirdParty", &ThirdParty);
		}
		if (ImGui::CollapsingHeader("Aim")) {
			ImGui::Checkbox("AimRage", &Aim);
			if (Aim)
				Aim2 = false;
			//ImGui::Checkbox("AimLegit", &Aim2);
			//if (Aim2)
				//Aim = false;
			ImGui::InputInt("Aim FOV", &AimFov);
			ImGui::InputFloat("Aim Speed", &AimSpeed);
		}
		if (ImGui::CollapsingHeader("Misc")) {
			ImGui::Checkbox("TP to Blood", &TpToBlood);
			ImGui::Checkbox("TP Fuse", &TpFuse);
			ImGui::Checkbox("TP Box", &TpBox);
			if (ImGui::Checkbox("Noclip", &polet)) {
				if (polet) {
					b = 1;
					//Patch(baseAddr + 0x1A068D5, std::vector<BYTE>{0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, 8);
					//Patch(baseAddr + 0x1A0D7DE, std::vector<BYTE>{0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, 9);
				}
				else {
					b = 0;
					//Patch(baseAddr + 0x1A068D5, std::vector<BYTE>{0xF3, 0x44, 0x0F, 0x5C, 0xA6, 0xB0, 0x00, 0x00}, 8);
					//Patch(baseAddr + 0x1A0D7DE, std::vector<BYTE>{0x89, 0x43, 0x08, 0x8B, 0x86, 0x30, 0x01, 0x00, 0x90}, 9);

				}
			}
			if (ImGui::Checkbox("Knife", &knife)) {
				if (knife) {
					Patch(gameAddr + 0x23DE7B, std::vector<BYTE>{0x0F, 0xBF, 0x78, 0x11, 0x0F, 0xB7, 0xDF}, 7);
				}
				else {
					Patch(gameAddr + 0x23DE7B, std::vector<BYTE>{0x0F, 0xBF, 0x78, 0x10, 0x0F, 0xB7, 0xDF}, 7);
				}
			}
			if (ImGui::Checkbox("Speedhack", &speed)) {
				if (speed) {
					Console->GetVar("pl_movement.crouch_SpeedScale")->Set(5);
				}
				else {
					Console->GetVar("pl_movement.crouch_SpeedScale")->Set(1);
				}
			}
			/*if (ImGui::Checkbox("nodown", &nock)) {
				if (nock) {
					//-Patch(baseAddr + 0xA6DD93, std::vector<BYTE>{0x40, 0x88, 0x69, 0x58, 0x4C, 0x89, 0x74, 0x24, 0x68}, 9); //E9 68 22 58 FF 0F 1F 40 00
					//Patch(gameAddr + 0x538B23, std::vector<BYTE>{0xC6, 0x81, 0xB4, 0x11, 0x00, 0x00, 0x90}, 7);  //0xC6, 0x81, 0x74, 0x84, 0xFF, 0x66, 0x90
					//Patch(gameAddr + 0x53A5B2, std::vector<BYTE>{0x41, 0xC6, 0x86, 0x28, 0x01, 0x00, 0x00, 0x00}, 8); //0xE9, 0x49, 0x5A, 0x8C, 0x00, 0x0F, 0x1F, 0x00
				}
				else {
					//-Patch(baseAddr + 0xA6DD93, std::vector<BYTE>{0x40, 0x88, 0x69, 0x08, 0x4C, 0x89, 0x74, 0x24, 0x68}, 9);
					//Patch(gameAddr + 0x538B23, std::vector<BYTE>{0xC6, 0x81, 0xB4, 0x11, 0x00, 0x00, 0x01}, 7);
					//Patch(gameAddr + 0x53A5B2, std::vector<BYTE>{0x41, 0xC6, 0x86, 0x28, 0x01, 0x00, 0x00, 0x01}, 8);
				}
			}*/
			if (ImGui::Checkbox("Night letal", &letal)) {
				if (letal) {
					Console->ExecuteString("de_lights 1");
				}
				else {
					Console->ExecuteString("de_lights 0");
				}
			}
			if (ImGui::Checkbox("Interact", &inter)) {
				if (inter) {
					Console->GetVar("g_playerInteractorRadius")->Set(50);
				}
				else {
					Console->GetVar("g_playerInteractorRadius")->Set(3);
				}
			}
			if (ImGui::Checkbox("Speed", &sp)) {
				if (sp) {
					Console->ExecuteString("t_scale 7");
				}
				else {
					Console->ExecuteString("t_scale 1");
				}
			}
		}

		if (ImGui::CollapsingHeader("Teleport")) {
			if (ImGui::Checkbox("hospital", &hos))
				if (hos) {
					arc = false;
					forest = false;
					sawmill = false;
					mansion = false;
					mansion = false;
					flag = 1;
					flag1 = 0;
					flag2 = 0;
					flag3 = 0;
					flag4 = 0;
				}
				else
					flag = 0;


			if (ImGui::Checkbox("forest", &forest))
				if (forest) {
					arc = false;
					hos = false;
					sawmill = false;
					mansion = false;
					flag2 = 1;
					flag1 = 0;
					flag = 0;
					flag3 = 0;
					flag4 = 0;
				}
				else
					flag2 = 0;



			if (ImGui::Checkbox("arctic", &arc))
				if (arc) {
					hos = false;
					forest = false;
					sawmill = false;
					mansion = false;
					flag1 = 1;
					flag = 0;
					flag2 = 0;
					flag3 = 0;
					flag4 = 0;
				}
				else
					flag1 = 0;


			if (ImGui::Checkbox("sawmill", &sawmill))
				if (sawmill) {
					hos = false;
					forest = false;
					arc = false;
					mansion = false;
					flag1 = 0;
					flag = 0;
					flag2 = 0;
					flag3 = 1;
					flag4 = 0;
				}
				else
					flag3 = 0;

			if (ImGui::Checkbox("mansion", &mansion))
				if (mansion) {
					hos = false;
					forest = false;
					arc = false;
					sawmill = false;
					flag1 = 0;
					flag = 0;
					flag2 = 0;
					flag3 = 0;
					flag4 = 1;
				}
				else
					flag4 = 0;

		}
		if (ImGui::CollapsingHeader("DEBUG")) {
			if (ImGui::Checkbox("protect", &protect))
			{
				fl1ag123 = 1;
			}
			else
			{
				fl1ag123 = 0;
			}
			if (ImGui::Button("Spectate")) {
				Console->ExecuteString("de_spectate");
			}
			if (ImGui::Button("avto connect"))
			{
				Console->ExecuteString(connectingstr.c_str(), con, con2);
			}
			//Console->ExecuteString("sys_DeactivateConsole 0");
			/*if (ImGui::Button("Lua Debugger")) {
				Console->ExecuteString("lua_debugger_show");
			}*/

			ImGui::Checkbox("Aimlock : ", &aimlock);

			ImGui::InputText("Command", (char*)&commandBuffer, sizeof(commandBuffer));
			if (ImGui::Button("Execute")) {
				//auto var = console->GetCVar("de_tracker");

				auto splitted_command = explode(commandBuffer, ' ');
				auto cvar_name = splitted_command.empty() ? commandBuffer : splitted_command.at(0);

				// HACK, this is setting the flags to VF_NULL on get_cvar
				auto cvar_ptr = Console->GetCVar(cvar_name.c_str());

				char* vf_cheat = (char*)((uintptr_t)GetModuleHandle(NULL) + 0x247E03);

				DWORD old;

				VirtualProtect(vf_cheat, 1, 0x40, &old);
				vf_cheat[0] = 0xEB;
				VirtualProtect(vf_cheat, 1, old, &old);



				Console->ExecuteString(string(commandBuffer).c_str());
				//}
				ImGui::Checkbox("Log", &doLog);
			}

		}
		if (ImGui::CollapsingHeader("Players")) {
			for (auto player : pEntitySystem->GetPlayers()) {
				IActor* actor = pGameFramework->GetActorSystem()->GetActor(player->GetId());

				if (!actor)
					continue;

				if (ImGui::Button(("" + string(player->Name) + ": " + to_string(player->GetId()) + " | " + to_string(actor->Health)).c_str())) {
					localPlayer = player;
					CopyToClipboard((char*)(to_hex(actor)).c_str());
				}
			}
		}






		ImGui::End();
	}
	localPlayer = pGameFramework->GetClientEntity();

	if (pEntitySystem->GetEntityNum() == 0)
	{
		detectedBags.clear();
		detectedPlayers.clear();
	}


	//if (GetAsyncKeyState(VK_HOME))	
	{
		IEntityIt* it = *(IEntityIt**)pEntitySystem->GetEntityIterator();
		int i = 0;
		if (it)
		{
			for (; IEntity * entity = it->Next();) {
				if (!entity)
					continue;

				if (strcmp(entity->Name, "DrankBloodBag") == 0) {
					if (std::find(detectedBags.begin(), detectedBags.end(), entity) == detectedBags.end()) {
						auto Players = pEntitySystem->GetPlayers();

						float closest = FLT_MAX;
						IEntity* closestPlayer = nullptr;
						for (auto player : Players) {
							auto dist = player->Position.distanceTo(entity->Position);
							if (dist < closest) {
								closest = dist;
								closestPlayer = player;
							}
						}

						if (closestPlayer)
							if (std::find(detectedPlayers.begin(), detectedPlayers.end(), closestPlayer) == detectedPlayers.end())
								detectedPlayers.push_back(closestPlayer);
						detectedBags.push_back(entity);
					}
				}

				auto actor = entity->GetActor();
				if (!actor)
					continue;
				string charName = actor->GetCharacterName();
				if (charName.size() == 0)
					continue;
				////// Yeti
				////// Expiriment
				////// Spider
				////// Werewolf
				////// Vampire

				if (charName == string("Yeti") || charName == string("Experiment") || charName == string("Spider") || charName == string("Werewolf") || charName == string("Vampire"))
					if (std::find(detectedPlayers.begin(), detectedPlayers.end(), entity) == detectedPlayers.end())
						detectedPlayers.push_back(entity);
			}
		}
		//ImGui::Text(("Entities count: " + to_string((int)pEntitySystem->GetEntityNum())).c_str());
	}
	if (localPlayer) {
		if (GetAsyncKeyStateN(VK_DELETE)) {
			typedef void(__fastcall* NetReviveAt)(IConsole*, const char*, bool, bool);
			NetReviveAt func = (NetReviveAt)(baseAddr + 0x25C180);
			Vector4 vec = Vector4(0, 0, 0, 0);
			func(Console, "revive", false, true);

		}

		if (GetAsyncKeyState(VK_SPACE) && c == 1)
		{	//2574b96d5d0
			//uintptr_t a1 = ((uintptr_t)GetModuleHandle(L"Game.dll") + 0xCECD98);
			//uintptr_t* a2 = (uintptr_t*)((uintptr_t)GetModuleHandle(L"Game.dll") + 0xCECD98);
			//func(a1, *a2, "de_tracker");


			Vector3 prevPos = localPlayer->Position;
			prevPos = prevPos + 0.5;
			if (lastSetPos < GetTickCount()) {
				localPlayer->SetPosition(prevPos);
				lastSetPos = GetTickCount() + 30;
			}
		}

		if (GetAsyncKeyState(VK_SHIFT) && c == 1)
		{	//2574b96d5d0
			Vector3 prevPos = localPlayer->Position;
			prevPos -= 0.5;

			if (lastSetPos < GetTickCount()) {
				localPlayer->SetPosition(prevPos);
				lastSetPos = GetTickCount() + 30;
			}
		}
	}

	if (GetAsyncKeyState(VK_F1) && flag == 1) {
		Console->ExecuteString("goto 173 145 53");
	}
	if (GetAsyncKeyState(VK_F2) && flag == 1) {
		Console->ExecuteString("goto 178 150 60");
	}
	if (GetAsyncKeyState(VK_F3) && flag == 1) {
		Console->ExecuteString("goto 180 160 66");
	}
	if (GetAsyncKeyState(VK_F5) && flag == 1) {
		Console->ExecuteString("goto 146 85 95");
	}
	if (GetAsyncKeyState(VK_F1) && flag2 == 1) {
		Console->ExecuteString("goto 200 300 32");
	}
	if (GetAsyncKeyState(VK_F2) && flag2 == 1) {
		Console->ExecuteString("goto 200 200 29");
	}
	if (GetAsyncKeyState(VK_F3) && flag2 == 1) {
		Console->ExecuteString("goto 300 252 30");
	}
	if (GetAsyncKeyState(VK_F5) && flag2 == 1) {
		Console->ExecuteString("goto 139 85 94");
	}

	if (GetAsyncKeyState(VK_F1) && flag1 == 1) {
		Console->ExecuteString("goto 510 450 33");
	}
	if (GetAsyncKeyState(VK_F2) && flag1 == 1) {
		Console->ExecuteString("goto 600 480 33");
	}
	if (GetAsyncKeyState(VK_F3) && flag1 == 1) {
		Console->ExecuteString("goto 550 405 33");
	}
	if (GetAsyncKeyState(VK_F5) && flag1 == 1) {
		Console->ExecuteString("goto 139 85 94");
	}

	if (GetAsyncKeyState(VK_F1) && flag3 == 1) {
		Console->ExecuteString("goto 297 172 70");
	}
	if (GetAsyncKeyState(VK_F2) && flag3 == 1) {
		Console->ExecuteString("goto 250 235 72");
	}
	if (GetAsyncKeyState(VK_F3) && flag3 == 1) {
		Console->ExecuteString("goto 188 290 83");
	}
	if (GetAsyncKeyState(VK_F5) && flag3 == 1) {
		Console->ExecuteString("goto 137 89 95");
	}

	if (GetAsyncKeyState(VK_F1) && flag4 == 1) {
		Console->ExecuteString("goto 611 270 28");
	}
	if (GetAsyncKeyState(VK_F2) && flag4 == 1) {
		Console->ExecuteString("goto 611 270 21");
	}
	if (GetAsyncKeyState(VK_F3) && flag4 == 1) {
		Console->ExecuteString("goto 580 335 22");
	}
	if (GetAsyncKeyState(VK_F5) && flag4 == 1) {
		Console->ExecuteString("goto 146 92 94");
	}

	if (ThirdParty && ThirdP)
	{
		Patch(gameAddr + 0x28C366, std::vector<BYTE>{0x80, 0xB9, 0xE0, 0x90, 0x00, 0x00, 0x00, 0x75}, 8);
		ThirdP = false;
		typedef void(__fastcall* NetReviveAt)(IConsole*, const char*, bool, bool);
		NetReviveAt func = (NetReviveAt)(baseAddr + 0x25C180);
		Vector4 vec = Vector4(0, 0, 0, 0);
		func(Console, "revive", false, true);
	}
	if (!ThirdParty && !ThirdP)
	{
		Patch(gameAddr + 0x28C366, std::vector<BYTE>{0x80, 0xB9, 0xE0, 0x11, 0x00, 0x00, 0x00, 0x75}, 8);
		ThirdP = true;
		typedef void(__fastcall* NetReviveAt)(IConsole*, const char*, bool, bool);
		NetReviveAt func = (NetReviveAt)(baseAddr + 0x25C180);
		Vector4 vec = Vector4(0, 0, 0, 0);
		func(Console, "revive", false, true);
	}

	if (localPlayer && ShowInfect) {
		Render::BeginOverlayTab("infected");

		for (auto player : pEntitySystem->GetPlayers())
		{
			IActorSystem* sys = pGameFramework->GetActorSystem();
			IActor* actor = sys->GetActor(player->GetId());

			if (!actor || actor->IsDead())
				continue;

			string characterName;

			//if (!realName.count(actor)) {
			//	realName[actor] = actor->GetCharacterName();
			//}
			characterName = actor->GetCharacterName();

			if (player->IsInfected()) {
				auto text = (characterName + " | " + string(player->Name));
				if (DrankBlood(player))
					ImGui::TextColored(ImColor(255, 0, 0), text.c_str());
				else
					ImGui::Text(text.c_str());
			}

		}

		Render::EndOverlayTab();
	}


	//if (localPlayer) {
	//	auto angle = Ang3(quat_to_matrix33(*(Quat*)((uintptr_t)(localPlayer)+0x90)));
	//	auto x = angle.z * 180 / M_PI;
	//	auto y = 0;
	//	auto z = 0;
	//	Render::BeginOverlayTab("LP");
	//	ImGui::Columns(3);

	//	ImGui::Text(to_string((int)x).c_str());
	//	ImGui::NextColumn();
	//	ImGui::Text(to_string((int)y).c_str());
	//	ImGui::NextColumn();
	//	ImGui::Text(to_string((int)z).c_str());
	//	ImGui::NextColumn();

	//	Render::EndOverlayTab();

	//	Render::BeginOverlayTab("Angles");


	//	Render::EndOverlayTab();
	//}


	OverlayWindow();
}

IEntity* closestToAim(float distance, std::vector<IEntity*>& entities) {
	Vector3 center = Vector3(Render::RenderWidth / 2, Render::RenderHeight / 2, 0);
	float closest = FLT_MAX;
	IEntity* closestPlayer = nullptr;

	for (auto player : entities) {
		Vector3 in = player->Position;
		Vector3 out;
		if (!pRender->ProjectToScreen(in, &out))
			continue;

		float dist = center.distanceTo(out);
		if (dist > distance)
			continue;

		if (dist < closest) {
			closest = dist;
			closestPlayer = player;
		}
	}
	return closestPlayer;
}

bool smooth = false;

void AimAtPos(float x, float y)
{
	if (!(AimSpeed > 0))
		return;
	float CenterX = Render::RenderWidth / 2;
	float CenterY = Render::RenderHeight / 2;

	//int width = GetSystemMetrics(SM_CXSCREEN);
	//int height = GetSystemMetrics(SM_CYSCREEN);
	//int ScreenCenterY = height * 0.5f;
	//int ScreenCenterX = width * 0.5f;

	float TargetX = 0;
	float TargetY = 0;

	//X Axis
	if (x != 0)
	{
		if (x > CenterX)
		{
			TargetX = -(CenterX - x);
			TargetX /= AimSpeed;
			if (TargetX + CenterX > CenterX * 2) TargetX = 0;
		}

		if (x < CenterX)
		{
			TargetX = x - CenterX;
			TargetX /= AimSpeed;
			if (TargetX + CenterX < 0) TargetX = 0;
		}
	}

	//Y Axis

	if (y != 0)
	{
		if (y > CenterY)
		{
			TargetY = -(CenterY - y);
			TargetY /= AimSpeed;
			if (TargetY + CenterY > CenterY * 2) TargetY = 0;
		}

		if (y < CenterY)
		{
			TargetY = y - CenterY;
			TargetY /= AimSpeed;
			if (TargetY + CenterY < 0) TargetY = 0;
		}
	}

	if (!smooth)
	{
		mouse_event(MOUSEEVENTF_MOVE, (DWORD)(TargetX), (DWORD)(TargetY), NULL, NULL);
		return;
	}

	TargetX /= 10;
	TargetY /= 10;

	//Mouse even't will round to 0 a lot of the time, so we can add this, to make it more accurrate on slow speeds.
	if (fabs(TargetX) < 1)
	{
		if (TargetX > 0)
		{
			TargetX = 1;
		}
		if (TargetX < 0)
		{
			TargetX = -1;
		}
	}
	if (fabs(TargetY) < 1)
	{
		if (TargetY > 0)
		{
			TargetY = 1;
		}
		if (TargetY < 0)
		{
			TargetY = -1;
		}
	}
	mouse_event(MOUSEEVENTF_MOVE, TargetX, TargetY, NULL, NULL);
}

void DrawBone(IEntity* player, string boneStart, string boneEnd, ImColor color) {
	Vector3 in1 = player->getBonePosition(boneStart.c_str());
	Vector3 in2 = player->getBonePosition(boneEnd.c_str());
	Vector3 out1;
	Vector3 out2;

	if (!pRender->ProjectToScreen(in1, &out1) || !pRender->ProjectToScreen(in2, &out2))
		return;

	Render::Draw_Line(out1, out2, color, 1);
}

void DrawSkeleton(IEntity* player, ImColor color) {
	DrawBone(player, ("Bip01 Head"), ("Bip01 Neck"), color);
	DrawBone(player, ("Bip01 Head"), ("Bip01 Neck"), color);
	DrawBone(player, ("Bip01 Neck"), ("Bip01 R UpperArm"), color);
	DrawBone(player, ("Bip01 R UpperArm"), ("Bip01 R ForeArm"), color);
	DrawBone(player, ("Bip01 R ForeArm"), ("Bip01 R Hand"), color);
	DrawBone(player, ("Bip01 Neck"), ("Bip01 L UpperArm"), color);
	DrawBone(player, ("Bip01 L UpperArm"), ("Bip01 L ForeArm"), color);
	DrawBone(player, ("Bip01 L ForeArm"), ("Bip01 L Hand"), color);
	DrawBone(player, ("Bip01 Neck"), ("Bip01 Pelvis"), color);
	DrawBone(player, ("Bip01 Pelvis"), ("Bip01 R Thigh"), color);
	DrawBone(player, ("Bip01 R Thigh"), ("Bip01 R Calf"), color);
	DrawBone(player, ("Bip01 R Calf"), ("Bip01 R Foot"), color);
	DrawBone(player, ("Bip01 Pelvis"), ("Bip01 L Thigh"), color);
	DrawBone(player, ("Bip01 L Thigh"), ("Bip01 L Calf"), color);
	DrawBone(player, ("Bip01 L Calf"), ("Bip01 L Foot"), color);
} 

void Main::OverlayWindow() {
	if (!localPlayer)
		return;

	if (GetAsyncKeyState(VK_RBUTTON) && b == 1)
	{
		c = 1;
		Patch(baseAddr + 0x1A068D5, std::vector<BYTE>{0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, 8);
		Patch(baseAddr + 0x1A0D7DE, std::vector<BYTE>{0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90, 0x90}, 9);
	}
	else
	{
		c = 0;
		Patch(baseAddr + 0x1A068D5, std::vector<BYTE>{0xF3, 0x44, 0x0F, 0x5C, 0xA6, 0xB0, 0x00, 0x00}, 8);
		Patch(baseAddr + 0x1A0D7DE, std::vector<BYTE>{0x89, 0x43, 0x08, 0x8B, 0x86, 0x30, 0x01, 0x00, 0x00}, 9);
	}

	Render::BeginOverlay();

	for (auto line : entitiesAround)
	{
		Render::Draw_Line(pRender->ProjectToScreen(line.v1), pRender->ProjectToScreen(line.v2), ImColor(255, 0, 0), 1);
	}
	if (GLOW)
	{
		for (auto player : pEntitySystem->GetPlayers())
		{
			if (player == localPlayer)
				continue;

			IActorSystem* sys = pGameFramework->GetActorSystem();
			IActor* actor = sys->GetActor(player->GetId());

			if (!actor || actor->IsDead())
				continue;

			auto characterName = actor->GetCharacterName();

			Vector3 in = player->getBonePosition("Bip01 Neck");
			Vector3 out;

			CEntity* centity = static_cast<CEntity*>(player);
			IRenderNode* rendernode = centity->GetRenderNode();
			rendernode->SetRenderparams(uint64(288853327880) | ERF_RENDER_ALWAYS);

			if (!pRender->ProjectToScreen(in, &out))
				continue;

			if (player->IsInfected()) {
				rendernode->SetSiluettes(int32(393037));
			}
			else {
				rendernode->SetSiluettes(int32(130816));
			}

			Render::Draw_Text(out.x - ImGui::CalcTextSize(characterName.c_str()).x / 2, out.y - 40, characterName);
		}
	}

	if (ShowAllNames)
		//auto entities = pEntitySystem->GetPlayers();
		//for (auto player : pEntitySystem->GetAll()) {
		for (auto player : pEntitySystem->GetPlayers()) {
			Vector3 in = player->Position;
			if (localPlayer && in.distanceTo(localPlayer->Position) > 999)
				continue;

			Vector3 out = pRender->ProjectToScreen(in);
			Render::Draw_Text(out.x, out.y, string(player->Name));
			//Render::Draw_Text(out.x, out.y + 20, player->GetClass());
		}
	if (blood) {
		for (auto entity : pEntitySystem->GetAll()) {
			if (string(entity->Name) == "RewardCrate-19" || string(entity->Name) == "RewardCrate-20")
			{
				Vector3 in = entity->Position;
				Vector3 out;
				if (!pRender->ProjectToScreen(in, &out))
					continue;

				Render::Draw_Circle(out.x, out.y, 10, ImColor(255, 0, 0), 5);
				break;
			}

			//BloodBadCosumable		
		}
		for (auto bag : pEntitySystem->GetAll("BloodBagConsumable")) {
			//BloodBadCosumable
			Vector3 in = bag->Position;
			Vector3 out;
			if (!pRender->ProjectToScreen(in, &out))
				continue;

			Render::Draw_Circle(out.x, out.y, 2, ImColor(255, 0, 0), 3);
		}
	}


	if (TpToBlood)
		if (GetAsyncKeyState('T') || GetAsyncKeyState('t')) {
			auto entities = pEntitySystem->GetAll("BloodBagConsumable");
			auto target = closestToAim(AimFov, entities);
			if (target) {
				localPlayer->SetPosition(target->Position);
			}
		}

	if (ESP) {

		for (auto player : pEntitySystem->GetPlayers())
		{
			//if (!IsVisible(player)) 
				//continue;

			if (player == localPlayer)
				continue;

			IActorSystem* sys = pGameFramework->GetActorSystem();
			IActor* actor = sys->GetActor(player->GetId());

			if (!actor || actor->IsDead())
				continue;

			auto characterName = actor->GetCharacterName();

			Vector3 in = player->getBonePosition("Bip01 Neck");
			Vector3 out;

			if (!pRender->ProjectToScreen(in, &out))
				continue;

			if (player->IsInfected()) {
				DrawSkeleton(player, ImColor(255, 0, 0));
				Render::Draw_Circle(out.x, out.y, 5, ImColor(255, 0, 0), 10);
			}
			else {
				DrawSkeleton(player, ImColor(255, 255, 255));
				Render::Draw_Circle(out.x, out.y, 5, ImColor(255, 255, 255), 10);
			}
			Render::Draw_Text(out.x - ImGui::CalcTextSize(characterName.c_str()).x / 2, out.y - 40, characterName);
		}

	}
	

	if (Aim) {
		if (GetAsyncKeyState(VK_TAB)) {
			auto entities = pEntitySystem->GetPlayers();
			auto target = closestToAim(AimFov, entities);
			if (target) {
				localPlayer->SetPosition(target->Position);
			}
		}

		if ((GetAsyncKeyState(VK_RBUTTON)) && AimFov > 0) { // Aimbot
			auto target = closestPlayerToAim(AimFov);
			aimbotTarget = target;
			if (target) {
				Vector3 AimPos = target ? pRender->ProjectToScreen(target->getBonePosition("Bip01 Neck")) : Vector3(0, 0, 0);

				if (aimlock)
					AimAtPos(AimPos.x, AimPos.y);
			}
		}
		else {
			aimbotTarget = nullptr;
		}
		if (Aim)
			Render::Draw_Circle(Render::RenderWidth / 2, Render::RenderHeight / 2, AimFov, ImColor(255, 0, 0), 1);
	}

	if (TpFuse) {
		float i = 0, m = 0;
		if ((localPlayer) && (GetAsyncKeyState('K') || GetAsyncKeyState('k'))) {
			float dst = FLT_MAX;
			IEntity* entity = nullptr;
			for (auto ent : pEntitySystem->GetAll("FuseBoxNight")) {
				dst = ent->Position.distanceTo(localPlayer->Position);
				entity = ent;
				entity->SetPosition(localPlayer->Position + i);
				i + 0, 07;
			}
			for (auto ent : pEntitySystem->GetAll("FuseHolder")) {
				dst = ent->Position.distanceTo(localPlayer->Position);
				entity = ent;
				entity->SetPosition(localPlayer->Position + m);
				m + 0, 07;
			}
		}
	}

	/*for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
		int vect1f = floor(ent->Position.x);
		string vect1 = to_string(vect1f);
		int vect2f = floor(ent->Position.y);
		string vect2 = to_string(vect2f);
		int vect3f = floor(ent->Position.z);
		string vect3 = to_string(vect3f);
		Render::Draw_Text(300, 5 + enti, string(vect1 + " " + vect2 + " " + vect3 + " "));
		enti += 20;
	}*/
	if (TpBox) {
		if ((localPlayer) && (GetAsyncKeyState('L') || GetAsyncKeyState('l'))) {
			float dst = 10;
			Vector3 dst1 = localPlayer->Position;
			Vector3 dst2 = localPlayer->Position;
			IEntity* entity = nullptr;
			int enti = 0;
			int enti2 = 0;
			int enti3 = 0;
			int backk321 = 0;
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++) //arctic
				if (backk321 == 1)
					continue;
				else
					for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
						if (!((floor(ent->Position.x) == 595) && (floor(ent->Position.y) == 452) && (floor(ent->Position.z) == 33)) && (enti == 0)) {
							backk321 = 1;
							continue;
						}
						entity = ent;
						if (((enti >= 7) && (enti <= 19)) || (enti == 2) || (enti == 3))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
							if (enti2 == 15) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else if (!((enti == 1) || (enti == 5) || (enti == 24) || (enti == 25)))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti3 += 1;
							if (enti3 == 7) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
						}
						enti = enti + 1;
					}
			enti = 0;
			enti2 = 0;
			enti3 = 0;
			backk321 = 0;
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++) //mansion
				if (backk321 == 1)
					continue;
				else
					for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
						if (!((floor(ent->Position.x) == 597) && (floor(ent->Position.y) == 371) && (floor(ent->Position.z) == 20)) && (enti == 0)) {
							backk321 = 1;
							continue;
						}
						entity = ent;
						if (((enti >= 15) && (enti <= 20)) || ((enti >= 9) && (enti <= 13)) || (enti == 2) || (enti == 3) || (enti == 4) || (enti == 7))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
							if (enti2 == 15) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else if (!((enti == 0) || (enti == 14) || (enti == 24) || (enti == 25)))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti3 += 1;
							if (enti3 == 7) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
						}
						enti = enti + 1;
					}
			enti = 0;
			enti2 = 0;
			enti3 = 0;
			backk321 = 0;
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++) // lesopilka
				if (backk321 == 1)
					continue;
				else
					for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
						if (!((floor(ent->Position.x) == 264) && (floor(ent->Position.y) == 244) && (floor(ent->Position.z) == 72)) && (enti == 0)) {
							backk321 = 1;
							continue;
						}
						entity = ent;
						if (((enti >= 7) && (enti <= 10)) || ((enti >= 12) && (enti <= 20)) || (enti == 3) || (enti == 5))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
							if (enti2 == 15) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else if (!((enti == 1) || (enti == 4) || (enti == 24) || (enti == 25)))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti3 += 1;
							if (enti3 == 7) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
						}
						enti = enti + 1;
					}
			enti = 0;
			enti2 = 0;
			enti3 = 0;
			backk321 = 0;
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++) // forest
				if (backk321 == 1)
					continue;
				else
					for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
						if (!((floor(ent->Position.x) == 249) && (floor(ent->Position.y) == 202) && (floor(ent->Position.z) == 28)) && (enti == 0)) {
							backk321 = 1;
							continue;
						}
						entity = ent;
						if (((enti >= 10) && (enti <= 19)) || ((enti >= 21) && (enti <= 23)) || (enti == 7))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
							if (enti2 == 15) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else if (!((enti == 1) || (enti == 3) || (enti == 24) || (enti == 25)))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti3 += 1;
							if (enti3 == 7) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
						}
						enti = enti + 1;
					}
			enti = 0;
			enti2 = 0;
			enti3 = 0;
			backk321 = 0;
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++) // lesopilka
				if (backk321 == 1)
					continue;
				else
					for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
						if (!((floor(ent->Position.x) == 209) && (floor(ent->Position.y) == 162) && (floor(ent->Position.z) == 59)) && (enti == 0)) {
							backk321 = 1;
							continue;
						}
						entity = ent;
						if (((enti >= 15) && (enti <= 23)) || ((enti >= 1) && (enti <= 2)) || (enti == 4) || (enti == 5) || (enti == 7) || (enti == 11))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
							if (enti2 == 15) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else if (!((enti == 10) || (enti == 12) || (enti == 24) || (enti == 25)))
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti3 += 1;
							if (enti3 == 7) {
								dst1.x = dst2.x;
								dst1.y = dst1.y + 2;
							}
						}
						else
						{
							dst1.x = dst1.x + 2;
							entity->SetPosition(dst1);
							enti2 += 1;
						}
						enti = enti + 1;
					}
		}
		}
		/*if ((localPlayer) && (GetAsyncKeyState('L') || GetAsyncKeyState('l'))) {
			float dst = 10;
			Vector3 dst1 = localPlayer->Position;
			Vector3 dst2 = localPlayer->Position;
			IEntity* entity = nullptr;
			IEntity* entity2[26];
			IEntity* entity3[26];
			enti = 0;
			enti2 = 0;
			enti3 = 15;
			enti4 = 22;
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) { //arctic
				entity3[enti] = ent;
				if (!((floor(ent->Position.x) == 595) && (floor(ent->Position.y) == 452) && (floor(ent->Position.z) == 33)) && (enti == 0)) {
					continue;
				}
				if (((enti >= 7) && (enti <= 19)) || (enti == 2) || (enti == 3))
				{ 
					entity2[enti2] = ent;
					enti2 += 1;
				}
				else if (!((enti == 1) || (enti == 5) || (enti == 24) || (enti == 25)))
				{
					entity2[enti3] = ent;
					enti3 += 1;
				}
				else
				{
					entity2[enti4] = ent;
					enti4 += 1;
				}

				enti += 1;
			}
			enti = 0;
			enti2 = 0;
			enti3 = 15;
			enti4 = 22;
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) {  //mansion
				entity3[enti] = ent;
				if (!((floor(ent->Position.x) == 597) && (floor(ent->Position.y) == 371) && (floor(ent->Position.z) == 20)) && (enti == 0)) {
					continue;
				}
				if (((enti >= 15) && (enti <= 20)) || ((enti >= 9) && (enti <= 13)) || (enti == 2) || (enti == 3) || (enti == 4) || (enti == 7))
				{
					entity2[enti2] = ent;
					enti2 += 1;
				}
				else if (!((enti == 0) || (enti == 14) || (enti == 24) || (enti == 25)))
				{
					entity2[enti3] = ent;
					enti3 += 1;
				}
				else
				{
					entity2[enti4] = ent;
					enti4 += 1;
				}

				enti += 1;
			}
			enti = 0;
			enti2 = 0;
			enti3 = 15;
			enti4 = 22;
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) {  // lesopilka
				entity3[enti] = ent;
				if (!((floor(ent->Position.x) == 264) && (floor(ent->Position.y) == 244) && (floor(ent->Position.z) == 72)) && (enti == 0)) {
					continue;
				}
				if (((enti >= 7) && (enti <= 10)) || ((enti >= 12) && (enti <= 20)) || (enti == 3) || (enti == 5))
				{
					entity2[enti2] = ent;
					enti2 += 1;
				}
				else if (!((enti == 1) || (enti == 4) || (enti == 24) || (enti == 25)))
				{
					entity2[enti3] = ent;
					enti3 += 1;
				}
				else
				{
					entity2[enti4] = ent;
					enti4 += 1;
				}

				enti += 1;
			}
			enti = 0;
			enti2 = 0;
			enti3 = 15;
			enti4 = 22;
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) {  // forest
				entity3[enti] = ent;
				if (!((floor(ent->Position.x) == 249) && (floor(ent->Position.y) == 202) && (floor(ent->Position.z) == 28)) && (enti == 0))
				{
					continue;
				}
				if (((enti >= 10) && (enti <= 19)) || ((enti >= 21) && (enti <= 23)) || (enti == 7))
				{
					entity2[enti2] = ent;
					enti2 += 1;
				}
				else if (!((enti == 1) || (enti == 3) || (enti == 24) || (enti == 25)))
				{
					entity2[enti3] = ent;
					enti3 += 1;
				}
				else
				{
					entity2[enti4] = ent;
					enti4 += 1;
				}

				enti += 1;
			}
			enti = 0;
			enti2 = 0;
			enti3 = 15;
			enti4 = 22;
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) {  // hospiral
				entity3[enti] = ent;
				if (!((floor(ent->Position.x) == 209) && (floor(ent->Position.y) == 162) && (floor(ent->Position.z) == 59)) && (enti == 0))
				{
					continue;
				}
				if (((enti >= 15) && (enti <= 23)) || ((enti >= 1) && (enti <= 2)) || (enti == 4) || (enti == 5) || (enti == 7) || (enti == 11))
				{
					entity2[enti2] = ent;
					enti2 += 1;
				}
				else if (!((enti == 10) || (enti == 12) || (enti == 24) || (enti == 25)))
				{
					entity2[enti3] = ent;
					enti3 += 1;
				}
				else
				{
					entity2[enti4] = ent;
					enti4 += 1;
				}

				enti += 1;
			}
			for (int isdfds21{ 0 }; isdfds21 < 26; isdfds21++)
			for (auto ent : pEntitySystem->GetAll("RewardCrate")) {
					entity = ent;
					if (shetbox < 15)
						dst1.x = dst1.x + 2;
					else if ((shetbox < 22) && (shetbox2 == 0)) {
						dst1.y = dst1.y + 2;
						dst1.x = dst2.x;
						shetbox = 8;
						shetbox2 = 1;
					}
					else
					{
						dst1.y = dst1.y + 2;
						dst1.x = dst2.x;
						shetbox = 11;
					}
					shetbox += 1;
					entity->SetPosition(dst1);
				}
			}
		}
	}*/
	Render::EndOverlay();
}