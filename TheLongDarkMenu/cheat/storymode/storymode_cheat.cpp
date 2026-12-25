#include "storymode_cheat.h"

#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <shellapi.h>

#include <vector>
#include <map>

#include "haxsdk/third_party/detours/x64/detours.h"
#include "haxsdk/third_party/imgui/imgui.h"
#include "haxsdk/haxsdk.h"

#include "cheat/widgets.h"
#include "cheat/scale.h"

// Fonts
#include "fonts/Hack_Compressed.h"
#include "fonts/Rubik_Regular.ttf.h"

// Images
#include "resource.h"
#include "cheat/locales.h"

#define COMMA ,

/*--------------------------------------------------------------------------
 [SECTION] FORWARD DECLARATIONS OF GAME CLASSES
--------------------------------------------------------------------------*/
namespace StoryMode {
struct                              AsyncOperationHandle;
struct                              BaseAi;
struct                              BaseAiManager;
struct                              BlueprintData;
struct                              BlueprintManager;
struct                              BodyHarvest;
struct                              ClothingItem;
struct                              Condition;
struct                              ConsoleManager;
struct                              Fatigue;
struct                              Fire;
struct                              FlareItem;
struct                              Freezing;
struct                              GameManager;
struct                              GearItem;
struct                              GearItemData;
struct                              GearItemObject;
struct                              GunItem;
struct                              Hunger;
struct                              IceCrackingManager;
struct                              IceCrackingTrigger;
struct                              Inventory;
struct                              LocalizedString;
struct                              Panel_Map;
struct                              PlayerManager;
struct                              PlayerMovement;
struct                              Resources;
struct                              Skill;
struct                              SkillsManager;
struct                              Thirst;
struct                              TimedHoldInteraction;
struct                              TorchItem;
struct                              uConsole;
struct                              vp_FPSPlayer;
struct                              vp_FPSShooter;
struct                              vp_FPSWeapon;
struct                              Weather;
struct                              WeatherTransition;

/*--------------------------------------------------------------------------
 [SECTION] FORWARD DECLARATIONS OF USER CLASSES
--------------------------------------------------------------------------*/
struct                              Affliction;
struct                              SpawnAnimal;

template <typename T>
struct MethodWrapper {
    MethodWrapper() = default;
    MethodWrapper(Method base) : m_base(base), m_ptr((T)base.m_ptr), m_hookOrig((T)base.m_ptr) {}
public:
    Method                          m_base;
    T                               m_ptr;
    T                               m_hookOrig;
};

/*--------------------------------------------------------------------------
 [SECTION] DECLARATION OF GAME DATA
--------------------------------------------------------------------------*/
#define HAX_STATIC_FIELD(c, t, f, a, ns, cn, fn) static t* c ## __ ## f
#define HAX_FIELD(c, t, f, a, ns, cn, fn) static int c ## __ ## f;
#define HAX_METHOD(c, r, m, p, a, ns, cn, mn, s) static MethodWrapper<r(*)p> c ## __ ## m;
#include "storymode_game_data.h"

/*--------------------------------------------------------------------------
 [SECTION] GLOBAL VARIABLES
--------------------------------------------------------------------------*/
static ImFont*                      g_espFont;
static HaxTexture                   g_boostyLink;
static HaxTexture                   g_discordLink;
static HaxTexture                   g_patreonLink;
static HaxTexture                   g_patreonWM;
static HaxTexture                   g_boostyWM;
static std::pair<const char*, int>  g_hotkeys[3] = {
    std::make_pair("~", VK_OEM_3),
    std::make_pair("F1", VK_F1),
    std::make_pair("Insert", VK_INSERT)
};

static bool                         g_animalEsp = false;
static bool                         g_bodynofreeze = false;
static bool                         g_consoleEnabled = false;
static int                          g_curKey = 0;
static bool                         g_infAmmo = false;
static bool                         g_infFire = false;
static bool                         g_infFlare = false;
static bool                         g_infStamina = false;
static bool                         g_infTorch = false;
static bool                         g_instantCraft = false;
static bool                         g_instantOpen = false;
static bool                         g_itemsDontDegrade = false;
static bool                         g_lightActive = false;
static bool                         g_lockTemp = false;
static bool                         g_maxHealth = false;
static bool                         g_maxTemp = false;
static bool                         g_neverJam = false;
static bool                         g_noCrackingIce = false;
static bool                         g_noFallDamage = false;
static bool                         g_noFatigue = false;
static bool                         g_noHunger = false;
static bool                         g_noThirst = false;
static bool                         g_noWet = false;
static bool                         g_ohk = false;
static bool                         g_revRecoil = false;
static bool                         g_shouldAddAllGear = false;
static bool                         g_shouldAddBearspear = false;
static bool                         g_shouldAddBow = false;
static bool                         g_shouldAddFlaregun = false;
static bool                         g_shouldAddRevolver = false;
static bool                         g_shouldAddRifle = false;
static bool                         g_shouldEnterFly = false;
static bool                         g_shouldFixInventory = false;
static bool                         g_shouldInstantiateConsole = true;
static bool                         g_shouldRevealMap = false;
static bool                         g_shouldSave = false;
static bool                         g_shouldSetupConsole = true;
static bool                         g_shouldSetWeather = false;
static bool                         g_shouldUnlockAch = false;
static bool                         g_shouldUnlockBadges = false;
static bool                         g_shouldUnlockBlueprints = false;
static bool                         g_shouldUnlockFeats = false;
static float                        g_speedMult = 1.f;
static GearItem*                    g_pGearToGive = nullptr;
static int                          g_curAffliction = 0;
static int                          g_curAnimal = 0;
static int                          g_curWeather = 0;
static int32_t                      g_pointsToUpgrade = 0;
static Skill*                       g_pSkillToUpgrade = nullptr;
static std::map<std::string, GearItem*>    g_AllGear;
static std::map<std::string, int32_t>      g_Keys;
static std::vector<Affliction>      g_afflictions;
static std::vector<SpawnAnimal>     g_spawnAnimals;
static std::vector<std::string>     g_weatherNames;
static Unity::GameObject*           g_pLightGo = nullptr;

/*--------------------------------------------------------------------------
 [SECTION] FORWARD DECLARATION OF USER FUNCTIONS
--------------------------------------------------------------------------*/
static bool                         IsInGame();
static void                         AddLightToPlayer(vp_FPSPlayer* pPlayer, Unity::GameObject*& g_pLightGo, bool g_lightActive);
static void                         AddEspText(const char* text, const ImVec2& pos, ImU32 col);
static void                         FixItemsFromInventory();
static void                         HelpMarker(const char* desc);
static void                         ParseGameGear();
static void                         ParseWeather();
static void                         ParseKeys();
static bool                         PremiumButton(const char* label, bool enabled, HaxTexture& watermark);
static bool                         PremiumCheckbox(const char* label, bool* pFlag, bool condition, HaxTexture& watermark);
static void                         RenderGearTab(bool inGame);
static void                         RenderMiscTab(bool inGame);
static void                         RenderPlayerTab(bool inGame);
static void                         RenderWorldTab(bool inGame);

/*--------------------------------------------------------------------------
 [SECTION] FORWARD DECLARATION OF HOOKS
--------------------------------------------------------------------------*/
static bool                         Hooked_BasicMenu__AcceptInput(void* __this);
static bool                         Hooked_GameManager__ControlsLocked();
static float                        Hooked_PlayerMovement__GetBodyCarryMovementMultiplier(PlayerMovement* __this);
static float                        Hooked_Skill_Revolver__GetRecoilScale(void* __this);
static void                         Hooked_BaseAi__ApplyDamage(void* __this, float damage, float bleedOutMintues, int32_t damageSource, void* collider);
static void                         Hooked_BodyHarvest__MaybeFreeze(BodyHarvest* __this, float hours);
static void                         Hooked_ClothingItem__IncreaseWetnessPercent(ClothingItem* __this, float wetnessPercentIncrease);
static void                         Hooked_Condition__AddHealth(Condition* __this, float hp, int32_t cause, bool showHPonHUD);
static void                         Hooked_CraftingOperation__StartCrafting(void* __this, void* context, void* craftingLocation, void* blueprintData, void* workInProgress, 
                                                                            float realTimeCraftingDuration, float hoursToSpendCrafting, void* tool, int32_t targetQuantity);
static void                         Hooked_FallDamage__ApplyFallDamage(void* __this, float height, float damageOverride);
static void                         Hooked_Fatigue__AddFatigue(Fatigue* __this, float fatigueValue, int32_t flags);
static void                         Hooked_Fire__Update(Fire* __this);
static void                         Hooked_FlareItem__Update(FlareItem* __this);
static void                         Hooked_Freezing__UpdateFreezingStatus(Freezing* __this);
static void                         Hooked_GameManager__Update(GameManager* __this);
static void                         Hooked_GearItem__Degrade(GearItem* __this, float hp);
static void                         Hooked_GunItem__RemoveNextFromClip(GunItem* __this);
static void                         Hooked_Hunger__UpdateCalorieReserves(Hunger* __this);
static void                         Hooked_IceCrackingManager__Update(IceCrackingManager* __this);
static void                         Hooked_InputManager__ProcessInput(void* context);
static void                         Hooked_Inventory__Update(Inventory* __this);
static void                         Hooked_PlayerManager__Update(PlayerManager* __this);
static void                         Hooked_PlayerMovement__AddSprintStamina(PlayerMovement* __this, float stamina);
static void                         Hooked_Thirst__Update(Thirst* __this);
static bool                         Hooked_TimedHoldInteraction__PerformHold(TimedHoldInteraction* __this);
static void                         Hooked_TorchItem__Update(TorchItem* __this);
static void                         Hooked_WeatherTransition__Update(void* __this);
static void                         Hooked_vp_FPSPlayer__Start(vp_FPSPlayer* __this);
static void                         Hooked_vp_FPSShooter__Fire(vp_FPSShooter* __this);

/*--------------------------------------------------------------------------
 [SECTION] DEFINITION OF GAME CLASSES
--------------------------------------------------------------------------*/ 
#define FIELD(c, t, f) t& f() { return *(t*)((char*)this + c ## __ ## f); }
#define STATIC_FIELD(c, t, f) static t& f() { return *c ## __ ## f; }

struct AsyncOperationHandle {
    void*                                       m_InternalOp;
    int32_t                                     m_Version;
    void*                                       m_LocationName;
};

struct BaseAi : Unity::Behaviour {
    FIELD(BaseAi, int32_t,                      m_CurrentMode);
    FIELD(BaseAi, int32_t,                      m_AiType);
    FIELD(BaseAi, System::String*,              m_DisplayName);
};

struct BaseAiManager {
    STATIC_FIELD(BaseAiManager, System::List<BaseAi*>*, m_BaseAis);
};

struct BlueprintData {
    FIELD(BlueprintData, System::Array<void*>*, m_RequiredGear);
    FIELD(BlueprintData, System::Array<void*>*, m_RequiredLiquid);
    FIELD(BlueprintData, System::Array<void*>*, m_RequiredPowder);
    FIELD(BlueprintData, void*,                 m_RequiredTool);
    FIELD(BlueprintData, bool,                  m_RequiresLight);
    FIELD(BlueprintData, bool,                  m_RequiresLitFire);
    FIELD(BlueprintData, bool,                  m_IgnoreLockInSurvival);
    FIELD(BlueprintData, bool,                  m_Locked);
    FIELD(BlueprintData, bool,                  m_UsesPhoto);
    FIELD(BlueprintData, int32_t,               m_RequiredCraftingLocation);
    FIELD(BlueprintData, int32_t,               m_DurationMinutes);
};

struct BlueprintManager {
    STATIC_FIELD(BlueprintManager, BlueprintManager*, s_Instance);
public:
    FIELD(BlueprintManager, System::List<BlueprintData*>*, m_AllBlueprints);
};

struct BodyHarvest {
    FIELD(BodyHarvest, float,                   m_PercentFrozen);
};

struct ClothingItem {
    FIELD(ClothingItem, float,                  m_PercentWet);
    FIELD(ClothingItem, float,                  m_PercentFrozen);
};

struct Condition {
    FIELD(Condition, float,                     m_CurrentHP);
    FIELD(Condition, float,                     m_MaxHP);
};

struct ConsoleManager {
    STATIC_FIELD(ConsoleManager, System::Dictionary<System::String* COMMA System::String*>*, m_SearchStringToGearNames)
};

struct Fatigue {
    FIELD(Fatigue, float,                       m_CurrentFatigue);
};

struct Fire {
    FIELD(Fire, float,                          m_ElapsedOnTODSeconds);
    FIELD(Fire, float,                          m_ElapsedOnTODSecondsUnmodified);
};

struct FlareItem {
    FIELD(FlareItem, float,                     m_ElapsedBurnMinutes);
};

struct Freezing {
    FIELD(Freezing, float,                      m_CurrentFreezing);
};

struct GameManager : Unity::Component 
{
    STATIC_FIELD(GameManager, Unity::GameObject*, m_PlayerObject);
    STATIC_FIELD(GameManager, PlayerManager*,   m_PlayerManager);
    STATIC_FIELD(GameManager, vp_FPSPlayer*,    m_vpFPSPlayer);
    STATIC_FIELD(GameManager, SkillsManager*,   m_SkillsManager);
    STATIC_FIELD(GameManager, Inventory*,       m_Inventory);
    STATIC_FIELD(GameManager, Weather*,         m_Weather);
    STATIC_FIELD(GameManager, Unity::Camera*,   m_MainCamera);
    STATIC_FIELD(GameManager, bool,             m_IsPaused);
    STATIC_FIELD(GameManager, bool,             s_ActiveIsMainMenu);
    //STATIC_FIELD(GameManager, bool,             s_ActiveIsBoot);
    STATIC_FIELD(GameManager, bool,             s_ActiveIsEmpty);
};

struct GearItem {
    FIELD(GearItem, ClothingItem*,              m_ClothingItem);
    FIELD(GearItem, GearItemData*,              m_GearItemData);
};

struct GearItemData {
    FIELD(GearItemData, float,                  m_MaxHP);
};

struct GearItemObject {
    GearItem*       m_GearItem;
    System::String* m_GearItemName;
};

struct GunItem {
    FIELD(GunItem, System::List<int32_t>*,      m_Clip);
    FIELD(GunItem, int32_t,                     m_ClipSize);
    FIELD(GunItem, bool,                        m_IsJammed);
    FIELD(GunItem, int32_t,                     m_RoundsInClip);
};

struct Hunger {
    FIELD(Hunger, float,                        m_CurrentReserveCalories);
    FIELD(Hunger, float,                        m_MaxReserveCalories);
};

struct IceCrackingManager {
    FIELD(IceCrackingManager, int32_t,                              m_NumFallTriggersInside);
    FIELD(IceCrackingManager, int32_t,                              m_NumTriggersInside);
    FIELD(IceCrackingManager, System::List<IceCrackingTrigger*>*,   m_IceFallTriggers);
};

struct IceCrackingTrigger {
    FIELD(IceCrackingTrigger, bool,             m_PlayerInTrigger);
};

struct Inventory {
    FIELD(Inventory, bool,                          m_ForceOverrideWeight);
    FIELD(Inventory, int64_t,                       m_OverridedWeight);
    FIELD(Inventory, System::List<GearItemObject>*, m_Items);
};

struct LocalizedString {
};

struct Panel_Map {
    STATIC_FIELD(Panel_Map, bool,               s_ForceShowPlayerIcon);
};

struct PlayerManager {
    FIELD(PlayerManager, bool,                  m_God);
    FIELD(PlayerManager, bool,                  m_Ghost);
};

struct PlayerMovement {
    FIELD(PlayerMovement, float,                m_SprintStamina);
    FIELD(PlayerMovement, float,                m_MaxSprintStamina);
};

struct Resources {
};

struct Skill {
    FIELD(Skill, System::Array<int32_t>*,       m_TierPoints);
    FIELD(Skill, int32_t,                       m_CurrentPoints);
    FIELD(Skill, LocalizedString*,              m_LocalizedDisplayName);
};

struct SkillsManager {
    FIELD(SkillsManager, System::List<Skill*>*, m_Skills);
};

struct Thirst {
    FIELD(Thirst, float,                        m_CurrentThirst);
};

struct TimedHoldInteraction {
    FIELD(TimedHoldInteraction, float,          _HoldTime_k__BackingField);
};

struct TorchItem {
    FIELD(TorchItem, float,                     m_ElapsedBurnMinutes);
};

struct uConsole : Unity::Behaviour {
    STATIC_FIELD(uConsole, uConsole*,           m_Instance);
public:
    FIELD(uConsole, int32_t,                    m_Activate);
};

struct vp_FPSPlayer : Unity::Component {
};

struct vp_FPSShooter {
    FIELD(vp_FPSShooter, vp_FPSWeapon*,         m_Weapon);
};

struct vp_FPSWeapon {
    STATIC_FIELD(vp_FPSWeapon, bool,            m_DisableAimSway);
    STATIC_FIELD(vp_FPSWeapon, bool,            m_DisableAimShake);
    STATIC_FIELD(vp_FPSWeapon, bool,            m_DisableAimBreathing);
    STATIC_FIELD(vp_FPSWeapon, bool,            m_DisableAimStamina);
    STATIC_FIELD(vp_FPSWeapon, bool,            m_DisableDepthOfField);
public:
    FIELD(vp_FPSWeapon, GunItem*,               m_GunItem);
};

struct WeatherTransition {
    STATIC_FIELD(WeatherTransition, float,      m_WeatherTransitionTimeScalar);
};

struct Weather {
    FIELD(Weather, float,                       m_LockedAirTemperature);
    FIELD(Weather, float,                       m_CurrentTemperature);
};

/*--------------------------------------------------------------------------
 [SECTION] DEFINITION OF USER CLASSES
--------------------------------------------------------------------------*/
struct Affliction {
    const char**                                m_displayNames;
    MethodWrapper<void(*)()>                    m_applyFn;
    MethodWrapper<void(*)()>                    m_cureFn;
    bool                                        m_shouldApply = false;
    bool                                        m_shouldCure = false;
};

struct SpawnAnimal {
    const char**                                m_displayName;
    MethodWrapper<void(*)()>                    m_spawnFn;
    bool                                        m_shouldSpawn = false;
};

/*--------------------------------------------------------------------------
 [SECTION] DEFINITION OF SDK FUNCTIONS
--------------------------------------------------------------------------*/
void DoOnceBeforeRendering() {
    HaxSdk::GetGlobals().Load();
    ImGui::GetIO().IniFilename = NULL;
    //g_menu.ApplyStyle();

    ImFontConfig cfg;
    cfg.FontDataOwnedByAtlas = false;
    ImGui::GetIO().Fonts->AddFontFromMemoryCompressedBase85TTF(hack_compressed_compressed_data_base85, Scale(13.f), &cfg, ImGui::GetIO().Fonts->GetGlyphRangesCyrillic());
    g_espFont = ImGui::GetIO().Fonts->AddFontFromMemoryTTF(Rubik_Regular_ttf, sizeof(Rubik_Regular_ttf), 28.0f, &cfg, ImGui::GetIO().Fonts->GetGlyphRangesCyrillic());

    auto& style = ImGui::GetStyle();
    style.ItemInnerSpacing = Scale(style.ItemInnerSpacing);
    style.ItemSpacing = Scale(style.ItemSpacing);
    style.FramePadding = Scale(style.FramePadding);
    style.CellPadding = Scale(style.CellPadding);
    style.WindowPadding = Scale(style.WindowPadding);

    g_boostyLink = HaxSdk::LoadTextureFromResource(IDB_PNG3);
    g_patreonLink = HaxSdk::LoadTextureFromResource(IDB_PNG1);
    g_discordLink = HaxSdk::LoadTextureFromResource(IDB_PNG2);
    g_boostyWM = HaxSdk::LoadTextureFromResource(IDB_PNG4);
    g_patreonWM = HaxSdk::LoadTextureFromResource(IDB_PNG5);
}

void RenderBackground() {
    bool inGame = IsInGame();
    if (g_animalEsp && inGame && GameManager::m_MainCamera() && !GameManager::m_IsPaused()) {
        Unity::Vector3 playerPos = GameManager::m_vpFPSPlayer()->GetTransform()->GetPosition();
        System::List<BaseAi*>* pAis = *BaseAiManager__m_BaseAis;
        for (int32_t i = 0; i < pAis->Lenght(); ++i) {
            BaseAi* pBaseAi = pAis->Data()[i];
            int32_t currentMode = pBaseAi->m_CurrentMode();
            if (currentMode == 0x1B || pBaseAi->m_AiType() == 0x2 || !Behaviour__get_isActiveAndEnabled.m_ptr(pBaseAi))
                continue;
            ImU32 color = 0xFF00FF00;
            if (currentMode == 0x2)
                color = 0xFF707070;
            if (currentMode == 0x0)
                color = 0xFF0000FF;
            Unity::Vector3 aiPos = pBaseAi->GetTransform()->GetPosition();
            Unity::Vector3 aiScreenPos = GameManager::m_MainCamera()->WorldToScreenPoint(aiPos);
            char buff[64] = { 0 };
            pBaseAi->m_DisplayName()->UTF8(buff);
            if (aiScreenPos.z > 0.f)
                AddEspText(buff, ImVec2(aiScreenPos.x, Unity::Screen::GetHeight() - aiScreenPos.y), color);
        }
    }
}

void RenderMenu() {
    int& lang = HaxSdk::GetGlobals().m_language;
    bool inGame = IsInGame();
    HaxTexture& wm = lang == 1 ? g_boostyWM : g_patreonWM;

    ImGui::Begin("The Long Dark Cheat Menu [Storymode]", nullptr, ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoCollapse);
    if (ImGui::BeginTable("main", 3, ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableNextColumn();
        {
            // Settings
            ImGui::SeparatorText(Locales::SETTINGS[lang]);
            int curHotkey = 0;
            int& key = HaxSdk::GetGlobals().m_key;
            for (;curHotkey < 3 && g_hotkeys[curHotkey].second != key; ++curHotkey) {}
            if (ImGui::BeginCombo(Locales::HOTKEY[lang], g_hotkeys[curHotkey].first)) {
                for (int i = 0; i < 3; ++i) {
                    bool isSelected = (curHotkey == i);
                    if (ImGui::Selectable(g_hotkeys[i].first, &isSelected)) {
                        key = g_hotkeys[i].second;
                        HaxSdk::GetGlobals().Save();
                    }
                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
            HaxWidgets::ShowHelpMarker(Locales::SHOWHIDE[lang]);

            if (ImGui::BeginTable("table1", 2, ImGuiTableFlags_SizingFixedSame)) {
                ImGui::TableNextColumn();
                ImGui::AlignTextToFramePadding();
                ImGui::Text(Locales::LANGUAGE[lang]);
                ImGui::SameLine();
                if (ImGui::RadioButton("ENG", &lang, 0))
                    HaxSdk::GetGlobals().Save();
                ImGui::TableNextColumn();
                if (ImGui::RadioButton(RUS("РУ"), &lang, 1))
                    HaxSdk::GetGlobals().Save();
                ImGui::EndTable();
            }

            // Health
            ImGui::SeparatorText(Locales::HEALTH[lang]);
            ImGui::Checkbox(Locales::GODMODE[lang], &g_maxHealth);
            if (ImGui::BeginCombo(Locales::AFFLICTION[lang], g_afflictions[g_curAffliction].m_displayNames[lang], ImGuiComboFlags_WidthFitPreview)) {
                for (int i = 0; i < static_cast<int>(g_afflictions.size()); ++i) {
                    bool isSelected = (g_curAffliction == i);
                    if (ImGui::Selectable(g_afflictions[i].m_displayNames[lang]))
                        g_curAffliction = i;
                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
            if (HaxWidgets::DisabledButton(Locales::CURE[lang], inGame))  g_afflictions[g_curAffliction].m_shouldCure = true; ImGui::SameLine();
            if (HaxWidgets::DisabledButton(Locales::APPLY[lang], inGame)) g_afflictions[g_curAffliction].m_shouldApply = true;

            // Stats
            ImGui::SeparatorText(Locales::STATS[lang]);
            ImGui::Checkbox(Locales::INFINITE_STAMINA[lang], &g_infStamina);
            ImGui::Checkbox(Locales::MAX_TEMPERATURE[lang], &g_maxTemp);
            ImGui::Checkbox(Locales::NO_HUNGER[lang], &g_noHunger);
            ImGui::Checkbox(Locales::NO_THIRST[lang], &g_noThirst);
            ImGui::Checkbox(Locales::NO_FATIGUE[lang], &g_noFatigue);

            // Movement
            ImGui::SeparatorText(Locales::MOVEMENT[lang]);
            ImGui::SliderFloat(Locales::SPEED_MULT[lang], &g_speedMult, 1.f, 10.f, "%.1f");
            ImGui::Checkbox(Locales::NO_FALL_DAMAGE[lang], &g_noFallDamage);
            if (PremiumButton(Locales::ENTER_FLY_MODE[lang], inGame, wm))
                g_shouldEnterFly = true;
            HaxWidgets::ShowHelpMarker(Locales::ENTER_FLY_MODE_HINT[lang]);

            // Weather
            ImGui::SeparatorText(Locales::WEATHER[lang]);
            if (ImGui::BeginCombo(Locales::WEATHER_SET[lang], g_weatherNames[g_curWeather].c_str())) {
                for (int i = 0; i < static_cast<int>(g_weatherNames.size()); ++i) {
                    bool isSelected = (g_curWeather == i);
                    if (ImGui::Selectable(g_weatherNames[i].c_str(), &isSelected))
                        g_curWeather = i;
                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
            if (HaxWidgets::DisabledButton(Locales::SET_WEATHER[lang], inGame))
                g_shouldSetWeather = true;

            if (Weather* pWeather = GameManager::m_Weather()) {
                if (ImGui::Checkbox(Locales::SET_TEMP[lang], &g_lockTemp))
                    pWeather->m_LockedAirTemperature() = g_lockTemp ? pWeather->m_CurrentTemperature() : -2000.f;
                if (g_lockTemp)
                    ImGui::SliderFloat(Locales::TEMP[lang], &pWeather->m_LockedAirTemperature(), -30.f, 40.f, "%.1f");
            }

            // Skills
            if (SkillsManager* pSkillsManager = GameManager::m_SkillsManager()) {
                ImGui::SeparatorText(Locales::SKILLS[lang]);
                if (ImGui::BeginTable("skills", 2, ImGuiTableFlags_SizingStretchProp)) {
                    for (int32_t i = 0; i < pSkillsManager->m_Skills()->Lenght(); ++i) {
                        ImGui::TableNextRow();
                        Skill* pSkill = pSkillsManager->m_Skills()->Data()[i];
                        int32_t points = 0;
                        int32_t level;
                        for (level = 0; level < pSkill->m_TierPoints()->Length(); ++level) {
                            points = pSkill->m_TierPoints()->Data()[level];
                            if (pSkill->m_CurrentPoints() < points)
                                break;
                        }

                        System::String* pText = LocalizedString__Text.m_ptr(pSkill->m_LocalizedDisplayName());
                        char displayNameBuffer[256] = { 0 };
                        pText->UTF8(displayNameBuffer);
                        ImGui::TableNextColumn();
                        ImGui::Text("%s", displayNameBuffer, level);

                        ImGui::TableNextColumn();
                        ImGui::Text("%d", level);
                        if (level < 5) {
                            ImGui::SameLine();
                            char buttonId[16] = { 0 };
                            if (sprintf_s(buttonId, "+##%d", i) + 1 && ImGui::Button(buttonId)) {
                                g_pointsToUpgrade = points;
                                g_pSkillToUpgrade = pSkill;
                            }
                        }
                    }
                    ImGui::EndTable();
                }
            }
        }

        ImGui::TableNextColumn();
        {
            // Environment
            ImGui::SeparatorText(Locales::ENVIRONMENT[lang]);
            if (PremiumCheckbox(Locales::ILLUMINATE[lang], &g_lightActive, g_pLightGo != nullptr, wm))
                g_pLightGo->SetActive(g_lightActive);
            ImGui::SliderFloat(Locales::SPEED_UP_CLOCK[lang], WeatherTransition__m_WeatherTransitionTimeScalar, 1.f, 1000.f, "%.0f");
            ImGui::Checkbox(Locales::NO_CRACKING_ICE[lang], &g_noCrackingIce);
            ImGui::Checkbox(Locales::FAST_INTERACTION[lang], &g_instantOpen);
            HaxWidgets::ShowHelpMarker(Locales::FAST_INTERACTION_HINT[lang]);

            // Map
            ImGui::SeparatorText(Locales::MAP[lang]);
            if (HaxWidgets::DisabledButton(Locales::REVEAL_MAP[lang], inGame))
                g_shouldRevealMap = true;
            ImGui::Checkbox(Locales::SHOW_PLAYER[lang], Panel_Map__s_ForceShowPlayerIcon);

            // Animal
            ImGui::SeparatorText(Locales::ANIMALS[lang]);
            {
                PlayerManager* pManager = GameManager::m_PlayerManager();
                bool tmp = false;
                ImGui::BeginDisabled(pManager == nullptr);
                ImGui::Checkbox(Locales::GHOST[lang], pManager ? &pManager->m_Ghost() : &tmp);
                ImGui::EndDisabled();
            }
            ImGui::Checkbox(Locales::CARCASS_NO_FREEZE[lang], &g_bodynofreeze);
            ImGui::Checkbox(Locales::ANIMALS_ESP[lang], &g_animalEsp);
            ImGui::Checkbox(Locales::INSTANT_KILLS[lang], &g_ohk);
            if (ImGui::BeginCombo(Locales::ANIMAL_SPAWN[lang], g_spawnAnimals[g_curAnimal].m_displayName[HaxSdk::GetGlobals().m_language])) {
                for (int i = 0; i < static_cast<int>(g_spawnAnimals.size()); ++i) {
                    bool isSelected = (g_curAnimal == i);
                    if (ImGui::Selectable(g_spawnAnimals[i].m_displayName[HaxSdk::GetGlobals().m_language], &isSelected))
                        g_curAnimal = i;
                    if (isSelected)
                        ImGui::SetItemDefaultFocus();
                }
                ImGui::EndCombo();
            }
            if (PremiumButton(Locales::SPAWN_ANIMAL[lang], inGame, wm))
                g_spawnAnimals[g_curAnimal].m_shouldSpawn = true;

            // Gear
            ImGui::SeparatorText(Locales::INVENTORY[lang]);
            if (PremiumButton(Locales::ADD_ALL_GEAR[lang], inGame, wm))
                g_shouldAddAllGear = true;
            if (HaxWidgets::DisabledButton(Locales::REPAIR_ALL_ITEMS[lang], inGame))
                g_shouldFixInventory = true;

            static int curGear = 0;
            ImGui::Combo(Locales::GEAR_ADD[lang], &curGear, [](void* data, int idx, const char** outText) {
                auto pMap = static_cast<std::map<std::string, GearItem*>*>(data);
                auto it = pMap->begin();
                std::advance(it, idx);
                *outText = it->first.c_str();
                return true;
            }, (void*)&g_AllGear, static_cast<int>(g_AllGear.size()), -1);
            if (PremiumButton(Locales::ADD_GEAR[lang], inGame, wm)) {
                auto it = g_AllGear.begin();
                std::advance(it, curGear);
                g_pGearToGive = it->second;
            }
            if (Inventory* pInventory = GameManager::m_Inventory()) {
                bool& overrideWeight = pInventory->m_ForceOverrideWeight();
                if (ImGui::Checkbox(Locales::ZERO_WEIGHT[lang], &overrideWeight) && overrideWeight)
                    pInventory->m_OverridedWeight() = 0;
            }

            // Items
            ImGui::SeparatorText(Locales::ITEMS[lang]);
            ImGui::Checkbox(Locales::ITEMS_DEGRADE[lang], &g_itemsDontDegrade);
            ImGui::Checkbox(Locales::NO_WET[lang], &g_noWet);

            // Fire
            ImGui::SeparatorText(Locales::FIRE[lang]);
            ImGui::Checkbox(Locales::INFINITE_FLARE[lang], &g_infFlare);
            ImGui::Checkbox(Locales::INFINITE_CAMPFIRE[lang], &g_infFire);
            ImGui::Checkbox(Locales::INFINITE_TORCH[lang], &g_infTorch);
        }

        ImGui::TableNextColumn();
        {
            // Craft
            ImGui::SeparatorText(Locales::CRAFT[lang]);
            if (PremiumButton(Locales::FREE_CRAFT[lang], inGame, wm)) {
                if (BlueprintManager__s_Instance) {
                    auto pBlueprints = BlueprintManager::s_Instance()->m_AllBlueprints();
                    for (int32_t i = 0; i < pBlueprints->Lenght(); ++i) {
                        BlueprintData* pBlueprint = pBlueprints->Data()[i];
                        pBlueprint->m_RequiredGear()->m_length = 0;
                        pBlueprint->m_RequiredLiquid()->m_length = 0;
                        pBlueprint->m_RequiredPowder()->m_length = 0;
                        pBlueprint->m_RequiredTool() = nullptr;
                        pBlueprint->m_RequiresLight() = pBlueprint->m_RequiresLitFire() = pBlueprint->m_Locked() = pBlueprint->m_UsesPhoto() = false;
                        pBlueprint->m_IgnoreLockInSurvival() = true;
                        pBlueprint->m_RequiredCraftingLocation() = 0;
                        pBlueprint->m_DurationMinutes() = 0;
                    }
                }
            }
            if (HaxWidgets::DisabledButton(Locales::UNLOCK_BLUEPRINTS[lang], inGame))
                g_shouldUnlockBlueprints = true;
            PremiumCheckbox(Locales::FAST_CRAFT[lang], &g_instantCraft, true, wm);

            // Weapons
            ImGui::SeparatorText(Locales::WEAPONS[lang]);
            if (PremiumButton(Locales::GET_BOW[lang], inGame, wm))                  g_shouldAddBow = true;
            if (HaxWidgets::DisabledButton(Locales::GET_FLAREGUN[lang], inGame))    g_shouldAddFlaregun = true;
            if (PremiumButton(Locales::GET_RIFLE[lang], inGame, wm))                g_shouldAddRifle = true;
            if (HaxWidgets::DisabledButton(Locales::GET_BEARSPEAR[lang], inGame))   g_shouldAddBearspear = true;
            ImGui::Checkbox(Locales::INFINITE_AMMO[lang], &g_infAmmo);
            ImGui::Checkbox(Locales::NEVER_JAMMED[lang], &g_neverJam);

            // Aiming
            ImGui::SeparatorText(Locales::AIMING[lang]);
            ImGui::Checkbox(Locales::AIM_SWAY[lang], vp_FPSWeapon__m_DisableAimSway);
            ImGui::Checkbox(Locales::AIM_SHAKE[lang], vp_FPSWeapon__m_DisableAimShake);
            ImGui::Checkbox(Locales::AIM_BREATHING[lang], vp_FPSWeapon__m_DisableAimBreathing);
            ImGui::Checkbox(Locales::AIM_STAMINA[lang], vp_FPSWeapon__m_DisableAimStamina);
            ImGui::Checkbox(Locales::AIM_DEPTH_OF_FIELD[lang], vp_FPSWeapon__m_DisableDepthOfField);

            // Revolver
            ImGui::SeparatorText(Locales::REVOLVER[lang]);
            if (PremiumButton(Locales::ADD_REVOLVER[lang], inGame, wm)) 
                g_shouldAddRevolver = true;
            ImGui::Checkbox(Locales::NO_RECOIL[lang], &g_revRecoil);

            // Misc
            ImGui::SeparatorText(Locales::MISC_TAB[lang]);
            if (HaxWidgets::DisabledButton(Locales::SAVE[lang], inGame))
                g_shouldSave = true;

            uConsole* pConsole = uConsole::m_Instance();
            if (PremiumCheckbox(Locales::ENABLE_CONSOLE[lang], &g_consoleEnabled, pConsole, wm))
                pConsole->SetEnabled(g_consoleEnabled);

            bool ch = ImGui::Combo(Locales::KEYBIND_CONSOLE[lang], &g_curKey, [](void* data, int idx, const char** outText) {
                auto pMap = static_cast<std::map<std::string, int32_t>*>(data);
                auto it = pMap->begin();
                std::advance(it, idx);
                *outText = it->first.c_str();
                return true;
                }, (void*)&g_Keys, static_cast<int>(g_Keys.size()), -1);
            if (ch && uConsole::m_Instance()) {
                auto it = g_Keys.begin();
                std::advance(it, g_curKey);
                uConsole::m_Instance()->m_Activate() = it->second;
            }
            HaxWidgets::ShowHelpMarker(Locales::OPENCLOSE[lang]);

            ImGui::SeparatorText(Locales::UNLOCKABLES[lang]);
            if (PremiumButton(Locales::UNLOCK_FEATS[lang], true, wm))
                g_shouldUnlockFeats = true;
            if (PremiumButton(Locales::UNLOCK_BADGES[lang], true, wm))
                g_shouldUnlockBadges = true;
            if (PremiumButton(Locales::UNLOCK_ACHIEVS[lang], true, wm))
                g_shouldUnlockAch = true;
        }

        ImGui::EndTable();
    }

    ImGui::End();
}

/*--------------------------------------------------------------------------
 [SECTION] DEFINITION OF USER FUNCTIONS
--------------------------------------------------------------------------*/
void Initialize() {
    #define HAX_STATIC_FIELD(c, t, f, a, ns, cn, fn) c ## __ ## f = reinterpret_cast<t*>(Class::Find(a, ns, cn)->FindStaticField(fn))
    #define HAX_FIELD(c, t, f, a, ns, cn, fn) c ## __ ## f = Class::Find(a, ns, cn)->FindField(fn)->Offset()
    #define HAX_METHOD(c, r, m, p, a, ns, cn, mn, s) c ## __ ## m = Class::Find(a, ns, cn)->FindMethod(mn, s)
    #include "storymode_game_data.h"

    if (vp_FPSPlayer* pPlayer = GameManager::m_vpFPSPlayer())
        AddLightToPlayer(pPlayer, g_pLightGo, g_lightActive);

    ParseWeather();
    ParseKeys();
    g_afflictions = {
        Affliction(Locales::ALL_AFFLICTIONS, ConsoleManager__CONSOLE_afflictions, ConsoleManager__CONSOLE_afflictions_cure),
        Affliction(Locales::BLOOD_LOSS, ConsoleManager__CONSOLE_blood_loss, ConsoleManager__CONSOLE_blood_loss_cure),
        Affliction(Locales::BROKEN_BODY, ConsoleManager__CONSOLE_brokenbody, ConsoleManager__CONSOLE_brokenbody_cure),
        Affliction(Locales::BROKEN_RIB, ConsoleManager__CONSOLE_brokenrib, ConsoleManager__CONSOLE_brokenrib_cure),
        Affliction(Locales::BURNS, ConsoleManager__CONSOLE_burns, ConsoleManager__CONSOLE_burns_cure),
        Affliction(Locales::EL_BURNS, ConsoleManager__CONSOLE_burns_electric, ConsoleManager__CONSOLE_burns_electric_cure),
        Affliction(Locales::CABIN_FEVER, ConsoleManager__CONSOLE_cabinfever, ConsoleManager__CONSOLE_cabinfever_cure),
        Affliction(Locales::CHEATED_DEATH, ConsoleManager__CONSOLE_cheat_death, ConsoleManager__CONSOLE_cheat_death_cure),
        Affliction(Locales::DYSENTERY, ConsoleManager__CONSOLE_dysentery, ConsoleManager__CONSOLE_dysentery_cure),
        Affliction(Locales::FOOD_POISON, ConsoleManager__CONSOLE_food_poison, ConsoleManager__CONSOLE_food_poison_cure),
        Affliction(Locales::FROSTBITE, ConsoleManager__CONSOLE_frostbite, ConsoleManager__CONSOLE_frostbite_cure),
        Affliction(Locales::HYPOTHERMIA, ConsoleManager__CONSOLE_hypothermia, ConsoleManager__CONSOLE_hypothermia_cure),
        Affliction(Locales::INFECTION, ConsoleManager__CONSOLE_infection, ConsoleManager__CONSOLE_infection_cure),
        Affliction(Locales::PARASITES, ConsoleManager__CONSOLE_parasites, ConsoleManager__CONSOLE_parasites_cure),
        Affliction(Locales::POOR_CIRCULATION, ConsoleManager__CONSOLE_poorcirculation, ConsoleManager__CONSOLE_poorcirculation_cure),
        Affliction(Locales::SOUR_STOMACH, ConsoleManager__CONSOLE_sourstomach, ConsoleManager__CONSOLE_sourstomach_cure),
        Affliction(Locales::SPRAINED_ANKLE, ConsoleManager__CONSOLE_sprain_ankle, ConsoleManager__CONSOLE_sprain_ankle_cure),
        Affliction(Locales::SPRAINED_WRIST, ConsoleManager__CONSOLE_sprain_wrist, ConsoleManager__CONSOLE_sprain_wrist_cure),
        Affliction(Locales::UNSETTLED_SLEEP, ConsoleManager__CONSOLE_unsettledsleep, ConsoleManager__CONSOLE_unsettledsleep_cure),
        Affliction(Locales::WEAK_CONSTITUTION, ConsoleManager__CONSOLE_weakconstitution, ConsoleManager__CONSOLE_weakconstitution_cure),
        Affliction(Locales::WEAK_JOINTS, ConsoleManager__CONSOLE_weakjoints, ConsoleManager__CONSOLE_weakjoints_cure),
    };

    g_spawnAnimals = {
        SpawnAnimal(Locales::AURORA_BEAR, ConsoleManager__CONSOLE_spawn_aurorabear),
        SpawnAnimal(Locales::AURORA_WOLF, ConsoleManager__CONSOLE_spawn_aurorawolf),
        SpawnAnimal(Locales::BEAR, ConsoleManager__CONSOLE_spawn_bear),
        SpawnAnimal(Locales::OLD_BEAR, ConsoleManager__CONSOLE_spawn_bear_old),
        SpawnAnimal(Locales::GREY_WOLF, ConsoleManager__CONSOLE_spawn_wolf_grey),
        SpawnAnimal(Locales::AURORA_GREY_WOLF, ConsoleManager__CONSOLE_spawn_grey_wolf_aurora),
        SpawnAnimal(Locales::MOOSE, ConsoleManager__CONSOLE_spawn_moose),
        SpawnAnimal(Locales::RABBIT, ConsoleManager__CONSOLE_spawn_rabbit),
        SpawnAnimal(Locales::STAG, ConsoleManager__CONSOLE_spawn_stag),
        SpawnAnimal(Locales::WOLF, ConsoleManager__CONSOLE_spawn_wolf),
        SpawnAnimal(Locales::PTARMIGAN, ConsoleManager__CONSOLE_spawn_ptarmigan),
        SpawnAnimal(Locales::COUGAR, ConsoleManager__CONSOLE_spawn_cougar),
        SpawnAnimal(Locales::DOE, ConsoleManager__CONSOLE_spawn_doe)
    };

    DetourTransactionBegin();
    DetourUpdateThread(GetCurrentThread());
    DetourAttach(&(PVOID&)BaseAi__ApplyDamage.m_hookOrig,                               Hooked_BaseAi__ApplyDamage);
    DetourAttach(&(PVOID&)BasicMenu__AcceptInput.m_hookOrig,                            Hooked_BasicMenu__AcceptInput);
    DetourAttach(&(PVOID&)BodyHarvest__MaybeFreeze.m_hookOrig,                          Hooked_BodyHarvest__MaybeFreeze);
    DetourAttach(&(PVOID&)ClothingItem__IncreaseWetnessPercent.m_hookOrig,              Hooked_ClothingItem__IncreaseWetnessPercent);
    DetourAttach(&(PVOID&)Condition__AddHealth.m_hookOrig,                              Hooked_Condition__AddHealth);
    DetourAttach(&(PVOID&)CraftingOperation__StartCrafting.m_hookOrig,                  Hooked_CraftingOperation__StartCrafting);
    DetourAttach(&(PVOID&)FallDamage__ApplyFallDamage.m_hookOrig,                       Hooked_FallDamage__ApplyFallDamage);
    DetourAttach(&(PVOID&)Fatigue__AddFatigue.m_hookOrig,                               Hooked_Fatigue__AddFatigue);
    DetourAttach(&(PVOID&)Fire__Update.m_hookOrig,                                      Hooked_Fire__Update);
    DetourAttach(&(PVOID&)FlareItem__Update.m_hookOrig,                                 Hooked_FlareItem__Update);
    DetourAttach(&(PVOID&)Freezing__UpdateFreezingStatus.m_hookOrig,                    Hooked_Freezing__UpdateFreezingStatus);
    DetourAttach(&(PVOID&)GameManager__ControlsLocked.m_hookOrig,                       Hooked_GameManager__ControlsLocked);
    DetourAttach(&(PVOID&)GameManager__Update.m_hookOrig,                               Hooked_GameManager__Update);
    DetourAttach(&(PVOID&)GearItem__Degrade.m_hookOrig,                                 Hooked_GearItem__Degrade);
    DetourAttach(&(PVOID&)GunItem__RemoveNextFromClip.m_hookOrig,                       Hooked_GunItem__RemoveNextFromClip);
    DetourAttach(&(PVOID&)Hunger__UpdateCalorieReserves.m_hookOrig,                     Hooked_Hunger__UpdateCalorieReserves);
    DetourAttach(&(PVOID&)IceCrackingManager__Update.m_hookOrig,                        Hooked_IceCrackingManager__Update);
    DetourAttach(&(PVOID&)InputManager__ProcessInput.m_hookOrig,                        Hooked_InputManager__ProcessInput);
    DetourAttach(&(PVOID&)Inventory__Update.m_hookOrig,                                 Hooked_Inventory__Update);
    DetourAttach(&(PVOID&)PlayerManager__Update.m_hookOrig,                             Hooked_PlayerManager__Update);
    DetourAttach(&(PVOID&)PlayerMovement__AddSprintStamina.m_hookOrig,                  Hooked_PlayerMovement__AddSprintStamina);
    DetourAttach(&(PVOID&)PlayerMovement__GetBodyCarryMovementMultiplier.m_hookOrig,    Hooked_PlayerMovement__GetBodyCarryMovementMultiplier);
    DetourAttach(&(PVOID&)Skill_Revolver__GetRecoilScale.m_hookOrig,                    Hooked_Skill_Revolver__GetRecoilScale);
    DetourAttach(&(PVOID&)Thirst__Update.m_hookOrig,                                    Hooked_Thirst__Update);
    DetourAttach(&(PVOID&)TimedHoldInteraction__PerformHold.m_hookOrig,                 Hooked_TimedHoldInteraction__PerformHold);
    DetourAttach(&(PVOID&)TorchItem__Update.m_hookOrig,                                 Hooked_TorchItem__Update);
    DetourAttach(&(PVOID&)vp_FPSPlayer__Start.m_hookOrig,                               Hooked_vp_FPSPlayer__Start);
    DetourAttach(&(PVOID&)vp_FPSShooter__Fire.m_hookOrig,                               Hooked_vp_FPSShooter__Fire);
    DetourAttach(&(PVOID&)WeatherTransition__Update.m_hookOrig,                         Hooked_WeatherTransition__Update);
    DetourTransactionCommit();
}

static bool IsInGame() {
    return GameManager::m_PlayerObject() && GameManager::m_PlayerObject()->GetActive() && !GameManager::s_ActiveIsMainMenu();
}

static void AddEspText(const char* text, const ImVec2& pos, ImU32 col) {
    float size = Scale(18);
    ImVec2 textSize = g_espFont->CalcTextSizeA(size, FLT_MAX, 0.0f, text);
    ImDrawList* pDrawList = ImGui::GetBackgroundDrawList();
    pDrawList->AddText(g_espFont, size, ImVec2(pos.x - textSize.x / 2.F + 1.F, pos.y - 1.F), IM_COL32_BLACK, text);
    pDrawList->AddText(g_espFont, size, ImVec2(pos.x - textSize.x / 2.F + 1.F, pos.y + 1.F), IM_COL32_BLACK, text);
    pDrawList->AddText(g_espFont, size, ImVec2(pos.x - textSize.x / 2.F - 1.F, pos.y + 1.F), IM_COL32_BLACK, text);
    pDrawList->AddText(g_espFont, size, ImVec2(pos.x - textSize.x / 2.F - 1.F, pos.y - 1.F), IM_COL32_BLACK, text);
    pDrawList->AddText(g_espFont, size, ImVec2(pos.x - textSize.x / 2.F, pos.y), col, text);
}

static void AddLightToPlayer(vp_FPSPlayer* pPlayer, Unity::GameObject*& g_pLightGo, bool g_lightActive) {
    g_pLightGo = Unity::GameObject::Ctor("LightAround");
    g_pLightGo->GetTransform()->SetParent(pPlayer->GetTransform());
    Unity::Vector3 lightPos = pPlayer->GetTransform()->GetPosition();
    lightPos.y += 2.F;
    g_pLightGo->GetTransform()->SetPosition(lightPos);
    g_pLightGo->SetActive(false);
    Unity::Light* light = (Unity::Light*)g_pLightGo->AddComponent(Class::Find("UnityEngine.CoreModule", "UnityEngine", "Light")->SystemType());
    light->SetIntensity(.5f);
    light->SetRange(1000.f);
    g_pLightGo->SetActive(g_lightActive);
}

static void FixItemsFromInventory(Inventory* pInventory) {
    auto pItems = pInventory->m_Items();
    for (int32_t i = 0; i < pItems->Lenght(); ++i) {
        GearItem* pGearItem = pItems->Data()[i].m_GearItem;
        GearItem__SetNormalizedHP.m_ptr(pGearItem, pGearItem->m_GearItemData()->m_MaxHP(), true);
        GearItem__ForceNotWornOut.m_ptr(pGearItem);
        if (ClothingItem* pClothingItem = pGearItem->m_ClothingItem())
            pClothingItem->m_PercentWet() = pClothingItem->m_PercentFrozen() = 0.f;
    }
}

static void ParseGameGear() {
    if (!g_AllGear.empty())
        return;

    auto pDict = ConsoleManager::m_SearchStringToGearNames();
    if (!pDict || pDict->Count() == 0)
        return;

    auto entries = pDict->GetEntries()->Data();
    for (int32_t i = 0; i < pDict->Count(); ++i) {
        if (entries[i].hashCode < 0) 
            continue;
        GearItem* pGear = GearItem__LoadGearItemPrefab.m_ptr(entries[i].value);
        if (pGear)
        {
            std::string name = GearItem__get_DisplayName.m_ptr(pGear)->UTF8();
            if (!g_AllGear.contains(name))
                g_AllGear[name] = pGear;
        }
    }
}

static void ParseWeather() {
    if (!g_weatherNames.empty())
        return;

    System::Type* pWeatherType = Class::Find("Assembly-CSharp", "", "WeatherStage")->SystemType();
    System::Array<System::String*>* pNames = (System::Array<System::String*>*)Enum__GetNames.m_ptr(pWeatherType);
    g_weatherNames.reserve(pNames->Length() - 2);
    for (int32_t i = 0; i < pNames->Length() - 2; ++i)
        g_weatherNames.push_back(pNames->Data()[i]->UTF8());
}

static void ParseKeys() {
    auto pType = Class::Find("UnityEngine.CoreModule", "UnityEngine", "KeyCode")->SystemType();
    auto pNames = Enum__GetNames.m_ptr(pType);
    auto pValues = Enum__GetValues.m_ptr(pType);
    uintptr_t size = min(pNames->Length(), pValues->Length());
    for (uintptr_t i = 0; i < size; ++i) {
        static const char* joystick = "Joystick";
        char buff[64] = {0};
        pNames->Data()[i]->UTF8(buff);
        if (strncmp(buff, joystick, 8) != 0)
            g_Keys[std::string(buff)] = pValues->Data()[i];
    }
}

static bool PremiumButton(const char* label, bool enabled, HaxTexture& watermark) {
    static float wmSize = ImGui::CalcTextSize("Text").y + ImGui::GetStyle().FramePadding.y * 2.f;
#ifdef FREE
    ImGui::BeginDisabled(true);
    ImGui::Button(label);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::Image(watermark.m_pTexture, ImVec2(wmSize, wmSize));
    int lang = HaxSdk::GetGlobals().m_language;
    HaxWidgets::ShowTooltip(Locales::WATERMARK_TEXT[lang]);
    return false;
#else
    return HaxWidgets::DisabledButton(label, enabled);
#endif
}

static bool PremiumCheckbox(const char* label, bool* pFlag, bool condition, HaxTexture& watermark) {
    static float wmSize = ImGui::CalcTextSize("Text").y + ImGui::GetStyle().FramePadding.y * 2.f;
#ifdef FREE
    bool tmp = false;
    ImGui::BeginDisabled();
    ImGui::Checkbox(label, &tmp);
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::Image(watermark.m_pTexture, ImVec2(wmSize, wmSize));
    int lang = HaxSdk::GetGlobals().m_language;
    HaxWidgets::ShowTooltip(Locales::WATERMARK_TEXT[lang]);
    return false;
#else
    return HaxWidgets::DisabledCheckbox(label, pFlag, condition);
#endif
}

static void RenderGearTab(bool inGame) {
}

static void RenderMiscTab(bool inGame) {
}

static void RenderPlayerTab(bool inGame) {
    
}

static void RenderWorldTab(bool inGame) {
    
}

/*--------------------------------------------------------------------------
 [SECTION] DEFINITION OF HOOKS
--------------------------------------------------------------------------*/
static bool Hooked_BasicMenu__AcceptInput(void* __this) {
    return HaxSdk::GetGlobals().m_visible ? false : BasicMenu__AcceptInput.m_hookOrig(__this);
}

static bool Hooked_GameManager__ControlsLocked() {
    return HaxSdk::GetGlobals().m_visible ? true : GameManager__ControlsLocked.m_hookOrig();
}

static float Hooked_PlayerMovement__GetBodyCarryMovementMultiplier(PlayerMovement* __this) {
    return PlayerMovement__GetBodyCarryMovementMultiplier.m_hookOrig(__this) * g_speedMult;
}

static float Hooked_Skill_Revolver__GetRecoilScale(void* __this) {
    return g_revRecoil ? 0.f : Skill_Revolver__GetRecoilScale.m_hookOrig(__this);
}

static void Hooked_BaseAi__ApplyDamage(void* __this, float damage, float bleedOutMintues, int32_t damageSource, void* collider) {
    BaseAi__ApplyDamage.m_hookOrig(__this, g_ohk ? INFINITY : damage, bleedOutMintues, damageSource, collider);
}

static void Hooked_BodyHarvest__MaybeFreeze(BodyHarvest* __this, float hours) {
    BodyHarvest__MaybeFreeze.m_hookOrig(__this, hours);
    if (g_bodynofreeze)
        __this->m_PercentFrozen() = 0.f;
}

static void Hooked_ClothingItem__IncreaseWetnessPercent(ClothingItem* __this, float wetnessPercentIncrease) {
    if (g_noWet) __this->m_PercentFrozen() = __this->m_PercentWet() = 0.f;
    else ClothingItem__IncreaseWetnessPercent.m_hookOrig(__this, wetnessPercentIncrease);
}

static void Hooked_Condition__AddHealth(Condition* __this, float hp, int32_t cause, bool showHPonHUD) {
    if (g_maxHealth) __this->m_CurrentHP() = __this->m_MaxHP();
    else Condition__AddHealth.m_hookOrig(__this, hp, cause, showHPonHUD);
}

static void Hooked_CraftingOperation__StartCrafting(void* __this, void* context, void* craftingLocation, void* blueprintData, void* workInProgress,
                                                    float realTimeCraftingDuration, float hoursToSpendCrafting, void* tool, int32_t targetQuantity) {
    if (g_instantCraft) {
        realTimeCraftingDuration = 0.5f;
        hoursToSpendCrafting = 0.f;
    }
    CraftingOperation__StartCrafting.m_hookOrig(__this, context, craftingLocation, blueprintData, workInProgress, realTimeCraftingDuration, hoursToSpendCrafting, tool, targetQuantity);
}

static void Hooked_FallDamage__ApplyFallDamage(void* __this, float height, float damageOverride) {
    if (!g_noFallDamage)
        FallDamage__ApplyFallDamage.m_hookOrig(__this, height, damageOverride);
}

static void Hooked_Fatigue__AddFatigue(Fatigue* __this, float fatigueValue, int32_t flags) {
    if (g_noFatigue)
        __this->m_CurrentFatigue() = 0.f;
    Fatigue__AddFatigue.m_hookOrig(__this, fatigueValue, flags);
}

static void Hooked_Fire__Update(Fire* __this) {
    if (g_infFire)
        __this->m_ElapsedOnTODSeconds() = __this->m_ElapsedOnTODSecondsUnmodified() = 0.f;
    Fire__Update.m_hookOrig(__this);
}

static void Hooked_FlareItem__Update(FlareItem* __this) {
    if (g_infFlare)
        __this->m_ElapsedBurnMinutes() = 0.f;
    FlareItem__Update.m_hookOrig(__this);
}

static void Hooked_Freezing__UpdateFreezingStatus(Freezing* __this) {
    if (g_maxTemp)
        __this->m_CurrentFreezing() = 0.f;
    Freezing__UpdateFreezingStatus.m_hookOrig(__this);
}

static void Hooked_GameManager__Update(GameManager* __this) {
    if (g_shouldInstantiateConsole) {
        static AsyncOperationHandle tmp;
        void* ptr = Addressables__Instantiate.m_ptr(&tmp, System::String::New("uConsole"), nullptr, false, true, nullptr);
        g_shouldInstantiateConsole = false;
    }
    if (g_shouldSetupConsole && uConsole::m_Instance()) {
        uConsole* pConsole = uConsole::m_Instance();
        auto it = g_Keys.begin();
        std::advance(it, g_curKey);
        pConsole->m_Activate() = it->second;
        pConsole->SetEnabled(false);
        g_shouldSetupConsole = false;
    }

    for (Affliction& affliction : g_afflictions) {
        if (affliction.m_shouldApply) {
            affliction.m_applyFn.m_ptr();
            affliction.m_shouldApply = false;
        }
        if (affliction.m_shouldCure) {
            affliction.m_cureFn.m_ptr();
            affliction.m_shouldCure = false;
        }
    }

    for (SpawnAnimal& spawnAnimal : g_spawnAnimals) {
        if (spawnAnimal.m_shouldSpawn) {
            spawnAnimal.m_spawnFn.m_ptr();
            spawnAnimal.m_shouldSpawn = false;
        }
    }

    if (g_AllGear.empty())
        ParseGameGear();

    if (g_shouldUnlockBlueprints && BlueprintManager::s_Instance()) {
        auto pBlueprintManager = BlueprintManager::s_Instance();
        auto pBluePrints = BlueprintManager::s_Instance()->m_AllBlueprints();
        for (int32_t i = 0; i < pBluePrints->Lenght(); ++i)
            BlueprintManager__UnlockWithNotification.m_ptr(pBlueprintManager, pBluePrints->Data()[i]);
        g_shouldUnlockBlueprints = false;
    }

    if (g_shouldUnlockBadges) {
        for (int32_t i = 0; i < 0x13; ++i)
            BadgeUIInfo__UnlockBadge.m_ptr(i, false);
        g_shouldUnlockBadges = false;
    }

    if (g_pSkillToUpgrade) {
        Skill__SetPoints.m_ptr(g_pSkillToUpgrade, g_pointsToUpgrade, 1);
        g_pSkillToUpgrade = nullptr;
    }

    if (g_shouldAddAllGear)     { ConsoleManager__CONSOLE_add_all_gear.m_ptr();      g_shouldAddAllGear = false; }
    if (g_shouldAddRevolver)    { ConsoleManager__CONSOLE_revolver.m_ptr();          g_shouldAddRevolver = false; }
    if (g_shouldAddBow)         { ConsoleManager__CONSOLE_bow.m_ptr();               g_shouldAddBow = false; }
    if (g_shouldAddFlaregun)    { ConsoleManager__CONSOLE_flaregun.m_ptr();          g_shouldAddFlaregun = false; }
    if (g_shouldAddRifle)       { ConsoleManager__CONSOLE_rifle.m_ptr();             g_shouldAddRifle = false; }
    if (g_shouldAddBearspear)   { ConsoleManager__CONSOLE_bearspear.m_ptr();         g_shouldAddBearspear = false; }
    if (g_shouldRevealMap)      { ConsoleManager__CONSOLE_map_reveal.m_ptr();        g_shouldRevealMap = false; }
    if (g_shouldUnlockFeats)    { ConsoleManager__CONSOLE_feat_unlock_all.m_ptr();   g_shouldUnlockFeats = false; }
    if (g_shouldSave)           { GameManager__SaveGameAndDisplayHUDMessage.m_ptr(); g_shouldSave = false; }
    if (g_shouldEnterFly)       { ConsoleManager__CONSOLE_fly.m_ptr();               g_shouldEnterFly = false; }
    if (g_shouldUnlockAch) { 
        System::Array<int32_t>* pVals = Enum__GetValues.m_ptr(Class::Find("Assembly-CSharp", "", "Achievement")->SystemType());
        for (uintptr_t i = 0; i < pVals->Length(); ++i)
            AchievementManager__UnlockAchievement.m_ptr(pVals->Data()[i]);
        g_shouldUnlockAch = false;
    }

    GameManager__Update.m_hookOrig(__this);
}

static void Hooked_GearItem__Degrade(GearItem* __this, float hp) {
    if (!g_itemsDontDegrade)
        GearItem__Degrade.m_hookOrig(__this, hp);
}

static void Hooked_GunItem__RemoveNextFromClip(GunItem* __this) {
    if (g_infAmmo) {
        GunItem__AddRoundsToClip.m_ptr(__this, __this->m_ClipSize() - __this->m_RoundsInClip(), 100);
        return;
    }
    GunItem__RemoveNextFromClip.m_hookOrig(__this);
}

static void Hooked_Hunger__UpdateCalorieReserves(Hunger* __this) {
    if (g_noHunger)
        __this->m_CurrentReserveCalories() = __this->m_MaxReserveCalories();
    Hunger__UpdateCalorieReserves.m_hookOrig(__this);
}

static void Hooked_IceCrackingManager__Update(IceCrackingManager* __this) {
    if (g_noCrackingIce) {
        __this->m_NumTriggersInside() = __this->m_NumFallTriggersInside() = 0;
        auto pTriggers = __this->m_IceFallTriggers();
        for (int32_t i = 0; i < pTriggers->Lenght(); ++i)
            pTriggers->Data()[i]->m_PlayerInTrigger() = false;
    }
    IceCrackingManager__Update.m_hookOrig(__this);
}

static void Hooked_InputManager__ProcessInput(void* context) {
    if (!HaxSdk::GetGlobals().m_visible)
        InputManager__ProcessInput.m_hookOrig(context);
}

static void Hooked_Inventory__Update(Inventory* __this) {
    if (g_shouldFixInventory) {
        FixItemsFromInventory(__this);
        g_shouldFixInventory = false;
    }
    Inventory__Update.m_hookOrig(__this);
}

static void Hooked_PlayerManager__Update(PlayerManager* __this) {
    if (g_pGearToGive) {
        PlayerManager__InstantiateItemInPlayerInventory.m_ptr(__this, g_pGearToGive, 1, 1.f, 0);
        g_pGearToGive = nullptr;
    }
    PlayerManager__Update.m_hookOrig(__this);
}

static void Hooked_PlayerMovement__AddSprintStamina(PlayerMovement* __this, float stamina) {
    if (g_infStamina)
        __this->m_SprintStamina() = __this->m_MaxSprintStamina();
    PlayerMovement__AddSprintStamina.m_hookOrig(__this, stamina);
}

static void Hooked_Thirst__Update(Thirst* __this) {
    if (g_noThirst)
        __this->m_CurrentThirst() = 0.f;
    Thirst__Update.m_hookOrig(__this);
}

static bool Hooked_TimedHoldInteraction__PerformHold(TimedHoldInteraction* __this) {
    if (g_instantOpen)
        __this->_HoldTime_k__BackingField() = 0.f;
    return TimedHoldInteraction__PerformHold.m_hookOrig(__this);
}

static void Hooked_TorchItem__Update(TorchItem* __this) {
    if (g_infTorch)
        __this->m_ElapsedBurnMinutes() = 0.f;
    TorchItem__Update.m_hookOrig(__this);
}

static void Hooked_WeatherTransition__Update(void* __this) {
    if (g_shouldSetWeather) {
        WeatherTransition__ForceUnmanagedWeatherStage.m_ptr(__this, g_curWeather, 0.f);
        g_shouldSetWeather = false;
    }
    WeatherTransition__Update.m_hookOrig(__this);
}

static void Hooked_vp_FPSPlayer__Start(vp_FPSPlayer* __this) {
    vp_FPSPlayer__Start.m_hookOrig(__this);
    AddLightToPlayer(__this, g_pLightGo, g_lightActive);
}

static void Hooked_vp_FPSShooter__Fire(vp_FPSShooter* __this) {
    if (g_neverJam)
        __this->m_Weapon()->m_GunItem()->m_IsJammed() = false;
    vp_FPSShooter__Fire.m_hookOrig(__this);
}
}