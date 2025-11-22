#pragma once
#include "../../ModuleBase/Module.h"

class AirJump : public Module {
public:
    AirJump() : Module("AirJump", "Allow you to jump in the air", Category::MOVEMENT) {}

    void onLevelTick(Level* level) override {
        LocalPlayer* localPlayer = GI::getLocalPlayer();
        if (localPlayer) {
            localPlayer->setOnGround(true);
        }
    }
};