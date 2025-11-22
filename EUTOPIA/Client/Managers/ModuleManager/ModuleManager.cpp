#include "ModuleManager.h"
#include "../../Client.h"
#include "Modules/Category/Client/Hud.h"
#include "Modules/Category/Client/ClickGUI.h"

void ModuleManager::init() {
	//Client
//Player
	moduleList.push_back(new BlockReach());
	moduleList.push_back(new Offhand());
	moduleList.push_back(new ChestStealer());
	moduleList.push_back(new Scaffold());

	//Movement
	moduleList.push_back(new Velocity());
	moduleList.push_back(new Jetpack());
	moduleList.push_back(new Fly());
	moduleList.push_back(new NoClip());
	moduleList.push_back(new AirJump());

	//Render
	moduleList.push_back(new ChunkBorders());
	moduleList.push_back(new Fullbright());
	moduleList.push_back(new ItemESP());
	moduleList.push_back(new NameTags());
	moduleList.push_back(new NoHurtCam());
	moduleList.push_back(new NoRender());
	moduleList.push_back(new Swing());

	//MISC
	moduleList.push_back(new NoPacket());
	moduleList.push_back(new Timer());
	moduleList.push_back(new Disabler());
	moduleList.push_back(new DeviceIDSpoofer());

	//CLIENT
	moduleList.push_back(new Interface());
	moduleList.push_back(new ClickGUI());
	moduleList.push_back(new Hud());

	//EXPLOIT
	moduleList.push_back(new AntiInventoryDesync());
	moduleList.push_back(new ClientSideInventory());
	std::sort(moduleList.begin(), moduleList.end(), [](Module* lhs, Module* rhs) {
		return lhs->getModuleName() < rhs->getModuleName();
		});
	getModule<ClickGUI>()->InitClickGUI();
	getModule<Hud>()->setEnabled(true);
}

void ModuleManager::shutdown() {
	for (auto& mod : moduleList) {
		mod->setEnabled(false);
	}
	for (auto& mod : moduleList) {
		delete mod;
		mod = nullptr;
	}
	moduleList.clear();
}

void ModuleManager::onKeyUpdate(int key, bool isDown) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		mod->onKeyUpdate(key, isDown);
	}
}

void ModuleManager::onClientTick() {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onClientTick();
		}
	}
}

void ModuleManager::onNormalTick(LocalPlayer* localPlayer) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onNormalTick(localPlayer);
		}
	}
}

void ModuleManager::onLevelTick(Level* level) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onLevelTick(level);
		}
	}
}

void ModuleManager::onUpdateRotation(LocalPlayer* localPlayer) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onUpdateRotation(localPlayer);
		}
	}
}

void ModuleManager::onSendPacket(Packet* packet) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onSendPacket(packet);
		}
	}
}

void ModuleManager::onReceivePacket(Packet* packet,bool* cancel) {
    if(!Client::isInitialized())
        return;

    for(auto& mod : moduleList) {
        if(mod->isEnabled() || mod->runOnBackground()) {
            mod->onReceivePacket(packet, cancel);
        }
    }
}



void ModuleManager::onRenderActorBefore(Actor* actor,Vec3<float>* camera,Vec3<float>* pos) {
    if(!Client::isInitialized())
        return;

    for(auto& mod : moduleList) {
        if(mod->isEnabled() || mod->runOnBackground()) {
            mod->onRenderActorBefore(actor,camera,pos);
        }
    }
}
void ModuleManager::onRenderActorAfter(Actor* actor) {
    if(!Client::isInitialized())
        return;

    for(auto& mod : moduleList) {
        if(mod->isEnabled() || mod->runOnBackground()) {
            mod->onRenderActorAfter(actor);
        }
    }
}

void ModuleManager::onChestScreen(ContainerScreenController* csc) {
    if(!Client::isInitialized())
        return;

    for(auto& mod : moduleList) {
        if(mod->isEnabled() || mod->runOnBackground()) {
            mod->onChestScreen(csc);
        }
    }
}

void ModuleManager::onD2DRender() {
    if(!Client::isInitialized())
        return;

    for(auto& mod : moduleList) {
        if(mod->isEnabled() || mod->runOnBackground()) {
            mod->onD2DRender();
        }
    }
}

void ModuleManager::onMCRender(MinecraftUIRenderContext* renderCtx) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onMCRender(renderCtx);
		}
	}
}

void ModuleManager::onLevelRender() {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		if (mod->isEnabled() || mod->runOnBackground()) {
			mod->onLevelRender();
		}
	}
}

void ModuleManager::onLoadConfig(void* conf) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		mod->onLoadConfig(conf);
	}
}

void ModuleManager::onSaveConfig(void* conf) {
	if (!Client::isInitialized())
		return;

	for (auto& mod : moduleList) {
		mod->onSaveConfig(conf);
	}
}