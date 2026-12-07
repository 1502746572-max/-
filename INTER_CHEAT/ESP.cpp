#include "ESP.h"
#include "menu.h"
void ESP::DrawBox()
{
	ImGui::GetBackgroundDrawList()->AddRect({Game::AllPaly.box_size[0], Game::AllPaly.box_size[1]},
		{Game::AllPaly.box_size[2], Game::AllPaly.box_size[3]}, ImColor(0, 255, 0), 5);

}