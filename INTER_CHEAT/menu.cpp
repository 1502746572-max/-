#include "menu.h"
#include <chrono>

static int Buttonthis = 1;
bool showMenu = true;
bool openBegin = false;

void initMenu()
{
    Menu::Aimbot = false;
    Menu::AutoAiminterval = 20; Menu::Improvethehitrate = false;
    Menu::Team = false;
    Menu::box = true;
    Menu::Bone = true; Menu::BokehBone = false;

    Menu::boxcolor = { 255,255,255,255 };
    Menu::visiblebonecolor = { 0,255,0,255 };
    Menu::novisiblebonecolor = { 255,0,0,255 };
    Menu::playnamecolor = { 255,255,255,255 };
}


void DrawMenu()
{
    //显示\隐藏菜单 INS键
    static std::chrono::time_point LastTimePoint = std::chrono::steady_clock::now();
    auto CurTimePoint = std::chrono::steady_clock::now();
    if (GetAsyncKeyState(VK_INSERT) &&
        (CurTimePoint - LastTimePoint >= std::chrono::milliseconds(200)))
    {
        showMenu = !showMenu;
        LastTimePoint = CurTimePoint;
    }

    if (showMenu)
    {
        ImGui::SetNextWindowSize(ImVec2(650, 500));

        ImGuiStyle& style = ImGui::GetStyle();
        style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.2f, 0.2f, 0.2f, 1.0f);
        style.FrameRounding = 3.0f;

        ImGui::Begin(u8"Violet", &openBegin, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize);

        if (ImGui::Button(u8"Aimbot", { 80,20 }))
        {
            Buttonthis = 1;
        }
        ImGui::SameLine(NULL, 25);
        if (ImGui::Button(u8"View", { 80,20 }))
        {
            Buttonthis = 2;
        }

        if (Buttonthis == 1)
        {
            ImGui::Checkbox(u8"自瞄", &Menu::Aimbot);
            ImGui::Checkbox(u8"自动开枪", &Menu::AutoAim);
            ImGui::SliderInt(u8"开枪间隔", &Menu::AutoAiminterval, 20, 500, "%d");
            ImGui::SameLine(NULL, 10.0f);
            ImGui::Checkbox(u8"提高命中率", &Menu::Improvethehitrate);
        }
        if (Buttonthis == 2)
        {
            ImGui::Checkbox(u8"队友", &Menu::Team);
            ImGui::Checkbox(u8"方框", &Menu::box);
            ImGui::SameLine(NULL, 20.0f);
            ImGui::ColorEdit3(u8"方框颜色", (float*)&Menu::boxcolor, 1000);
            ImGui::Checkbox(u8"骨骼", &Menu::Bone); ImGui::SameLine(NULL, 20.0f); ImGui::Checkbox(u8"虚化", &Menu::BokehBone);
            ImGui::SameLine(NULL, 20.0f);
            ImGui::ColorEdit3(u8"骨骼可视颜色", (float*)&Menu::visiblebonecolor, 1000);
            ImGui::SameLine(NULL, NULL);
            ImGui::ColorEdit3(u8"骨骼不可视颜色", (float*)&Menu::novisiblebonecolor, 1000);
            ImGui::Checkbox(u8"血量", &Menu::health);
            ImGui::Checkbox(u8"名称", &Menu::playname);
            ImGui::SameLine(NULL, 20.0f);
            ImGui::ColorEdit3(u8"名称颜色", (float*)&Menu::playnamecolor, 1000);
        }
        ImGui::End();
    }
}