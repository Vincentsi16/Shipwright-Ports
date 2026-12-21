#include "ResolutionEditor.h"
#include <imgui.h>
#include <libultraship/libultraship.h>
#include "soh/SohGui/UIWidgets.hpp"
#include <fast/Fast3dWindow.h>
#include <fast/interpreter.h>
#include "soh/OTRGlobals.h"
#include "soh/SohGui/SohMenu.h"
#include "soh/SohGui/SohGui.hpp"

namespace SohGui {
extern std::shared_ptr<SohMenu> mSohMenu;

std::map<int32_t, const char*> aspectRatioPresetLabels = {
    { 0, "Во весь экран" },
    { 1, "16:9" },
    { 2, "4:3" },
};
const float aspectRatioPresetsX[] = { 0.0f, 16.0f, 4.0f };
const float aspectRatioPresetsY[] = { 0.0f, 9.0f, 3.0f };

const char* pixelCountPresetLabels[] = {
    "Оригинал N64 (240p)",
    "480p",
    "540p",
    "720p",
    "900p",
    "1080p",
    "1440p"
};
const int pixelCountPresets[] = { 240, 480, 540, 720, 900, 1080, 1440 };

static int32_t item_aspectRatio = 0;
static int32_t item_pixelCount = 5;

using namespace UIWidgets;

void RegisterResolutionWidgets() {
    WidgetPath path = { "Graphics", "Graphics Options", SECTION_COLUMN_1 };

    mSohMenu->AddWidget(path, "Разрешение рендера", WIDGET_CUSTOM)
        .RaceDisable(false)
        .CustomFunction([](WidgetInfo& info) {
            UIWidgets::PushStyleCombobox(THEME_COLOR);
            if (UIWidgets::Combo("Разрешение рендера", &item_pixelCount, pixelCountPresetLabels,
                                 IM_ARRAYSIZE(pixelCountPresetLabels))) {
                int32_t verticalPixelCount = pixelCountPresets[item_pixelCount];
                CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".Enabled", 1);
                CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".VerticalResolutionToggle", 1);
                CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".VerticalPixelCount", verticalPixelCount);
                CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".UIComboItem.PixelCount", item_pixelCount);
                Ship::Context::GetInstance()->GetWindow()->GetGui()->SaveConsoleVariablesNextFrame();
            }
            UIWidgets::PopStyleCombobox();
        });

    mSohMenu->AddWidget(path, "Формат экрана", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_PREFIX_ADVANCED_RESOLUTION ".UIComboItem.AspectRatio")
        .RaceDisable(false)
        .Callback([](WidgetInfo& info) {
            item_aspectRatio = CVarGetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".UIComboItem.AspectRatio", 0);
            if (item_aspectRatio < 0 || item_aspectRatio > 2) item_aspectRatio = 0;
            CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".Enabled", 1);
            CVarSetFloat(CVAR_PREFIX_ADVANCED_RESOLUTION ".AspectRatioX", aspectRatioPresetsX[item_aspectRatio]);
            CVarSetFloat(CVAR_PREFIX_ADVANCED_RESOLUTION ".AspectRatioY", aspectRatioPresetsY[item_aspectRatio]);
            Ship::Context::GetInstance()->GetWindow()->GetGui()->SaveConsoleVariablesNextFrame();
        })
        .Options(ComboboxOptions().ComboMap(aspectRatioPresetLabels).DefaultIndex(0));
}

void UpdateResolutionVars() {
}

void InitResolutionVars() {
    item_aspectRatio = CVarGetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".UIComboItem.AspectRatio", 0);
    if (item_aspectRatio < 0 || item_aspectRatio > 2) item_aspectRatio = 0;
    item_pixelCount = CVarGetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".UIComboItem.PixelCount", 5);
    if (item_pixelCount < 0 || item_pixelCount >= IM_ARRAYSIZE(pixelCountPresets)) item_pixelCount = 5;

    CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".Enabled", 1);
    CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".VerticalResolutionToggle", 1);
    CVarSetInteger(CVAR_PREFIX_ADVANCED_RESOLUTION ".VerticalPixelCount", pixelCountPresets[item_pixelCount]);
    CVarSetFloat(CVAR_PREFIX_ADVANCED_RESOLUTION ".AspectRatioX", aspectRatioPresetsX[item_aspectRatio]);
    CVarSetFloat(CVAR_PREFIX_ADVANCED_RESOLUTION ".AspectRatioY", aspectRatioPresetsY[item_aspectRatio]);
}

bool IsDroppingFrames() {
    const short targetFPS = OTRGlobals::Instance->GetInterpolationFPS();
    const float threshold = targetFPS / 20.0f + 4.1f;
    return ImGui::GetIO().Framerate < targetFPS - threshold;
}

static RegisterMenuInitFunc menuInitFunc(RegisterResolutionWidgets);
} // namespace SohGui
