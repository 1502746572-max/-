#pragma once
#include "base.h"

namespace Game {
	inline float Matrix[4][4];

	struct PlayerInfo {

		char* ControllerAddr[3];
		char* PawnAddr;
		char* BoneAddr[2];
		int Health;
		int Team;
		char Name[100];
		float Axis[3];
		char WeaponClassName[100];
		char pos[100];
		float ImmuneTine;
		int isScoped;
		int fFlags;
		float box_size[4];

	};
	inline PlayerInfo LocalPaly;
	inline PlayerInfo AllPaly;

	void Fun();
	void GetPlayerInfo();
	bool Worldscreen2D(float world[3], float screen[2]);
	void GetLocalPlayerInfo();

	void* GetPlayerPawn(void* PlayerControllerAddr);
	bool The2Dboxsize();
}