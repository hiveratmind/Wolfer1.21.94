#include "Interface.h"

Interface::Interface() : Module("Interface", "Font and color settings for client", Category::CLIENT) {
fontEnumSetting = (EnumSetting*)registerSetting(new EnumSetting(
    "Font",
    "fonts",
    { "Arial", "Verdana", "Tahoma" },
    &fontMode,
    2
));
	registerSetting(new SliderSetting<int>("FontSize", "NULL", &fontSize, 25, 20, 30));
	registerSetting(new BoolSetting("Italic", "NULL", &italic, false));
	registerSetting(new BoolSetting("Shadow", "NULL", &shadow, true));

	registerSetting(new EnumSetting("ColorMode", "change colors mode", { "Single", "RGB", "Wave" }, &modeValue, 1));
	registerSetting(new SliderSetting<float>("Seconds", "changes rainbow speed.", &seconds, 5.f, 1.f, 10.f));
	registerSetting(new SliderSetting<float>("Saturation", "changes rainbow saturation.", &saturation, 1.f, 0.f, 1.f));
	registerSetting(new SliderSetting<float>("Brightness", "changes rainbow brightness.", &brightness, 1.f, 0.f, 1.f));
	registerSetting(new SliderSetting<int>("Seperation", "changes seperation.", &seperation, 125, 0, 255));
	registerSetting(new ColorSetting("Start color", "null", &mainColor, UIColor(125, 140, 255), true));
	registerSetting(new ColorSetting("End color", "null", &midColor, UIColor(100, 115, 235)));
}

bool Interface::isEnabled() {
	return true;
}

void Interface::setEnabled(bool enabled) {
}

bool Interface::isVisible() {
	return false;
}

std::string Interface::getSelectedFont() {
	return fontEnumSetting->enumList[fontMode];
}
