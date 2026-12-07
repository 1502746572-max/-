#pragma once
//#include "base.h"
//
//inline bool showMenu = true;
//void ShowImguiMenu();
//namespace Menu {
//
//	inline bool Aimbot = false; //自瞄
//	inline bool AutoAim = false; //自动瞄准
//	inline bool AutoOpen = false;//自动开镜
//	inline bool AutoStop = false;//自动停止
//	inline bool Forcedhead = false;//强制头部
//	inline bool DrawFov;
//	inline int Aimplace;    //自瞄部位
//	inline int Aimkey;      //自瞄热键
//	inline bool SilentAim;  //silent_aim
//
//
//	inline int FOV = 90;  ///视角
//	inline int WeaponFOV = 90;//武器视角
//	inline bool Team = false; //队伍标记
//	inline bool box = true; //方框标记
//	inline bool Bone = true; //骨骼标记
//	inline bool health = true; //血量显示
//	inline bool name = true; //名字显示
//	inline bool Weapon = true; //武器显示
//	inline bool playpos = false; //玩家位置显示
//	inline bool ScopedText = false; ///开镜
//
//
//	inline bool RabbitJump = false; //兔子跳
//
//	//color
//	inline ImColor visiblebonecolor = {191 ,0 ,255, 255}; //可见骨骼颜色
//	inline ImColor invisiblebonecolor = {165, 150, 255, 255}; //不可见骨骼颜色
//	inline ImColor boxcolor = {255, 255, 255, 255}; //方框颜色
//	inline ImColor bonecolor = visiblebonecolor; //骨骼颜色
//	inline ImColor playposcolor = {0, 0, 255, 255}; //玩家位置颜色
//	inline ImColor namecolor = {255, 255, 255, 255}; //名字颜色
//	inline ImColor weaponcolor = {0, 211, 255, 255}; //武器颜色
//	inline ImColor ScopedTextcolor = {0, 211, 255, 255}; //开镜文字颜色
//
//
//	inline float aaa = 0.0f; //测试用变量
//	namespace Draw
//	{
//		void DrawMenu();
//		void ShouMenu();
//		void ShouSaveWindow();
//	}
//	
//	class GeadientLine {
//	public:
//		static bool Render(ImVec2 size)
//		{
//			static ImColor gradient_colors[] =
//			{
//				ImColor(255, 0, 0),
//				ImColor(255, 255, 0),
//				ImColor(0, 255, 0),
//				ImColor(0, 255, 255),
//				ImColor(0, 0, 255),
//				ImColor(255, 0, 255),
//				ImColor(255, 0, 0)
//			};
//
//			ImDrawList* draw_list = ImGui::GetWindowDrawList();
//			ImVec2      screen_pos = ImGui::GetCursorScreenPos();
//
//			static int pos = 0;
//
//			if (size.x - pos == 0)
//				pos = 0;
//			else
//				pos += 1;
//			for (int i = 0; i < 6; i++)
//			{
//				ImVec2 item_spacing = ImGui::GetStyle().ItemSpacing;
//
//				auto render = [&](int displacement)
//					{
//						draw_list->AddRectFilledMultiColor(
//							ImVec2(screen_pos.x - item_spacing.x, screen_pos.y + i * (size.y / 6) - item_spacing.y),
//							ImVec2(screen_pos.x + item_spacing.x + item_spacing.x, screen_pos.y + (i + 1) * (size.y / 6) + item_spacing.y),
//							gradient_colors[i], gradient_colors[i + 1], gradient_colors[i + 1], gradient_colors[i]
//						);
//					};
//
//				render(pos); render(pos - size.x);
//			}
//
//			return true;
//		}
//	};
//	class GeadientLine_English{
//	public:
//		static bool Render(ImVec2 size)
//		{
//			static ImColor gradient_colors[] =
//			{
//				ImColor(255, 0, 0),
//				ImColor(255, 255, 0),
//				ImColor(0, 255, 0),
//				ImColor(0, 255, 255),
//				ImColor(0, 0, 255),
//				ImColor(255, 0, 255),
//				ImColor(255, 0, 0)
//			};
//
//			ImDrawList* draw_list = ImGui::GetWindowDrawList();
//			ImVec2      screen_pos = ImGui::GetCursorScreenPos();
//
//			static int pos = 0;
//
//			if (size.x - pos == 0)
//				pos = 0;
//			else
//				pos += 1;
//			for (int i = 0; i < 6; i++)
//			{
//				ImVec2 item_spacing = ImGui::GetStyle().ItemSpacing;
//
//				auto render = [&](int displacement)
//					{
//						draw_list->AddRectFilledMultiColor(
//							ImVec2(screen_pos.x - item_spacing.x, screen_pos.y + i * (size.y / 6) - item_spacing.y),
//							ImVec2(screen_pos.x + item_spacing.x + item_spacing.x, screen_pos.y + (i + 1) * (size.y / 6) + item_spacing.y),
//							gradient_colors[i], gradient_colors[i + 1], gradient_colors[i + 1], gradient_colors[i]
//						);
//					};
//
//				render(pos); render(pos - size.x);
//			}
//
//			return true;
//		}
//	};
//	class GeadientLine_Chinese {
//	public:
//		static bool Render(ImVec2 size)
//		{
//			static ImColor gradient_colors[] =
//			{
//				ImColor(255, 0, 0),
//				ImColor(255, 255, 0),
//				ImColor(0, 255, 0),
//				ImColor(0, 255, 255),
//				ImColor(0, 0, 255),
//				ImColor(255, 0, 255),
//				ImColor(255, 0, 0)
//			};
//
//			ImDrawList* draw_list = ImGui::GetWindowDrawList();
//			ImVec2      screen_pos = ImGui::GetCursorScreenPos();
//
//			static int pos = 0;
//
//			if (size.x - pos == 0)
//				pos = 0;
//			else
//				pos += 1;
//			for (int i = 0; i < 6; i++)
//			{
//				ImVec2 item_spacing = ImGui::GetStyle().ItemSpacing;
//
//				auto render = [&](int displacement)
//					{
//						draw_list->AddRectFilledMultiColor(
//							ImVec2(screen_pos.x - item_spacing.x, screen_pos.y + i * (size.y / 6) - item_spacing.y),
//							ImVec2(screen_pos.x + item_spacing.x + item_spacing.x, screen_pos.y + (i + 1) * (size.y / 6) + item_spacing.y),
//							gradient_colors[i], gradient_colors[i + 1], gradient_colors[i + 1], gradient_colors[i]
//						);
//					};
//
//				render(pos); render(pos - size.x);
//			}
//
//			return true;
//		}
//	};
//	class GeadientLine_English_CFG{
//	public:
//		static bool Render(ImVec2 size)
//		{
//			static ImColor gradient_colors[] =
//			{
//				ImColor(255, 0, 0),
//				ImColor(255, 255, 0),
//				ImColor(0, 255, 0),
//				ImColor(0, 255, 255),
//				ImColor(0, 0, 255),
//				ImColor(255, 0, 255),
//				ImColor(255, 0, 0)
//			};
//
//			ImDrawList* draw_list = ImGui::GetWindowDrawList();
//			ImVec2      screen_pos = ImGui::GetCursorScreenPos();
//
//			static int pos = 0;
//
//			if (size.x - pos == 0)
//				pos = 0;
//			else
//				pos += 1;
//			for (int i = 0; i < 6; i++)
//			{
//				ImVec2 item_spacing = ImGui::GetStyle().ItemSpacing;
//
//				auto render = [&](int displacement)
//					{
//						draw_list->AddRectFilledMultiColor(
//							ImVec2(screen_pos.x - item_spacing.x, screen_pos.y + i * (size.y / 6) - item_spacing.y),
//							ImVec2(screen_pos.x + item_spacing.x + item_spacing.x, screen_pos.y + (i + 1) * (size.y / 6) + item_spacing.y),
//							gradient_colors[i], gradient_colors[i + 1], gradient_colors[i + 1], gradient_colors[i]
//						);
//					};
//
//				render(pos); render(pos - size.x);
//			}
//
//			return true;
//		}
//	}; 
//	class GeadientLine_Chinese_CFG {
//	public:
//		static bool Render(ImVec2 size)
//		{
//			static ImColor gradient_colors[] =
//			{
//				ImColor(255, 0, 0),
//				ImColor(255, 255, 0),
//				ImColor(0, 255, 0),
//				ImColor(0, 255, 255),
//				ImColor(0, 0, 255),
//				ImColor(255, 0, 255),
//				ImColor(255, 0, 0)
//			};
//
//			ImDrawList* draw_list = ImGui::GetWindowDrawList();
//			ImVec2      screen_pos = ImGui::GetCursorScreenPos();
//
//			static int pos = 0;
//
//			if (size.x - pos == 0)
//				pos = 0;
//			else
//				pos += 1;
//			for (int i = 0; i < 6; i++)
//			{
//				ImVec2 item_spacing = ImGui::GetStyle().ItemSpacing;
//
//				auto render = [&](int displacement)
//					{
//						draw_list->AddRectFilledMultiColor(
//							ImVec2(screen_pos.x - item_spacing.x, screen_pos.y + i * (size.y / 6) - item_spacing.y),
//							ImVec2(screen_pos.x + item_spacing.x + item_spacing.x, screen_pos.y + (i + 1) * (size.y / 6) + item_spacing.y),
//							gradient_colors[i], gradient_colors[i + 1], gradient_colors[i + 1], gradient_colors[i]
//						);
//					};
//
//				render(pos); render(pos - size.x);
//			}
//
//			return true;
//		}
//	};

#include "base.h"
namespace Menu
{
    inline bool Aimbot;        //自瞄
    inline bool AutoAim;       //自动开枪
    inline int AutoAiminterval;//开枪间隔
    inline bool Improvethehitrate; //提高自动开枪的命中率
    inline bool Team;        //队友
    inline bool box;           //方框
    inline bool Bone;  inline bool BokehBone; //骨骼 //虚化骨骼 
    inline bool health;        //血量
    inline bool playname;      //名称

    inline ImColor boxcolor;            //方框颜色
    inline ImColor visiblebonecolor;    //可见骨骼颜色
    inline ImColor novisiblebonecolor;  //不可见骨骼颜色
    inline ImColor playnamecolor;       //名称颜色
}

void DrawMenu();
void initMenu();
