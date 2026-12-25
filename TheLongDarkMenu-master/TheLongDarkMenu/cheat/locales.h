#pragma once

#define RUS(t) reinterpret_cast<const char*>(u8 ## t)

namespace Locales {
    static const char* ALL_AFFLICTIONS[2]   = { "All",              RUS("Все") };
    static const char* BLOOD_LOSS[2]        = { "Blood loss",       RUS("Потеря крови") };
    static const char* BROKEN_BODY[2]       = { "Broken body",      RUS("Сломленное тело") };
    static const char* BROKEN_RIB[2]        = { "Broken rib",       RUS("Сломанное ребро") };
    static const char* BURNS[2]             = { "Burns",            RUS("Ожоги") };
    static const char* EL_BURNS[2]          = { "Electric burns",   RUS("Электрические ожоги") };
    static const char* CABIN_FEVER[2]       = { "Cabin fever",      RUS("Клаустрофобия") };
    static const char* CHEATED_DEATH[2]     = { "Cheated death",    RUS("Штраф за обман смерти") };
    static const char* DYSENTERY[2]         = { "Dysentery",        RUS("Дизентерия") };
    static const char* FOOD_POISON[2]       = { "Food poisoning",   RUS("Пищевое отравление") };
    static const char* FROSTBITE[2]         = { "Frostbite",        RUS("Обморожение") };
    static const char* HYPOTHERMIA[2]       = { "Hypothermia",      RUS("Переохлаждение") };
    static const char* INFECTION[2]         = { "Infection",        RUS("Инфекция") };
    static const char* PARASITES[2]         = { "Parasites",        RUS("Паразиты") };
    static const char* POOR_CIRCULATION[2]  = { "Frigid bones",     RUS("Холодные кости") };
    static const char* SOUR_STOMACH[2]      = { "Sour stomach",     RUS("Несварение желудка") };
    static const char* SPRAINED_ANKLE[2]    = { "Sprained ankle",   RUS("Вывих лодыжки") };
    static const char* SPRAINED_WRIST[2]    = { "Sprained wrist",   RUS("Вывих запястья") };
    static const char* UNSETTLED_SLEEP[2]   = { "Haunted mind",     RUS("Одержимый разум") };
    static const char* WEAK_CONSTITUTION[2] = { "Diminished form",  RUS("Ослабленная форма") };
    static const char* WEAK_JOINTS[2]       = { "Rheumatic joints", RUS("Ревматизм суставов") };

    static const char* AURORA_BEAR[2]       = { "Aurora Bear",      RUS("Медведь (Полярное сияние)") };
    static const char* AURORA_WOLF[2]       = { "Aurora Wolf",      RUS("Волк (Полярное сияние)") };
    static const char* AURORA_GREY_WOLF[2]  = { "Aurora Timberwolf",RUS("Лесной Волк (Полярное сияние)") };
    static const char* BEAR[2]              = { "Bear",             RUS("Медведь") };
    static const char* OLD_BEAR[2]          = { "Old Bear",         RUS("Старина Медведь") };
    static const char* GREY_WOLF[2]         = { "Timberwolf",       RUS("Лесной Волк") };
    static const char* MOOSE[2]             = { "Moose",            RUS("Лось") };
    static const char* RABBIT[2]            = { "Rabbit",           RUS("Кролик") };
    static const char* STAG[2]              = { "Stag",             RUS("Олень") };
    static const char* DOE[2]               = { "Doe",              RUS("Лань") };
    static const char* WOLF[2]              = { "Wolf",             RUS("Волк") };
    static const char* PTARMIGAN[2]         = { "Ptarmigan",        RUS("Куропатка") };
    static const char* COUGAR[2]            = { "Cougar",           RUS("Пума") };

    static const char* PLAYER_TAB[2]        = { "Player",           RUS("Игрок") };
    static const char* GEAR_TAB[2]          = { "Gear",             RUS("Снаряжение") };
    static const char* WORLD_TAB[2]         = { "World",            RUS("Мир") };
    static const char* MISC_TAB[2]          = { "Miscellaneous",    RUS("Разное") };

    static const char* INVENTORY[2]         = { "Inventory",        RUS("Инвентарь") };
    static const char* GEAR_ADD[2]          = { "Gear##Add",        RUS("Снаряжение##Add") };
    static const char* ADD_GEAR[2]          = { "Add##Gear",        RUS("Добавить##Gear") };
    static const char* ADD_ALL_GEAR[2]      = { "Add All Gear",     RUS("Добавить Все Снаряжение") };
    static const char* ZERO_WEIGHT[2]       = { "Zero Weight",      RUS("Нулевой Вес") };
    static const char* REPAIR_ALL_ITEMS[2]  = { "Repair All Items", RUS("Починить Все Предметы") };
    static const char* ITEMS_DEGRADE[2]     = { "Items Dont Degrade",           RUS("Предметы Не Портятся") };
    static const char* NO_WET[2]            = { "No Wet",           RUS("Одежда Не Намокает") };
    static const char* INFINITE_FLARE[2]    = { "Unlimited Flare Duration",     RUS("Бесконечный Фальшфейер") };

    static const char* ENVIRONMENT[2]       = { "Environment",      RUS("Окружение") };
    static const char* INFINITE_CAMPFIRE[2] = { "Unlimited Campfire Duration",  RUS("Бесконечный Костер") };
    static const char* INFINITE_TORCH[2]    = { "Unlimited Torch Duration",     RUS("Бесконечный Факел") };
    static const char* FAST_INTERACTION[2]  = { "Fast Interactions",RUS("Быстрое Взаимодействие") };
    static const char* FAST_OPEN[2]         = { "Fast Open Containers",         RUS("Быстрое Открытие Контейнеров") };
    
    static const char* CRAFT[2]             = { "Craft",            RUS("Крафт") };
    static const char* FREE_CRAFT[2]        = { "Make Crafting Free",           RUS("Бесплатный крафт") };
    static const char* UNLOCK_BLUEPRINTS[2] = { "Unlock All Blueprints",        RUS("Открыть Все Рецепты") };
    static const char* FAST_CRAFT[2]        = { "Fast Crafting",    RUS("Быстрый Крафт") };

    static const char* WEAPONS[2]           = { "Weapons",          RUS("Оружие") };
    static const char* GET_BOW[2]           = { "Get Bow",          RUS("Получить Лук") };
    static const char* GET_FLAREGUN[2]      = { "Get Flaregun",     RUS("Получить Ракетницу") };
    static const char* GET_RIFLE[2]         = { "Get Rifle",        RUS("Получить Ружье") };
    static const char* GET_BEARSPEAR[2]     = { "Get Bearspear",    RUS("Получить Копье") };
    static const char* AIM_SWAY[2]          = { "Disable Aim Sway", RUS("Отключить Качание") };
    static const char* AIM_SHAKE[2]         = { "Disable Aim Shake",RUS("Отключить Тряску") };
    static const char* AIM_BREATHING[2]     = { "Disable Aim Breathing",        RUS("Отключить Дыхание") };
    static const char* AIM_STAMINA[2]       = { "Disable Aim Stamina",          RUS("Отключить Стамину") };
    static const char* AIM_DEPTH_OF_FIELD[2]= { "Disable Aim Depth Of Field",   RUS("Отключить Размытие") };
    static const char* INFINITE_AMMO[2]     = { "Infinite Ammo",    RUS("Бесконечные Патроны") };
    static const char* NEVER_JAMMED[2]      = { "Never Jammed",     RUS("Не Заклинивает") };

    static const char* REVOLVER[2]          = { "Revolver",         RUS("Револьвер") };
    static const char* ADD_REVOLVER[2]      = { "Own",              RUS("Получить") };
    static const char* NO_RECOIL[2]         = { "No Recoil",        RUS("Нет Отдачи") };

    static const char* GAME[2]              = { "Game",             RUS("Игра") };
    static const char* SAVE[2]              = { "Save",             RUS("Сохраниться") };
    static const char* UNLOCK_FEATS[2]      = { "Unlock All Feats", RUS("Открыть Все Значки Подвигов") };
    static const char* UNLOCK_BADGES[2]     = { "Unlock Badges",    RUS("Открыть Все Значки Испытаний") };
    static const char* UNLOCK_ACHIEVS[2]    = { "Unlock All Achievements",      RUS("Открыть Все Достижения") };
    static const char* ENABLE_CONSOLE[2]    = { "Enable Console",   RUS("Включить консоль") };

    static const char* STATS[2]             = { "Stats",            RUS("Статы") };
    static const char* INFINITE_STAMINA[2]  = { "Infinite Stamina", RUS("Бесконечная Выносливость") };
    static const char* MAX_TEMPERATURE[2]   = { "Always Warm",      RUS("Всегда Тепло") };
    static const char* NO_HUNGER[2]         = { "No Hunger",        RUS("Нет Голода") };
    static const char* NO_THIRST[2]         = { "No Thirst",        RUS("Нет Жажды") };
    static const char* NO_FATIGUE[2]        = { "No Fatigue",       RUS("Нет Утомления") };

    static const char* MOVEMENT[2]          = { "Movement",         RUS("Передвижение") };
    static const char* SPEED_MULT[2]        = { "Acceleration",     RUS("Ускорение") };
    static const char* NO_FALL_DAMAGE[2]    = { "No Fall Damage",   RUS("Нет Урона От Падения") };
    static const char* ENTER_FLY_MODE[2]    = { "Enter Fly Mode",   RUS("Войти В Режим Полета") };
    static const char* ILLUMINATE[2]        = { "Illuminate Around",RUS("Освещать Вокруг") };

    static const char* HEALTH[2]            = { "Health",           RUS("Здоровье") };
    static const char* GODMODE[2]           = { "Godmode",          RUS("Бессмертие") };
    static const char* AFFLICTION[2]        = { "Affliction",       RUS("Недуг") };
    static const char* CURE[2]              = { "Cure",             RUS("Вылечить") };
    static const char* APPLY[2]             = { "Apply",            RUS("Наложить") };
    static const char* SKILLS[2]            = { "Skills",           RUS("Навыки") };

    static const char* WEATHER[2]           = { "Weather",          RUS("Погода") };
    static const char* SET_TEMP[2]          = { "Fix Temperature",  RUS("Зафиксировать Температуру") };
    static const char* TEMP[2]              = { "Value",            RUS("Значение") };
    static const char* SPEED_UP_CLOCK[2]    = { "Speed Up Time",    RUS("Ускорить Время") };
    static const char* NO_CRACKING_ICE[2]   = { "No Cracking Ice",  RUS("Лед Не Проламывается") };
    static const char* WEATHER_SET[2]       = { "Weather##Set",     RUS("Погода##Set") };
    static const char* SET_WEATHER[2]       = { "Set##Weather",     RUS("Установить##Weather") };

    static const char* ANIMALS[2]           = { "Animals",          RUS("Животные") };
    static const char* GHOST[2]             = { "Animals Cant See You", RUS("Животные не видят вас") };
    static const char* CARCASS_NO_FREEZE[2] = { "Carcass Never Frozen", RUS("Туша Не Замерзает") };
    static const char* ANIMALS_ESP[2]       = { "ESP",              RUS("Видеть Сквозь Стены") };
    static const char* INSTANT_KILLS[2]     = { "Instant Kills",    RUS("Мгновенные Убийства") };
    static const char* ANIMAL_SPAWN[2]      = { "Animal##Spawn",    RUS("Животное##Spawn") };
    static const char* SPAWN_ANIMAL[2]      = { "Spawn##Animal",    RUS("Заспавнить##Animal") };

    static const char* MAP[2]               = { "Map",              RUS("Карта") };
    static const char* REVEAL_MAP[2]        = { "Reveal Map",       RUS("Раскрыть Карту") };
    static const char* SHOW_PLAYER[2]       = { "Show Player On Map", RUS("Показывать Игрока На Карте") };

    static const char* SETTINGS[2]          = { "Settings",         RUS("Настройки") };
    static const char* HOTKEY[2]            = { "Hotkey##LANG",     RUS("Клавиша##Lang") };
    static const char* SHOWHIDE[2]          = { "Show / Hide Cheat Menu", RUS("Показать / Спрятать Меню") };
    static const char* ITEMS[2]             = { "Items",            RUS("Предметы") };
    static const char* FIRE[2]              = { "Fire",             RUS("Огонь") };
    static const char* AIMING[2]            = { "Aiming",           RUS("Прицеливание") };
    static const char* UNLOCKABLES[2]       = { "Unlockables",      RUS("Открываемое") };
    static const char* IGNORE_LOCKS[2]      = { "Ignore Locks",     RUS("Игнорировать Замки") };

    static const char* FAST_INTERACTION_HINT[2] = { "Fast open ontainers, doors, etc.", RUS("Открытие ящиков, дверей и тд.") };
    static const char* ENTER_FLY_MODE_HINT[2]   = { "Space - ground\nESC - cancel\nLMB - Slow down\nRMB - Speed up", RUS("Пробел - приземлиться\nESC - отмена\nЛКМ - Замедлиться\nПКМ - Ускориться") };

    static const char* LANGUAGE[2]              = { "Language",         RUS("Язык") };
    static const char* KEYBIND_CONSOLE[2]   = { "Hotkey##Console",  RUS("Клавиша##Console") };
    static const char* OPENCLOSE[2]         = { "Open / Close Console",  RUS("Открыть / Закрыть Консоль") };


    static const char* WATERMARK_TEXT[2]    = { "Exclusively on Patreon", RUS("Эксклюзивно на Бусти") };
}