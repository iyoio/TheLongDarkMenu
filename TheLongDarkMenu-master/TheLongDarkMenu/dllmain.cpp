#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <iostream>
#include <fstream>
#include <string>
#include <format>

#include "haxsdk.h"
#include "cheat/storymode/storymode_cheat.h"
#include "cheat/wintermute/wintermute_cheat.h"

HMODULE hCheatModule;

static bool storymode = true;

void HaxSdk::DoOnceBeforeRendering() {
    storymode ? StoryMode::DoOnceBeforeRendering() : Wintermute::DoOnceBeforeRendering();
}

void HaxSdk::RenderBackground() {
    storymode ? StoryMode::RenderBackground() : Wintermute::RenderBackground();
}

void HaxSdk::RenderMenu() {
    storymode ? StoryMode::RenderMenu() : Wintermute::RenderMenu();
}

static void Start() {
    HaxSdk::InitLogger(false);
    HaxSdk::InitializeBackendData();
    HaxSdk::InitializeUnityData();
    storymode = (Class::TryFind("Assembly-CSharp", "", "Panel_EpisodeContinue") == nullptr);
    storymode ? StoryMode::Initialize() : Wintermute::Initialize();
    HaxSdk::ImplementImGui(GraphicsApi_Any);
}

bool __stdcall DllMain(HMODULE module, DWORD reason, LPVOID lpvReserved) {
    hCheatModule = module;
    if (reason == DLL_PROCESS_ATTACH) {
        DisableThreadLibraryCalls(module);
        CreateThread(NULL, 0, (LPTHREAD_START_ROUTINE)Start, NULL, 0, NULL);
    }
    return true;
}