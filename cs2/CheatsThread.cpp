#include "CheatsThread.h"

#include <winnt.h>
#include <array>
#include <thread>

using namespace Cheats;


VOID UpdateMatrix()
{
	while (true)
	{
		Sleep(1);

		float matrix[4][4]{};
		if (!ProcessMgr.ReadMemory(gGame.GetMatrixAddress(), matrix, sizeof(matrix)))
			return;
		gGame.View.SetMatrix(matrix);
	}
}

VOID LoadLocalEntity()
{
	while (true)
	{
		try {
			Sleep(1);
			DWORD64 LocalControllerAddress = 0;
			DWORD64 LocalPawnAddress = 0;
			if (!ProcessMgr.ReadMemory(gGame.GetLocalControllerAddress(), LocalControllerAddress))
				continue;
			if (!ProcessMgr.ReadMemory(gGame.GetLocalPawnAddress(), LocalPawnAddress))
				continue;
			CEntity LocalPlayer;
			if (!LocalPlayer.UpdateController(LocalControllerAddress))
				continue;
			if (!LocalPlayer.UpdatePawn(LocalPawnAddress))
				continue;

			LocalEntityPlayer = LocalPlayer;
		}
		catch (const std::exception& ex) {
			//std::cout << "2: " << ex.what() << std::endl;
		}
	}
}
bool UpdatePlayer(int index, CEntity& Entity) {
	try {
		DWORD64 EntityAddress = 0;

		if (!ProcessMgr.ReadMemory<DWORD64>(gGame.GetEntityListEntry() + (index + 1) * 0x70, EntityAddress))
			return false;


		if (EntityAddress == LocalEntityPlayer.Controller.Address)
		{
			LocalEntityPlayer.LocalPlayerControllerIndex = index;
			return false;
		}


		if (!Entity.UpdateController(EntityAddress))
			return false;

		if (!Entity.UpdatePawn(Entity.Pawn.Address))
			return false;

		if (!Entity.IsAlive())
			return false;

		return true;
	}
	catch (const std::exception& ex) {
		//std::cout << "Catched exception while get player: " << ex.what() << std::endl;
	}
	return false;
}
VOID LoadEntity()
{
	while (true)
	{
		try {
			if (LocalEntityPlayer.Controller.Address == 0) {
				Sleep(1);
				continue;
			}

			std::array<CEntity, 64> candidates{};
			std::array<bool, 64> isValid{};
			constexpr int workerCount = 8;
			std::array<std::thread, workerCount> workers;
			for (int worker = 0; worker < workerCount; ++worker) {
				workers[worker] = std::thread([worker, &candidates, &isValid]() {
					for (int index = worker; index < static_cast<int>(candidates.size()); index += workerCount)
						isValid[index] = UpdatePlayer(index, candidates[index]);
				});
			}
			for (auto& worker : workers)
				worker.join();

			std::vector<CEntity> updatedEntityList;
			updatedEntityList.reserve(64);
			for (size_t i = 0; i < candidates.size(); ++i)
				if (isValid[i])
					updatedEntityList.push_back(std::move(candidates[i]));

			// Publish every completed snapshot: player identities can change while
			// the number of active players stays the same.
			{
				std::lock_guard<std::mutex> lock(EntityListMutex);
				EntityList = std::move(updatedEntityList);
			}
		}
		catch (const std::exception& ex) {
			//std::cout << "LoadEntity: " << ex.what() << std::endl;
		}
		Sleep(1);
	}
}

VOID UpdateEntityListEntry()
{
	while (true)
	{
		try {
			gGame.UpdateEntityListEntry();

			uintptr_t mapaddress;
			uintptr_t mapaddress2;


			ProcessMgr.ReadMemory(gGame.GetClientDLLAddress() + Offset::GlobalVars, mapaddress);

			ProcessMgr.ReadMemory(mapaddress + 0x0180, mapaddress2);

			ProcessMgr.ReadMemory(mapaddress2, mapname);

			Sleep(5000);
		}
		catch (const std::exception& ex) {
			//std::cout << "4: " << ex.what() << std::endl;
		}
		catch (const std::string& ex) {
			//std::cout << "4: " << ex << std::endl;
		}
		catch (...) {
			//std::cout << "4: " << std::endl;
		}
	}
}

VOID UpdateWeaponName(int index) {
	if (EntityList.size() <= index) return;
	EntityList[index].Pawn.GetWeaponName();
}

VOID UpdateVlue(int index) {

	std::vector<BoneJointPos> BonePosList;
	try {

		for (int i = 0; i < 30; i++)
		{
			Vec2 ScreenPos;
			bool IsVisible = false;

			if (EntityList.size() <= index) return;

			if (gGame.View.WorldToScreen(EntityList[index].TempBoneArray[i].Pos, ScreenPos))
				IsVisible = true;

			if (EntityList.size() <= index) return;
			BonePosList.push_back({ EntityList[index].TempBoneArray[i].Pos ,ScreenPos,IsVisible });
		}
		if (EntityList.size() <= index) return;

		EntityList[index].Pawn.BoneData.BonePosList = BonePosList;

		EntityList[index].Pawn.Pos = EntityList[index].TempPos;
		EntityList[index].Pawn.Health = EntityList[index].TempHealth;
		EntityList[index].Pawn.ViewAngle = EntityList[index].TempViewAngle;
		EntityList[index].Pawn.bSpottedByMask = EntityList[index].TempbSpottedByMask;

		BonePosList.clear();
	}
	catch (const std::exception& ex) {
		//std::cout << "UpdateVlue " << ex.what() << std::endl;
		BonePosList.clear();
	}
}

VOID ScatterReadThreads()
{
	while (true)
	{
		try {
			Sleep(1);
			std::lock_guard<std::mutex> lock(EntityListMutex);

			VMMDLL_SCATTER_HANDLE handle = ProcessMgr.CreateScatterHandle();

			for (int i = 0; i < EntityList.size(); i++)
			{
				ProcessMgr.AddScatterReadRequest(handle, EntityList[i].Pawn.BoneData.BoneArrayAddress, EntityList[i].TempBoneArray, 30 * sizeof(BoneJointData));
				ProcessMgr.AddScatterReadRequest(handle, EntityList[i].Pawn.Address + Offset::Pos, &EntityList[i].TempPos, sizeof(Vec3));
				ProcessMgr.AddScatterReadRequest(handle, EntityList[i].Pawn.Address + Offset::CurrentHealth, &EntityList[i].TempHealth, sizeof(int));
				ProcessMgr.AddScatterReadRequest(handle, EntityList[i].Pawn.Address + Offset::angEyeAngles, &EntityList[i].TempViewAngle, sizeof(Vec2));
				ProcessMgr.AddScatterReadRequest(handle, EntityList[i].Pawn.Address + Offset::bSpottedByMask, &EntityList[i].TempbSpottedByMask, sizeof(DWORD64));
			}
			ProcessMgr.ExecuteReadScatter(handle);

			for (int i = 0; i < EntityList.size(); i++)
				UpdateVlue(i);
		}
		catch (const std::exception& ex) {
			//std::cout << "5: " << ex.what() << std::endl;
		}
		catch (const std::string& ex) {
			//std::cout << "5: " << ex << std::endl;
		}
		catch (...) {
			//std::cout << "5: " << std::endl;
		}
	}
}

VOID UpdateWeaponNameThreads()
{
	while (true)
	{
		try {
			Sleep(100);
			std::lock_guard<std::mutex> lock(EntityListMutex);
			for (int i = 0; i < EntityList.size(); i++)
			{
				UpdateWeaponName(i);
			}
		}
		catch (const std::exception& ex) {
			//std::cout << "6: " << ex.what() << std::endl;
		}
		catch (const std::string& ex) {
			//std::cout << "6: " << ex << std::endl;
		}
		catch (...) {
			//std::cout << "6: " << std::endl;
		}
	}
}

VOID KeysCheckThread() {
	while (true)
	{
		Sleep(10);
		Keys::LeftKey = ProcessMgr.is_key_down(VK_LBUTTON);
		Keys::MenuKey = ProcessMgr.is_key_down(VK_F8);
		Keys::AimKey = ProcessMgr.is_key_down(AimControl::HotKey);
		Keys::TriggerKey = ProcessMgr.is_key_down(TriggerBot::HotKey);
	}
}
