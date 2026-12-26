#pragma once

#include "../radar/mapsdata.h"
#include "Game.h"
#include "Entity.h"
#include "AimBot.hpp"
#include "../radar/Radar.h"
#include "TriggerBot.h"
#include <mutex>


namespace Cheats
{
	void Menu();
	void RadarSetting(Base_Radar& Radar);
	void Run();
	inline CEntity LocalEntityPlayer;

	inline std::vector<CEntity> EntityList;
	inline std::mutex EntityListMutex;

	inline std::vector<CEntity> GetEntityListSnapshot()
	{
		std::lock_guard<std::mutex> lock(EntityListMutex);
		return EntityList;
	}

	inline char mapname[32];
}
