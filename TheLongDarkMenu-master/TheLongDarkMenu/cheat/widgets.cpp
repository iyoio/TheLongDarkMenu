#include "widgets.h"

#include "third_party/imgui/imgui.h"

void HaxWidgets::ShowTooltip(const char* tip) {
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled)) {
        ImGui::BeginTooltip();
        ImGui::Text(tip);
        ImGui::EndTooltip();
    }
}

void HaxWidgets::ShowHelpMarker(const char* tip) {
    ImGui::SameLine();
    ImGui::TextDisabled("(?)");
    ShowTooltip(tip);
}

bool HaxWidgets::DisabledButton(const char* label, bool enabled) {
    ImGui::BeginDisabled(!enabled);
    bool pressed = ImGui::Button(label);
    ImGui::EndDisabled();
    return pressed;
}

bool HaxWidgets::DisabledCheckbox(const char* label, bool* pFlag, bool condition) {
    bool tmp = false;
    bool enabled = condition && pFlag;
    ImGui::BeginDisabled(!enabled);
    bool pressed = ImGui::Checkbox(label, pFlag ? pFlag : &tmp);
    ImGui::EndDisabled();
    return pressed;
}