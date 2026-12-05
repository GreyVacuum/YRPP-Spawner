/**
*  yrpp-spawner
*
*  Copyright(C) 2022-present CnCNet
*
*  This program is free software: you can redistribute it and/or modify
*  it under the terms of the GNU General Public License as published by
*  the Free Software Foundation, either version 3 of the License, or
*  (at your option) any later version.
*
*  This program is distributed in the hope that it will be useful,
*  but WITHOUT ANY WARRANTY; without even the implied warranty of
*  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
*  GNU General Public License for more details.
*
*  You should have received a copy of the GNU General Public License
*  along with this program.If not, see <http://www.gnu.org/licenses/>.
*/

#include "Spawner.h"
#include <Replay/ReplaySystem.h>

#include <CCFileClass.h>
#include <FPSCounter.h>
#include <HouseClass.h>
#include <PacketClass.h>
#include <ScenarioClass.h>
#include <SessionClass.h>
#include <Unsorted.h>
#include <Utilities/Debug.h>
#include <Utilities/Macro.h>


// MAX_MULTI_GAMES index used by the single-result MP score screen.
// The array supports multi-game (tournament) accumulation, but in RA2/YR's
// standard non-tournament MPScore dialog sub_5C98A0 only writes slot 0.
static constexpr int ScoreGameSlot = 0;

// Engine MP score array populated by sub_5C98A0 (0x5C98A0), the same data
// source as the in-game score screen. Each entry is 0x70 bytes. The per-game
// arrays support up to 4 accumulated games; standard screens only fill slot 0.
struct MPScoreEntryClass
{
	wchar_t Name[20];  // 0x00
	int Scheme;        // 0x28
	int Wins;          // 0x2C
	int Lost[4];       // 0x30
	int Kills[4];      // 0x40
	int Built[4];      // 0x50
	int Score[4];      // 0x60
};
static_assert(sizeof(MPScoreEntryClass) == 0x70, "Invalid size.");

static MPScoreEntryClass* const MPScores = reinterpret_cast<MPScoreEntryClass*>(0xA8D1FC);
static int* const MPScoreCount = reinterpret_cast<int*>(0xA8D580);

bool __forceinline IsStatisticsEnabled()
{
	// Never in a launch made to watch a replay: watching a game to its win/lose screen, or finishing
	// one taken over from playback, would otherwise overwrite the real stats.dmp.
	if (Spawner::Enabled && !SessionClass::IsCampaign() && !ReplaySystem::IsPlaybackRequested())
		return Main::GetConfig()->WriteStatistics || Spawner::GetConfig()->WriteStatistics;

	return false;
}

static void WriteDTALog()
{
	if (!Spawner::Enabled)
		return;

	if (!Spawner::GetConfig()->GenerateStatistics)
		return;

	CreateDirectoryA("debug", nullptr);

	CCFileClass file = CCFileClass("debug\\Statistic.log");
	if (!file.Open(FileAccessMode::Write))
		return;

	// Read from the SessionClass::MPScores array populated by sub_5C98A0, the
	// same data source as the in-game score screen. The array is filled after
	// MPScore_InitDialog (0x5C9D42) calls sub_5C98A0.
	const int count = *MPScoreCount;

	// Walk HouseClass::Array in the same order as sub_5C98A0 to map each
	// MPScores entry back to its HouseClass, so we can tell human players
	// from AI players. AI players are always named "Computer" regardless of
	// the localised UIName the game copies into the score array.
	int scoreIndex = 0;

	for (auto pHouse : HouseClass::Array)
	{
		// Same filter as sub_5C98A0: skip null, passive, and observer houses.
		if (!pHouse
			|| (pHouse->Type && pHouse->Type->MultiplayPassive)
			|| pHouse->IsObserver())
			continue;

		if (scoreIndex >= count)
			break;

		const auto& entry = MPScores[scoreIndex];

		const wchar_t* display_name = pHouse->IsHumanPlayer
			? entry.Name : L"Computer";

		char name[64] = { 0 };
		WideCharToMultiByte(CP_UTF8, 0, display_name, -1, name, sizeof(name), nullptr, nullptr);

		const char* result = entry.Wins ? "Winner" : "Loser";

		const int lost  = entry.Lost[ScoreGameSlot];
		const int kills = entry.Kills[ScoreGameSlot];
		const int built = entry.Built[ScoreGameSlot];
		const int score = entry.Score[ScoreGameSlot];

		char buffer[256] = { 0 };
		sprintf_s(buffer, "%s: %s\n Lost = %d\n Kills = %d\n Built = %d\n Score = %d\n",
			name, result, lost, kills, built, score);
		file.WriteBytes(buffer, static_cast<int>(strlen(buffer)));

		++scoreIndex;
	}

	char fpsBuffer[128] = { 0 };
	sprintf_s(fpsBuffer, "Game loop finished. Average FPS = %d\n",
		static_cast<int>(FPSCounter::GetAverageFrameRate()));
	file.WriteBytes(fpsBuffer, static_cast<int>(strlen(fpsBuffer)));

	file.Close();
}

// Write stats.dmp
DEFINE_HOOK(0x6C856C, SendStatisticsPacket_WriteStatisticsDump, 0x5)
{
	GET(void*, buf, EAX);
	const int lengthOfPacket = *reinterpret_cast<int*>(0xB0BD90);

	// A recording keeps the packet whether or not stats.dmp is written.
	ReplaySystem::RecordStatisticsPacket(buf, lengthOfPacket);

	if (IsStatisticsEnabled())
	{
		CCFileClass statsFile = CCFileClass("stats.dmp");
		if (statsFile.Open(FileAccessMode::Write))
		{
			statsFile.WriteBytes(buf, lengthOfPacket);
			statsFile.Close();
		}

		bool& bStatisticsPacketSent = *reinterpret_cast<bool*>(0xA8F900);
		bStatisticsPacketSent = true;

		return 0x6C87B8;
	}

	return 0;
}

DEFINE_HOOK(0x5C9D47, MPScore_InitDialog_WriteDTALog, 0x6)
{
	// sub_5C98A0 has just finished (called at 0x5C9D42), so the global
	// statistics array is now populated with the exact same Score shown
	// in-game (including the if(>0) filter and the winner bonus).
	WriteDTALog();
	return 0;
}

// Send AI player
// Dont send observer
DEFINE_HOOK(0x6C73F8, SendStatisticsPacket_HouseFilter, 0x6)
{
	enum { Send = 0x6C7406, DontSend = 0x6C7414 };

	if (IsStatisticsEnabled())
	{
		GET(HouseClass*, pHouse, EAX);

		const bool isMultiplayPassive = (pHouse && pHouse->Type && pHouse->Type->MultiplayPassive);
		const bool isObserver = (pHouse && pHouse->IsInitiallyObserver());

		return (isMultiplayPassive || isObserver)
			? DontSend
			: Send;
	}

	return 0;
}

// Use GameStockKeepingUnit instead IsWordDominationTour for GSKU Field
DEFINE_HOOK(0x6C7053, SendStatisticsPacket_SaveGameStockKeepingUnit, 0x6)
{
	if (IsStatisticsEnabled())
		return 0x6C7030;

	return 0;
}

// Add Field HASH
// And use UIMapName instead ScenarioName for SCEN Field
DEFINE_HOOK(0x6C735E, SendStatisticsPacket_AddField_HASH, 0x5)
{
	if (IsStatisticsEnabled())
	{
		LEA_STACK(PacketClass*, pPacket, STACK_OFFSET(0x83A4, -0x8394));
		pPacket->AddField<wchar_t*>((char*)"SCEN", Spawner::GetConfig()->UIMapName, sizeof(Spawner::GetConfig()->UIMapName));
		pPacket->AddField<char*>((char*)"HASH", Spawner::GetConfig()->MapHash);
		return 0x6C737D;
	}

	return 0;
}

// Add Field MYID
DEFINE_HOOK(0x6C7921, SendStatisticsPacket_AddField_MyId, 0x6)
{
	if (IsStatisticsEnabled())
	{
		LEA_STACK(PacketClass*, pPacket, STACK_OFFSET(0x83A8, -0x8394));
		GET(HouseClass*, pHouse, ESI);
		GET(char, id, EBX);

		if (pHouse == HouseClass::CurrentPlayer)
		{
			pPacket->AddField<LONG>((char*)"MYID", id - '0');
			pPacket->AddField<DWORD>((char*)"NKEY", 0);
			pPacket->AddField<DWORD>((char*)"SKEY", 0);
		}
	}

	return 0;
}

// Add Player Fields
DEFINE_HOOK(0x6C7989, SendStatisticsPacket_AddField_ALY, 0x6)
{
	if (IsStatisticsEnabled())
	{
		LEA_STACK(PacketClass*, pPacket, STACK_OFFSET(0x83A4, -0x8394));
		GET(HouseClass*, pHouse, ESI);
		const char id = *reinterpret_cast<char*>(0x841F43);

		char fieldALY[] = "ALY*";
		fieldALY[3] = id;
		pPacket->AddField<DWORD>(fieldALY, pHouse->Allies.data);

		char fieldBSP[] = "BSP*";
		fieldBSP[3] = id;
		pPacket->AddField<DWORD>(fieldBSP, pHouse->GetSpawnPosition());
	}

	return 0;
}

// Measure the game's duration with the scenario's elapsed timer rather than GameTimer, which started
// before the map loaded. Its time is TimeLeft (the running total) plus now - StartTime while running:
// saving the game restarts it, so StartTime alone would only count from the last save.
DEFINE_HOOK(0x6C882A, RegisterGameEndTime_CorrectDuration, 0x6)
{
	if (IsStatisticsEnabled())
	{
		GET(const int, now, EAX);
		const auto& timer = ScenarioClass::Instance->ElapsedTimer;

		int elapsed = timer.TimeLeft;
		if (timer.StartTime != -1)
			elapsed += now - timer.StartTime;

		R->ECX(now - elapsed);
		return 0x6C882A + 0x6;
	}

	return 0;
}

// The engine only counts captured buildings and crates in Internet games; count them in every
// recorded game. Score tracking only.
bool __forceinline ShouldCountForStatistics()
{
	return IsStatisticsEnabled()
		|| SessionClass::Instance.GameMode == GameMode::Internet
		|| ReplaySystem::IsRecordingActive();
}

DEFINE_HOOK(0x448524, BuildingClass_Captured_SendStatistics, 0x7)
{
	enum { Send = 0x44852D, DontSend = 0x448559 };

	return ShouldCountForStatistics()
		? Send
		: DontSend;
}

// CellClass::Goodie_Check, before the crate count is incremented. Like captured buildings above,
// the game only counts crates in Internet games, and spawner games are LAN games.
DEFINE_HOOK(0x481D6B, CellClass_GoodieCheck_CountCrate, 0x7)
{
	enum { Count = 0x481D74, DontCount = 0x481D86 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Count
		: DontCount;
}

DEFINE_HOOK(0x55D0FB, AuxLoop_SendStatistics_1, 0x5)
{
	enum { Send = 0x55D100, DontSend = 0x55D123 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x55D189, AuxLoop_SendStatistics_2, 0x5)
{
	enum { Send = 0x55D18E, DontSend = 0x55D1B1 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64C7FA, ExecuteDoList_SendStatistics_1, 0x6)
{
	enum { Send = 0x64C802, DontSend = 0x64C850 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64C81E, ExecuteDoList_SendStatistics_2, 0x6)
{
	enum { Send = 0x64C826, DontSend = 0x64C850 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64C84B, ExecuteDoList_SendStatistics_3, 0x5)
{
	Game::RegisterGameEndTime();
	Game::SendStatisticsPacket();

	return 0x64C84B + 0x5;
}

DEFINE_HOOK(0x647AE8, QueueAIMultiplayer_SendStatistics_1, 0x7)
{
	enum { Send = 0x647AF5, DontSend = 0x6482A6 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64823C, QueueAIMultiplayer_SendStatistics_2, 0x5)
{
	Debug::LogGame(reinterpret_cast<char*>(0x8373BC) /* "Failure executing DoList\n" */);

	enum { Send = 0x648257, DontSend = 0x64825C };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64827D, QueueAIMultiplayer_SendStatistics_3, 0x6)
{
	enum { Send = 0x648285, DontSend = 0x6482A6 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x648089, QueueAIMultiplayer_SendStatistics_4, 0x5)
{
	enum { Send = 0x64808E, DontSend = 0x648093 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}

DEFINE_HOOK(0x64B2E4, KickPlayerNow_SendStatistics, 0x7)
{
	enum { Send = 0x64B2ED, DontSend = 0x64B352 };

	return IsStatisticsEnabled() || (SessionClass::Instance.GameMode == GameMode::Internet)
		? Send
		: DontSend;
}
