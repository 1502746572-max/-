#include "game.h"
#include"menu.h"
#include "offsets.h"
#include "ESP.h"
void Game::Fun()
{
	DrawMenu();
	Game::GetPlayerInfo();

}

void Game::GetPlayerInfo()
{
	Game::GetLocalPlayerInfo();
	for (int i = 0; i < 32; i++)
	{

		Read(clientAddr + offsets::EntityList, &Game::AllPaly.ControllerAddr[0], 8);
	
		Read(Game::AllPaly.ControllerAddr[0] + 0x10, &Game::AllPaly.ControllerAddr[1], 8);
	   
		Read(Game::AllPaly.ControllerAddr[1] + 0x78 + i * 0x78, &Game::AllPaly.ControllerAddr[2], 8);

		if(Game::AllPaly.ControllerAddr[2] == Game::AllPaly.ControllerAddr[0]) continue;
		if(!Game::AllPaly.ControllerAddr[2]) continue;

		Game::AllPaly.PawnAddr = (char*)Game::GetPlayerPawn(Game::AllPaly.ControllerAddr[2]);

		Read(Game::AllPaly.PawnAddr + offsets::Pawn.Health, &Game::AllPaly.Health, 4);
		if (Game::AllPaly.Health <= 0) continue;
		Read(Game::AllPaly.PawnAddr + offsets::Pawn.iTeamNum, &Game::AllPaly.Team, 4);
		/*if (Menu::Team)
		{
			if(Game::AllPaly.Team == Game::LocalPaly.Team)
				continue;
		}*/
		Read(Game::AllPaly.PawnAddr + offsets::Pawn.isScoped, &Game::AllPaly.isScoped, 4);
		Read(Game::AllPaly.PawnAddr + offsets::Pawn.ImmuneTine, &Game::AllPaly.ImmuneTine, 4);
		Read(Game::AllPaly.ControllerAddr[2] + offsets::Pawn.PlayerName, &Game::AllPaly.Name, sizeof(Game::AllPaly.Name));
		Read(Game::AllPaly.ControllerAddr[2] + offsets::Pawn.pos, &Game::AllPaly.pos, sizeof(Game::AllPaly.pos));



		Read(Game::AllPaly.PawnAddr + offsets::Pawn.x, &Game::AllPaly.Axis[0], 4);
		Read(Game::AllPaly.PawnAddr + offsets::Pawn.y, &Game::AllPaly.Axis[1], 4);
		Read(Game::AllPaly.PawnAddr + offsets::Pawn.z, &Game::AllPaly.Axis[2], 4);
		Game::The2Dboxsize();
		ESP::DrawBox();
		if (Game::AllPaly.Axis[0] == 0 && Game::AllPaly.Axis[1] == 0 && Game::AllPaly.Axis[2] == 0) continue;

		
		//{//计算区
		//	Game::The2Dboxsize();
		//}

		//{//绘制区
		//	Game::The2Dboxsize();
		//	ESP::DrawBox();
		//	/*if (Menu::box)
		//	{
		//		ESP::DrawBox();
		//	}*/
		//}
		


	}
}
bool Game::Worldscreen2D(float world[3],  float screen[2]) {
	float x = Game::Matrix[0][0] * world[0] + Game::Matrix[0][1] * world[1] + Game::Matrix[0][2] * world[2] + Game::Matrix[0][3] * 1;
	float y = Game::Matrix[1][0] * world[0] + Game::Matrix[1][1] * world[1] + Game::Matrix[1][2] * world[2] + Game::Matrix[1][3] * 1;
	//float z = cheat::Matrix[2][0] * world[0] + cheat::Matrix[2][1] * world[1] + cheat::Matrix[2][2] * world[2] + cheat::Matrix[2][3];
	float w = Game::Matrix[3][0] * world[0] + Game::Matrix[3][1] * world[1] + Game::Matrix[3][2] * world[2] + Game::Matrix[3][3] * 1;
	if (w < 0.01f)return false;

	x = x / w;
	y = y / w;
	float halfwide = g_size.x * 0.5f;
	float halfhigh = g_size.y * 0.5f;
	screen[0] = (halfwide * x) + (halfwide + x);
	screen[1] = (-(halfhigh * y) + (halfhigh + y));
	return true;
}

void Game::GetLocalPlayerInfo() {
	Read(clientAddr + offsets::ViewMatrix, &Game::Matrix, sizeof(Game::Matrix));

	Read(clientAddr + offsets::LocalPlayerController, &Game::LocalPaly.ControllerAddr[0], 8);
	Read(clientAddr + offsets::LocalPlayerPawn,&Game::LocalPaly.PawnAddr, 8);
	Read(Game::LocalPaly.PawnAddr + offsets::Pawn.iTeamNum, &Game::LocalPaly.Team, 4);
	Read(Game::LocalPaly.PawnAddr + offsets::Pawn.isScoped, &Game::LocalPaly.isScoped, 4);
	char* Lin_WeaponName[3];

	Read(Game::LocalPaly.PawnAddr + offsets::Pawn.pWeaponName, &Lin_WeaponName[0], 8);
	Read(Lin_WeaponName[0] + 0x10 , &Lin_WeaponName[1], 8);
	Read(Lin_WeaponName[1] + 0x20 , &Lin_WeaponName[2], 8);
	Read(Lin_WeaponName[2] + 0x0,&Game::LocalPaly.WeaponClassName,sizeof (Game::LocalPaly.WeaponClassName));


	Read(Game::LocalPaly.PawnAddr + offsets::Pawn.m_pBone, &Game::LocalPaly.BoneAddr[0], 8);
	Read(Game::LocalPaly.BoneAddr[0] + offsets::Pawn.m_ppBone, &Game::LocalPaly.BoneAddr[1], 8);

	char* Lin_headBone = Game::LocalPaly.BoneAddr[1] + (7 - 1) * 32;
	Read(Lin_headBone, &Game::LocalPaly.Axis[0], 4);
	Read(Lin_headBone + 0x4, &Game::LocalPaly.Axis[1], 4);
	Read(Lin_headBone + 0x8, &Game::LocalPaly.Axis[2], 4);
}

void* Game::GetPlayerPawn(void* PlayerControllerAddr)
{
	using GGetPawn = void* (*)(void*);
	GGetPawn GetPawn = (GGetPawn)(clientAddr + 0x5A5C50);
	void* PlayerPawn = GetPawn(PlayerControllerAddr);
	if (PlayerPawn) return PlayerPawn;
	return nullptr;
}
//__int64 __fastcall sub_5A5C50(__int64 a1)
//{
//	int v1; // edx
//	__int64 v2; // r9
//	_DWORD* v3; // rax
//
//	v1 = *(_DWORD*)(a1 + 1580);
//	if (v1 != -1
//		&& qword_19739F8
//		&& v1 != -2
//		&& (v2 = *(_QWORD*)(qword_19739F8 + 8 * ((unsigned __int64)(v1 & 0x7FFF) >> 9))) != 0
//		&& (v3 = (_DWORD*)(v2 + 120i64 * (v1 & 0x1FF))) != 0i64
//		&& v3[4] == v1)
//	{
//		return *(_QWORD*)v3;
//	}
//	else
//	{
//		return 0i64;
//	}
//}
bool Game::The2Dboxsize()
{
	float world_[3] = { Game::AllPaly.Axis[0], Game::AllPaly.Axis[1], Game::AllPaly.Axis[2] };
	float screen_[2];
	if (!Worldscreen2D(world_, screen_))
		return false;
	float world2_[3] = { Game::AllPaly.Axis[0], Game::AllPaly.Axis[1], Game::AllPaly.Axis[2] + 70 };
	float screen2_[2];
	if (!Worldscreen2D(world2_, screen2_))
		return false;

	Game::AllPaly.box_size[0] = screen2_[0] - (screen_[1] - screen2_[1]) / 4.f;
	
	Game::AllPaly.box_size[1] = screen2_[1];
	Game::AllPaly.box_size[2] = screen_[0] + (screen_[1] - screen2_[1]) / 4.f;
	Game::AllPaly.box_size[3] = screen_[1];
	printf("%f %f %f %f\n", Game::AllPaly.box_size[0], Game::AllPaly.box_size[1], Game::AllPaly.box_size[2], Game::AllPaly.box_size[3]);
	return true;

}