#pragma once
#include "../../ModuleBase/Module.h"
#include <Minecraft/InvUtil.h>

class Offhand : public Module {
private:
    int itemMode = 0;
    EnumSetting* itemModeEnum = nullptr;

public:
    Offhand() : Module("Offhand", "Automatically puts totems/shields into your offhand", Category::PLAYER) {
        itemModeEnum = (EnumSetting*)registerSetting(new EnumSetting("Item", "Item to switch ", { "Totem", "Shield" }, &itemMode, 0));
    }

    std::string getModeText() override {
        return itemModeEnum->enumList[itemMode];
    }

    void onNormalTick(LocalPlayer* localPlayer) override {

        if (localPlayer->getOffhandSlot()->mItem.get() != nullptr)
            return;

        uint16_t ItemID = (itemMode == 0) ? 584 : 362;

        Container* inventory = InvUtil::getInventory();

        for (int i = 0; i < 36; i++) {
            ItemStack* itemStack = inventory->getItem(i);
            Item* item = itemStack->mItem.get();
            if (item != nullptr && item->mItemId == ItemID) {
                localPlayer->setOffhandSlot(itemStack);
                inventory->removeItem(i, 1);
                break;
            }
        }
    }
};