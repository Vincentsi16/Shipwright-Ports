#include "SohMenu.h"
#include "soh/Notification/Notification.h"
#include "soh/Enhancements/enhancementTypes.h"
#include "soh/OTRGlobals.h"
#include "UIWidgets.hpp"

namespace SohGui {
extern std::shared_ptr<SohMenu> mSohMenu;
using namespace UIWidgets;

static const std::map<int32_t, const char*> difficultyMap = {
    { 0, "Обычная (1x урон)" },
    { 1, "Повышенная (2x урон)" },
    { 2, "Высокая (4x урон)" },
};

void SohMenu::AddMenuEnhancements() {
    AddMenuEntry("Enhancements", CVAR_SETTING("Menu.EnhancementsSidebarSection"));

    if (!CVarGetInteger(CVAR_ENHANCEMENT("CustomEnhDefaultsApplied"), 0)) {
        CVarSetInteger(CVAR_ENHANCEMENT("CustomEnhDefaultsApplied"), 1);
        CVarSetInteger(CVAR_GENERAL("UseAlternateAssets"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("WidescreenActorCulling"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("DisableLOD"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("DisableDrawDistance"), 2);
        CVarSetInteger(CVAR_ENHANCEMENT("DisableKokiriDrawDistance"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("DpadEquips"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("AssignableTunicsAndBoots"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("DpadNoDropOcarinaInput"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("HookshotableReticle"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("BowReticle"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("TextSpeed"), 5);
        CVarSetInteger(CVAR_ENHANCEMENT("FastChests"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("Autosave"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("RedGanonBlood"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("NewDrops"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("PauseMenuAnimatedLink"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("EquipmentAlwaysVisible"), 1);
        CVarSetInteger(CVAR_ENHANCEMENT("ScaleAdultEquipmentAsChild"), 1);
    }
    WidgetPath path = { "Enhancements", "Graphics", SECTION_COLUMN_1 };
    AddSidebarEntry("Enhancements", "Graphics", 1);
    AddWidget(path, "Дальность прорисовки: %dx", WIDGET_CVAR_SLIDER_INT)
        .CVar(CVAR_ENHANCEMENT("DisableDrawDistance")).RaceDisable(false)
        .Options(IntSliderOptions().Min(1).Max(5).DefaultValue(2).ShowButtons(true).Format(""));
    AddWidget(path, "Улучшенная дальность в Лесу Кокири", WIDGET_CVAR_CHECKBOX)
        .CVar(CVAR_ENHANCEMENT("DisableKokiriDrawDistance")).RaceDisable(false)
        .Options(CheckboxOptions().DefaultValue(true));
    AddWidget(path, "Полоски здоровья врагов", WIDGET_CVAR_CHECKBOX)
        .CVar(CVAR_ENHANCEMENT("EnemyHealthBar")).RaceDisable(false)
        .Options(CheckboxOptions().DefaultValue(false));

    path.sidebarName = "Gameplay";
    AddSidebarEntry("Enhancements", "Gameplay", 1);
    AddWidget(path, "Уровень сложности", WIDGET_CVAR_COMBOBOX)
        .CVar(CVAR_ENHANCEMENT("DamageMult")).RaceDisable(false)
        .Options(ComboboxOptions().ComboMap(difficultyMap).DefaultIndex(0));

    path.sidebarName = "Cheats";
    AddSidebarEntry("Enhancements", "Cheats", 1);
    AddWidget(path, "Бесконечные рупии", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("InfiniteMoney")).RaceDisable(false);
    AddWidget(path, "Бесконечное здоровье", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("InfiniteHealth")).RaceDisable(false);
    AddWidget(path, "Бесконечные боеприпасы", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("InfiniteAmmo")).RaceDisable(false);
    AddWidget(path, "Бесконечная магия", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("InfiniteMagic")).RaceDisable(false);
    AddWidget(path, "Высокий прыжок на L (Moon Jump)", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("MoonJumpOnL")).RaceDisable(false);
    AddWidget(path, "Прохождение сквозь стены (No Clip)", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("NoClip")).RaceDisable(false);
    AddWidget(path, "Предметы без ограничений", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("UnrestrictedItems")).RaceDisable(false);
    AddWidget(path, "Выбитые предметы не исчезают", WIDGET_CVAR_CHECKBOX).CVar(CVAR_CHEAT("DropsDontDespawn")).RaceDisable(false);
}
} // namespace SohGui

extern "C" void enableBetaQuest() {}
extern "C" void disableBetaQuest() {}
