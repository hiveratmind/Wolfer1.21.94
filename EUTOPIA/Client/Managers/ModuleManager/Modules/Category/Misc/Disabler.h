#pragma once
#include "../../ModuleBase/Module.h"

class Disabler : public Module {
private:
    int mode = 0;
public:

    Disabler() : Module("Disabler", "Bypass server anticheats", Category::MISC) {
        registerSetting(new EnumSetting("Mode", "Disabler mode", { "Aternos", "Geyser", "Lifeboat" }, &mode, 0));
    }

    void onNormalTick(LocalPlayer* localPlayer) override {
        if (mode == 1)
            localPlayer->getlevel()->getHitResult()->type = HitResultType::AIR;

        if (mode == 0)
            localPlayer->setStatusFlag(ActorFlags::Canfly, true);
    }

    void onSendPacket(Packet* packet) override {
        if (!packet) return;

        if (mode == 0) {
            if (packet->getId() == PacketID::MovePlayer) {
                auto mpp = static_cast<MovePlayerPacket*>(packet);
                mpp->mPos.y += 0.001f;
            }
            if (packet->getId() == PacketID::PlayerAuthInput) {
                auto paip = static_cast<PlayerAuthInputPacket*>(packet);
                paip->mInputData |= AuthInputAction::START_GLIDING;
            }
        }

        if (mode == 2) {
            if (packet->getId() == PacketID::PlayerAuthInput) {
                auto paip = static_cast<PlayerAuthInputPacket*>(packet);
                paip->mClientTick = 0;
            }
            if (packet->getId() == PacketID::MovePlayer) {
                auto mpp = static_cast<MovePlayerPacket*>(packet);
                mpp->mPlayerID = 0;
                mpp->mTick = 0;
            }
        }
    }

    std::string getModeText() override {
        switch (mode) {
        case 0: return "Aternos";
        case 1: return "Guyser";
        case 2: return "Lifeboat";
        default: return "Unknown";
        }
    }
};