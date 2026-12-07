#/*include "cheat.h"
#include"menu.h"
void glow(uint64_t current);
void Traverse();


auto client_address = (uint64_t)GetModuleHandleA("client.dll");
auto entity_list_ptr = client_address + cs2_dumper::offsets::client_dll::dwEntityList;
auto entity_list = *((uint64_t*)entity_list_ptr);
auto entry = *((uint64_t*)entity_list + 0x10);

void Traverse()
{
	

	for (int i = 0; i < 64; i++)
	{
		auto controller = *((uint64_t*)(entry + i * 0x78));
		auto player_pawn = *(uint64_t*)(controller + cs2_dumper::schemas::client_dll::CCSPlayerController::m_hPlayerPawn);
		if (!player_pawn) {
			continue;
		}
	
		auto entry_2 = *(uint64_t*)(entity_list + 0x8 * ((player_pawn & 0x7fff) >> 9) + 0x10);
		auto current = *((uint64_t*)(entry_2 + 0x78 * (player_pawn & 0x1ff)));
		glow(current);
	}

}
void glow(uint64_t current)
{
	const auto glowColorOverride = current + cs2_dumper::schemas::client_dll::C_BaseModelEntity::m_Glow + cs2_dumper::schemas::client_dll::CGlowProperty::m_fGlowColor;
	const auto glowfunc = current + cs2_dumper::schemas::client_dll::C_BaseModelEntity::m_Glow + cs2_dumper::schemas::client_dll::CGlowProperty::m_bGlowing;
	*(uint64_t*)(glowColorOverride) = 0x800000FF;
	*(bool*)(glowfunc) = true;
}*/