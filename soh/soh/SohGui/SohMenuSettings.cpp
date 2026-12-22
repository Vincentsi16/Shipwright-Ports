#include "SohMenu.h"
#include "soh/Notification/Notification.h"
#include "soh/Enhancements/enhancementTypes.h"
#include "soh/OTRGlobals.h"
#include "soh/GameVersions.h"
#include "soh/ResourceManagerHelpers.h"
#include "UIWidgets.hpp"
#include <algorithm>
#include <spdlog/fmt/fmt.h>
#if defined(__ANDROID__)
#include <jni.h>
#include <SDL2/SDL.h>
#endif

extern "C" {
#include "include/z64audio.h"
#include "variables.h"
}

namespace SohGui {
extern std::shared_ptr<SohMenu> mSohMenu;
using namespace UIWidgets;

static const std::map<int32_t, const char*> textureFilteringMap = {
    { Fast::FILTER_THREE_POINT, "Three-Point (N64)" },
    { Fast::FILTER_LINEAR, "Линейная" },
    { Fast::FILTER_NONE, "Без сглаживания" },
};

static const std::map<int32_t, const char*> fpsPresetMap = {
    { 20, "20 FPS (Оригинал N64)" },
    { 30, "30 FPS" },
    { 60, "60 FPS (Плавный)" },
};

static const std::map<int32_t, const char*> cameraModeMap = {
    { 0, "Свайп по экрану" },
    { 1, "Правый стик" },
};

static const std::map<int32_t, const char*> bootSequenceLabels = {
    { BOOTSEQUENCE_AUTHENTIC, "Пропустить лого" },
    { BOOTSEQUENCE_DEFAULT, "Лого Ship of Harkinian" },
};
#if defined(__ANDROID__)
static void CallAndroidVoidMethod(const char* methodName) {
    JNIEnv* env = (JNIEnv*)SDL_AndroidGetJNIEnv();
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (env == nullptr || activity == nullptr) return;
    jclass activityClass = env->GetObjectClass(activity);
    if (activityClass != nullptr) {
        jmethodID method = env->GetMethodID(activityClass, methodName, "()V");
        if (method != nullptr) env->CallVoidMethod(activity, method);
        env->DeleteLocalRef(activityClass);
    }
    env->DeleteLocalRef(activity);
}

static void CallAndroidBoolMethod(const char* methodName, bool value) {
    JNIEnv* env = (JNIEnv*)SDL_AndroidGetJNIEnv();
    jobject activity = (jobject)SDL_AndroidGetActivity();
    if (env == nullptr || activity == nullptr) return;
    jclass activityClass = env->GetObjectClass(activity);
    if (activityClass != nullptr) {
        jmethodID method = env->GetMethodID(activityClass, methodName, "(Z)V");
        if (method != nullptr) env->CallVoidMethod(activity, method, value ? JNI_TRUE : JNI_FALSE);
        env->DeleteLocalRef(activityClass);
    }
    env->DeleteLocalRef(activity);
}
#endif

static void ApplyAllInvertY(bool invert) {
    int val = invert ? 1 : 0;
    CVarSetInteger(CVAR_SETTING("FreeLook.InvertYAxis"), val);
    CVarSetInteger(CVAR_SETTING("Controls.InvertAimingYAxis"), val);
    CVarSetInteger(CVAR_SETTING("Controls.InvertShieldAimingYAxis"), val);
    CVarSetInteger(CVAR_SETTING("Controls.InvertZAimingYAxis"), val);
    CVarSetInteger(CVAR_SETTING("FreeLook.InvertXAxis"), 0);
    CVarSetInteger(CVAR_SETTING("Controls.InvertAimingXAxis"), 0);
    CVarSetInteger(CVAR_SETTING("Controls.InvertShieldAimingXAxis"), 0);
}

static void ApplyUnifiedSensitivity(float sens) {
    CVarSetFloat(CVAR_SETTING("FreeLook.CameraSensitivity.X"), sens);
    CVarSetFloat(CVAR_SETTING("FreeLook.CameraSensitivity.Y"), sens);
    CVarSetInteger(CVAR_SETTING("FirstPersonCameraSensitivity.Enabled"), 1);
    CVarSetFloat(CVAR_SETTING("FirstPersonCameraSensitivity.X"), sens);
    CVarSetFloat(CVAR_SETTING("FirstPersonCameraSensitivity.Y"), sens);
}
void SohMenu::AddMenuSettings() {
    AddMenuEntry("Settings", CVAR_SETTING("Menu.SettingsSidebarSection"));

    if (!CVarGetInteger(CVAR_SETTING("CustomDefaultsApplied"), 0)) {
        CVarSetInteger(CVAR_SETTING("CustomDefaultsApplied"), 1);
        CVarSetInteger(CVAR_SETTING("InterpolationFPS"), 60);
        CVarSetInteger(CVAR_SETTING("BootSequence"), BOOTSEQUENCE_AUTHENTIC);
        CVarSetInteger(CVAR_SETTING("FreeLook.Enabled"), 1);
        CVarSetInteger(CVAR_SETTING("Controls.RightStickAim"), 1);
        CVarSetInteger(CVAR_SETTING("DPadOnPause"), 1);
        CVarSetInteger(CVAR_SETTING("DpadHoldChange"), 1);
        CVarSetInteger(CVAR_SETTING("CustomOcarina.Dpad"), 1);
        CVarSetFloat(CVAR_SETTING("FreeLook.MaxCameraDistance"), 250.0f);
        ApplyAllInvertY(false);
        ApplyUnifiedSensitivity(1.0f);
    }

    WidgetPath path = { "Settings", "Graphics Options", SECTION_COLUMN_1 };
    AddSidebarEntry("Settings", "Graphics Options", 1);
    AddWidget(path, "Частота кадров (FPS)", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_SETTING("InterpolationFPS")).RaceDisable(false)
        .Options(ComboboxOptions().ComboMap(fpsPresetMap).DefaultIndex(60));
    AddWidget(path, "Фильтрация текстур", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_TEXTURE_FILTER).RaceDisable(false)
        .Options(ComboboxOptions().ComboMap(textureFilteringMap).DefaultIndex(Fast::FILTER_THREE_POINT));

    path.sidebarName = "Audio";
    AddSidebarEntry("Settings", "Audio", 1);
    AddWidget(path, "Общая громкость: %d %%", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_SETTING("Volume.Master")).RaceDisable(false)
        .Options(IntSliderOptions().Min(0).Max(100).DefaultValue(100).ShowButtons(true).Format(""));
    AddWidget(path, "Основная музыка: %d %%", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_SETTING("Volume.MainMusic")).RaceDisable(false)
        .Options(IntSliderOptions().Min(0).Max(100).DefaultValue(100).ShowButtons(true).Format(""))
        .Callback([](WidgetInfo& info) { Audio_SetGameVolume(SEQ_PLAYER_BGM_MAIN, CVarGetInteger(CVAR_SETTING("Volume.MainMusic"), 100) / 100.0f); });
    AddWidget(path, "Фоновая музыка: %d %%", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_SETTING("Volume.SubMusic")).RaceDisable(false)
        .Options(IntSliderOptions().Min(0).Max(100).DefaultValue(100).ShowButtons(true).Format(""))
        .Callback([](WidgetInfo& info) { Audio_SetGameVolume(SEQ_PLAYER_BGM_SUB, CVarGetInteger(CVAR_SETTING("Volume.SubMusic"), 100) / 100.0f); });
    AddWidget(path, "Фанфары: %d %%", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_SETTING("Volume.Fanfare")).RaceDisable(false)
        .Options(IntSliderOptions().Min(0).Max(100).DefaultValue(100).ShowButtons(true).Format(""))
        .Callback([](WidgetInfo& info) { Audio_SetGameVolume(SEQ_PLAYER_FANFARE, CVarGetInteger(CVAR_SETTING("Volume.Fanfare"), 100) / 100.0f); });
    AddWidget(path, "Звуковые эффекты: %d %%", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_SETTING("Volume.SFX")).RaceDisable(false)
        .Options(IntSliderOptions().Min(0).Max(100).DefaultValue(100).ShowButtons(true).Format(""))
        .Callback([](WidgetInfo& info) { Audio_SetGameVolume(SEQ_PLAYER_SFX, CVarGetInteger(CVAR_SETTING("Volume.SFX"), 100) / 100.0f); });
    path.sidebarName = "Controls";
    AddSidebarEntry("Settings", "Controls", 1);
#if defined(__ANDROID__)
    AddWidget(path, "Настроить сенсорные кнопки", WIDGET_BUTTON).RaceDisable(false)
        .Callback([](WidgetInfo& info) { mSohMenu->Hide(); CallAndroidVoidMethod("openTouchEditorFromNative"); });
    AddWidget(path, "Свободная камера и прицел", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_SETTING("TouchControls.RightStickMode")).RaceDisable(false)
        .Callback([](WidgetInfo& info) { CallAndroidBoolMethod("setRightStickModeFromNative", CVarGetInteger(CVAR_SETTING("TouchControls.RightStickMode"), 1) != 0); })
        .Options(ComboboxOptions().ComboMap(cameraModeMap).DefaultIndex(1));
    AddWidget(path, "Плавающий левый стик", WIDGET_CVAR_CHECKBOX)
        .CVar(CVAR_SETTING("TouchControls.FloatingLeftStick")).RaceDisable(false)
        .Callback([](WidgetInfo& info) { CallAndroidBoolMethod("setTouchLeftStickFloatingFromNative", CVarGetInteger(CVAR_SETTING("TouchControls.FloatingLeftStick"), 1) != 0); })
        .Options(CheckboxOptions().DefaultValue(true));
    CallAndroidBoolMethod("setRightStickModeFromNative", CVarGetInteger(CVAR_SETTING("TouchControls.RightStickMode"), 1) != 0);
    CallAndroidBoolMethod("setTouchLeftStickFloatingFromNative", CVarGetInteger(CVAR_SETTING("TouchControls.FloatingLeftStick"), 1) != 0);
#endif
    AddWidget(path, "Чувствительность камеры и прицела: %.2f", WIDGET_CVAR_SLIDER_FLOAT)
        .CVar(CVAR_SETTING("Custom.UnifiedSensitivity")).RaceDisable(false)
        .Callback([](WidgetInfo& info) { ApplyUnifiedSensitivity(CVarGetFloat(CVAR_SETTING("Custom.UnifiedSensitivity"), 1.0f)); })
        .Options(FloatSliderOptions().Min(0.2f).Max(3.0f).Step(0.05f).DefaultValue(1.0f).ShowButtons(true));
    AddWidget(path, "Дистанция камеры: %.0f", WIDGET_CVAR_SLIDER_FLOAT)
        .CVar(CVAR_SETTING("FreeLook.MaxCameraDistance")).RaceDisable(false)
        .Options(FloatSliderOptions().Min(150.0f).Max(450.0f).Step(10.0f).DefaultValue(250.0f).ShowButtons(true));
    AddWidget(path, "Инверсия камеры и прицела (верт.)", WIDGET_CVAR_CHECKBOX)
        .CVar(CVAR_SETTING("Custom.UnifiedInvertY")).RaceDisable(false)
        .Callback([](WidgetInfo& info) { ApplyAllInvertY(CVarGetInteger(CVAR_SETTING("Custom.UnifiedInvertY"), 0) != 0); })
        .Options(CheckboxOptions().DefaultValue(false));
    AddWidget(path, "Отключить автоцентрирование камеры", WIDGET_CVAR_CHECKBOX)
        .CVar(CVAR_SETTING("A11yDisableIdleCam")).RaceDisable(false).Options(CheckboxOptions().DefaultValue(false));

    path.sidebarName = "General";
    AddSidebarEntry("Settings", "General", 1);
    AddWidget(path, "Заставка при запуске", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_SETTING("BootSequence")).RaceDisable(false)
        .Options(ComboboxOptions().ComboMap(bootSequenceLabels).DefaultIndex(BOOTSEQUENCE_AUTHENTIC));
}
} // namespace SohGui

namespace SohGui {
void SohMenu::UpdateLanguageMap(std::map<int, const char*>& languageMap) {}
}
