#pragma once
#include "Modules/ModuleBase/Module.h"

//Player
#include "Modules/Category/Player/BlockReach.h"
#include "Modules/Category/Player/Offhand.h"
#include "Modules/Category/Player/ChestStealer.h"
#include "Modules/Category/Player/Scaffold.h"

//Movement
#include "Modules/Category/Movement/Velocity.h"
#include "Modules/Category/Movement/Jetpack.h"
#include "Modules/Category/Movement/Fly.h"
#include "Modules/Category/Movement/Noclip.h"
#include "Modules/Category/Movement/Airjump.h"

//Render
#include "Modules/Category/Render/ChunkBorders.h"
#include "Modules/Category/Render/FullBright.h"
#include "Modules/Category/Render/ItemESP.h"
#include "Modules/Category/Render/Nametags.h"
#include "Modules/Category/Render/nohurtcam.h"
#include "Modules/Category/Render/norender.h"
#include "Modules/Category/Render/swing.h"

//MISC
#include "Modules/Category/Misc/NoPacket.h"
#include "Modules/Category/Misc/Timer.h"
#include "Modules/Category/Misc/Disabler.h"
#include "Modules/Category/Misc/DeviceIDSpoofer.h"

//CLIENT
#include "Modules/Category/Client/Interface.h"

//EXPLOIT
#include "Modules/Category/Exploit/AntiInventoryDesync.h"
#include "Modules/Category/Exploit/ClientSideInventory.h"

class ModuleManager {
public:
	static inline std::vector<Module*> moduleList;

	static void init();
	static void shutdown();

	template <typename TRet>
	static TRet* getModule() {
		for (Module* mod : moduleList) {
			TRet* result = dynamic_cast<TRet*>(mod);
			if (result == nullptr)
				continue;
			return result;
		}
		return nullptr;
	}

	static void onKeyUpdate(int key, bool isDown);
	static void onClientTick();
	static void onNormalTick(LocalPlayer* localPlayer);
	static void onLevelTick(Level* level);
	static void onUpdateRotation(LocalPlayer* localPlayer);
	static void onSendPacket(Packet* packet);
    static void onReceivePacket(Packet* packet,bool*cancel);
	static void onD2DRender();
	static void onMCRender(MinecraftUIRenderContext* renderCtx);
	static void onLevelRender();
    static void onRenderActorBefore(Actor* actor, Vec3<float> *camera, Vec3<float> *pos);
    static void onRenderActorAfter(Actor* actor);
    static void onChestScreen(ContainerScreenController* csc);
	static void onLoadConfig(void* conf);
	static void onSaveConfig(void* conf);
};
