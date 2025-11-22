#pragma once
#include "../../ModuleBase/Module.h"
#include "../../Utils/ColorUtil.h"

class Interface : public Module {
public:
	EnumSetting* fontEnumSetting = nullptr;
	int fontMode = 1;
	int fontSize = 25;
	bool italic = false;
	bool shadow = false;

	UIColor mainColor = UIColor(255, 178, 127, 255);
	UIColor midColor = UIColor(255, 211, 188, 255);
	int modeValue = 0;
	float seconds = 3.f;
	float saturation = 1.f;
	float brightness = 1.f;
	float openDuration = 0.f;
	int seperation = 100;

	Interface();
	std::string getSelectedFont();
	inline int getSeperationValue() { return this->seperation; }
	inline UIColor getColor(int index = 0) {
		if (modeValue == 1) return ColorUtil::getRainbowColor(seconds, saturation, brightness, index);
		if (modeValue == 2) return ColorUtil::getWaveColor(mainColor, midColor, index);
		return this->mainColor;
	}
	bool isEnabled() override;
	void setEnabled(bool enabled) override;
	bool isVisible() override;
};
