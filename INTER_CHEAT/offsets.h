#pragma once
#include "sdk/client_dll.hpp"
#include "sdk/offsets.hpp"
#include <Windows.h>
namespace dll = cs2_dumper::offsets::client_dll;

namespace client = cs2_dumper::schemas::client_dll;

namespace offsets {
	//实体列表
	inline DWORD64 EntityList = dll::dwEntityList;
	//本地玩家控制器
	inline DWORD64 LocalPlayerController = dll::dwLocalPlayerController;
	//本地玩家Pamn
	inline DWORD64 LocalPlayerPawn = dll::dwLocalPlayerPawn;
	//视图矩阵
	inline DWORD64 ViewMatrix = dll::dwViewMatrix;

	struct PlayerPawn {
		DWORD BulletServices = client::C_CSPlayerPawn::m_pBulletServices;
		DWORD CameraServices = client::C_BasePlayerPawn::m_pCameraServices;
		DWORD pClippingWeapon = client::C_CSPlayerPawnBase::m_pClippingWeapon;


		//玩家pawn
		DWORD hPawn = client::CBasePlayerController::m_hPawn;
		//是否开镜
		DWORD isScoped = client::C_CSPlayerPawn::m_bIsScoped;
		//是否正在拆弹
		DWORD isDefusing = client::C_CSPlayerPawn::m_bIsDefusing;
		//当前护甲值
		DWORD CurrentArmor = client::C_CSPlayerPawn::m_ArmorValue;
		//当前血量
		DWORD Health = client::C_BaseEntity::m_iHealth;
		//玩家阵营
		DWORD iTeamNum = client::C_BaseEntity::m_iTeamNum;
		//玩家名称
		DWORD PlayerName = client::CBasePlayerController::m_iszPlayerName;
		//免疫时间
		DWORD ImmuneTine = client::C_CSPlayerPawnBase::m_fImmuneToGunGameDamageTime;
		//玩家朝向
		DWORD ViewDirectionX = client::C_CSPlayerPawnBase::m_angEyeAngles;
		//玩家坐标
		DWORD x = client::C_Beam::m_fHaloScale;
		DWORD y = client::C_Beam::m_fAmplitude;
		DWORD z = client::C_Beam::m_fStartFrame;
		//骨骼
		DWORD m_pBone = 0x38;
		DWORD m_ppBone = 0x240 + 0x0;
		//武器
		DWORD pWeaponName = client::C_CSPlayerPawnBase::m_pClippingWeapon;
		//位置
		DWORD pos = client::C_CSPlayerPawn::m_szLastPlaceName;
		//后座力角度
		DWORD aimPunchAngle = client::C_CSPlayerPawn::m_aimPunchAngle;
		DWORD aimPunchCache = client::C_CSPlayerPawn::m_aimPunchCache;
		//FOV
		DWORD FOV = client::CCSPlayerBase_CameraServices::m_iFOV;
		//持枪FOV
		DWORD WeaponFOV = client::CBasePlayerController::m_iDesiredFOV;
		//身体状态
		DWORD fFlags = client::C_BaseEntity::m_fFlags;
		//速度
		DWORD AbsVelocity = client::C_BaseEntity::m_vecVelocity;


	}; PlayerPawn Pawn;
	

}

