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

#include <Main.h>
#include "Spawner.Config.h"

#include <CCINIClass.h>
#include <Ext/INIClass/Body.h>
#include <Utilities/Debug.h>

#include <string_view>

void SpawnerConfig::LoadFromINIFile(CCINIClass* pINI)
{
	const char* pSettingsSection = "Settings";
	if (!pINI || !pINI->GetSection(pSettingsSection))
		return;

	{ // Game Mode Options
		MPModeIndex        = pINI->ReadInteger(pSettingsSection, "GameMode", MPModeIndex);
		Bases              = pINI->ReadBool(pSettingsSection, "Bases", Bases);
		Credits            = pINI->ReadInteger(pSettingsSection, "Credits", Credits);
		BridgeDestroy      = pINI->ReadBool(pSettingsSection, "BridgeDestroy", BridgeDestroy);
		Crates             = pINI->ReadBool(pSettingsSection, "Crates", Crates);
		ShortGame          = pINI->ReadBool(pSettingsSection, "ShortGame", ShortGame);
		SuperWeapons       = pINI->ReadBool(pSettingsSection, "Superweapons", SuperWeapons);
		BuildOffAlly       = pINI->ReadBool(pSettingsSection, "BuildOffAlly", BuildOffAlly);
		GameSpeed          = pINI->ReadInteger(pSettingsSection, "GameSpeed", GameSpeed);
		MultiEngineer      = pINI->ReadBool(pSettingsSection, "MultiEngineer", MultiEngineer);
		UnitCount          = pINI->ReadInteger(pSettingsSection, "UnitCount", UnitCount);
		AIPlayers          = pINI->ReadInteger(pSettingsSection, "AIPlayers", AIPlayers);
		AIDifficulty       = pINI->ReadInteger(pSettingsSection, "AIDifficulty", AIDifficulty);
		AlliesAllowed      = pINI->ReadBool(pSettingsSection, "AlliesAllowed", AlliesAllowed);
		HarvesterTruce     = pINI->ReadBool(pSettingsSection, "HarvesterTruce", HarvesterTruce);
		FogOfWar           = pINI->ReadBool(pSettingsSection, "FogOfWar", FogOfWar);
		MCVRedeploy        = pINI->ReadBool(pSettingsSection, "MCVRedeploy", MCVRedeploy);
		SpecialHouseIsAlly = pINI->ReadBool(pSettingsSection, "SpecialHouseIsAlly", SpecialHouseIsAlly);
		CooperativeAutoAllyPlayer = pINI->ReadBool(pSettingsSection, "CooperativeAutoAllyPlayer", CooperativeAutoAllyPlayer);
		CooperativeAutoAllyAI    = pINI->ReadBool(pSettingsSection, "CooperativeAutoAllyAI", CooperativeAutoAllyAI);
		CooperativeDescription = pINI->ReadBool(pSettingsSection, "CooperativeDescription", CooperativeDescription);

		if (INIClassExt::ReadString_WithoutAresHook(pINI, pSettingsSection, "UIGameMode", "", Main::readBuffer, sizeof(Main::readBuffer)) > 0)
			MultiByteToWideChar(CP_UTF8, 0, Main::readBuffer, strlen(Main::readBuffer), UIGameMode, std::size(UIGameMode));
	}

	{ // SaveGame Options
		LoadSaveGame         = pINI->ReadBool(pSettingsSection, "LoadSaveGame", LoadSaveGame);
		/* SavedGameDir     */ pINI->ReadString(pSettingsSection, "SavedGameDir", SavedGameDir, SavedGameDir, sizeof(SavedGameDir));
		/* SaveGameName     */ pINI->ReadString(pSettingsSection, "SaveGameName", SaveGameName, SaveGameName, sizeof(SaveGameName));
		CustomMissionID      = pINI->ReadInteger(pSettingsSection, "CustomMissionID", 0);
		AutoSaveCount        = pINI->ReadInteger(pSettingsSection, "AutoSaveCount", AutoSaveCount);
		AutoSaveInterval     = pINI->ReadInteger(pSettingsSection, "AutoSaveInterval", AutoSaveInterval);
		NextAutoSaveNumber   = pINI->ReadInteger(pSettingsSection, "NextAutoSaveNumber", NextAutoSaveNumber);
		ShowMPSaveGameButton = pINI->ReadBool(pSettingsSection, "ShowMPSaveGameButton", ShowMPSaveGameButton);

		EnableReplayRecording    = pINI->ReadBool(pSettingsSection, "EnableReplayRecording", EnableReplayRecording);
		/* ReplayFileOut        */ pINI->ReadString(pSettingsSection, "ReplayFileOut", ReplayFileOut, ReplayFileOut, sizeof(ReplayFileOut));
		/* ReplayFile           */ pINI->ReadString(pSettingsSection, "ReplayFile", ReplayFile, ReplayFile, sizeof(ReplayFile));
		ReplayShroudEnabled          = pINI->ReadBool(pSettingsSection, "ReplayShroudEnabled", ReplayShroudEnabled);
		ReplayFreeCamera             = pINI->ReadBool(pSettingsSection, "ReplayFreeCamera", ReplayFreeCamera);
		ReplayShowSelections         = pINI->ReadBool(pSettingsSection, "ReplayShowSelections", ReplayShowSelections);
		ReplayPlaybackSpeed          = pINI->ReadInteger(pSettingsSection, "ReplayPlaybackSpeed", ReplayPlaybackSpeed);
		ReplaySpectator              = pINI->ReadBool(pSettingsSection, "ReplaySpectator", ReplaySpectator);
		ReplayShowChatAndBeacons     = pINI->ReadBool(pSettingsSection, "ReplayShowChatAndBeacons", ReplayShowChatAndBeacons);
		ReplayViewPlayer             = pINI->ReadInteger(pSettingsSection, "ReplayViewPlayer", ReplayViewPlayer);
		ReplayControlBar             = pINI->ReadBool(pSettingsSection, "ReplayControlBar", ReplayControlBar);
		ReplayRenderAtDisplayRate    = pINI->ReadBool(pSettingsSection, "ReplayRenderAtDisplayRate", ReplayRenderAtDisplayRate);
		ReplayKeyframeInterval        = pINI->ReadInteger(pSettingsSection, "ReplayKeyframeInterval", ReplayKeyframeInterval);
		ReplayKeyframeStorageLimitMB  = pINI->ReadInteger(pSettingsSection, "ReplayKeyframeStorageLimitMB", ReplayKeyframeStorageLimitMB);
	}

	{ // Scenario Options
		Seed               = pINI->ReadInteger(pSettingsSection, "Seed", Seed);
		TechLevel          = pINI->ReadInteger(pSettingsSection, "TechLevel", TechLevel);
		IsCampaign         = pINI->ReadBool(pSettingsSection, "IsSinglePlayer", IsCampaign);
		DifficultyModeComputer = pINI->ReadInteger(pSettingsSection, "DifficultyModeComputer", DifficultyModeComputer);
		Tournament         = pINI->ReadInteger(pSettingsSection, "Tournament", Tournament);
		WOLGameID          = pINI->ReadInteger(pSettingsSection, "GameID", WOLGameID);
		/* ScenarioName   */ pINI->ReadString(pSettingsSection, "Scenario", ScenarioName, ScenarioName, sizeof(ScenarioName));
		/* MapID          */ pINI->ReadString(pSettingsSection, "MapID", "", MapID, sizeof(MapID));
		/* MapHash        */ pINI->ReadString(pSettingsSection, "MapHash", MapHash, MapHash, sizeof(MapHash));
		ReadMissionSection = pINI->ReadBool(pSettingsSection, "ReadMissionSection", ReadMissionSection);
		ReadCoopCampSection = pINI->ReadBool(pSettingsSection, "ReadCoopCampSection", ReadCoopCampSection);

		if (INIClassExt::ReadString_WithoutAresHook(pINI, pSettingsSection, "UIMapName", "", Main::readBuffer, sizeof(Main::readBuffer)) > 0)
			MultiByteToWideChar(CP_UTF8, 0, Main::readBuffer, strlen(Main::readBuffer), UIMapName, std::size(UIMapName));
	}

	{ // Network Options
		Protocol         = pINI->ReadInteger(pSettingsSection, "Protocol", Protocol);
		FrameSendRate    = pINI->ReadInteger(pSettingsSection, "FrameSendRate", FrameSendRate);
		ReconnectTimeout = pINI->ReadInteger(pSettingsSection, "ReconnectTimeout", ReconnectTimeout);
		ConnTimeout      = pINI->ReadInteger(pSettingsSection, "ConnTimeout", ConnTimeout);
		MaxAhead         = pINI->ReadInteger(pSettingsSection, "MaxAhead", MaxAhead);
		PreCalcMaxAhead  = pINI->ReadInteger(pSettingsSection, "PreCalcMaxAhead", PreCalcMaxAhead);
		MaxLatencyLevel  = (byte)pINI->ReadInteger(pSettingsSection, "MaxLatencyLevel", (int)MaxLatencyLevel);
		FrameAwareGate   = pINI->ReadBool(pSettingsSection, "FrameAwareGate", FrameAwareGate);
		FastRetransmit   = pINI->ReadBool(pSettingsSection, "FastRetransmit", FastRetransmit);
		RetransmitBackoff = pINI->ReadBool(pSettingsSection, "RetransmitBackoff", RetransmitBackoff);
		PacketRedundancy = pINI->ReadBool(pSettingsSection, "PacketRedundancy", PacketRedundancy);
		RedundancyCopies = pINI->ReadInteger(pSettingsSection, "RedundancyCopies", RedundancyCopies);
		AdaptiveRedundancy = pINI->ReadBool(pSettingsSection, "AdaptiveRedundancy", AdaptiveRedundancy);
		RedundantAcks    = pINI->ReadBool(pSettingsSection, "RedundantAcks", RedundantAcks);
		PacketBundling   = pINI->ReadBool(pSettingsSection, "PacketBundling", PacketBundling);
		AdaptiveLatencyDescent = pINI->ReadBool(pSettingsSection, "AdaptiveLatencyDescent", AdaptiveLatencyDescent);
		ConnectionTimeoutFloor = pINI->ReadInteger(pSettingsSection, "ConnectionTimeoutFloor", ConnectionTimeoutFloor);
		RenderSkip       = pINI->ReadBool(pSettingsSection, "RenderSkip", RenderSkip);
		RenderSkipMinProcessMs = pINI->ReadInteger(pSettingsSection, "RenderSkipMinProcessMs", RenderSkipMinProcessMs);
		RenderSkipRenderShare  = pINI->ReadInteger(pSettingsSection, "RenderSkipRenderShare", RenderSkipRenderShare);
		NetDiagnostics   = pINI->ReadBool(pSettingsSection, "NetDiagnostics", NetDiagnostics);
		ForceMultiplayer = pINI->ReadBool(pSettingsSection, "ForceMultiplayer", ForceMultiplayer);
		Host             = pINI->ReadBool(pSettingsSection, "Host", Host);
	}
		MP_MaxFPS = pINI->ReadInteger(pSettingsSection, "MP.MaxFPS", MP_MaxFPS);
		// Protocol sub-keys inherit MP.MaxFPS / MP.MinFPS when absent, same
		// pattern as the QuickMatch.* sub-keys above.
		if (pINI->Exists(pSettingsSection, "MP.Protocol0.MaxFPS"))
			MP_Protocol0MaxFPS = pINI->ReadInteger(pSettingsSection, "MP.Protocol0.MaxFPS", MP_MaxFPS);
		else
			MP_Protocol0MaxFPS = MP_MaxFPS;
		if (pINI->Exists(pSettingsSection, "MP.Protocol2.MaxFPS"))
			MP_Protocol2MaxFPS = pINI->ReadInteger(pSettingsSection, "MP.Protocol2.MaxFPS", MP_MaxFPS);
		else
			MP_Protocol2MaxFPS = MP_MaxFPS;
		MP_MinFPS = pINI->ReadInteger(pSettingsSection, "MP.MinFPS", MP_MinFPS);
		if (pINI->Exists(pSettingsSection, "MP.Protocol0.MinFPS"))
			MP_Protocol0MinFPS = pINI->ReadInteger(pSettingsSection, "MP.Protocol0.MinFPS", MP_MinFPS);
		else
			MP_Protocol0MinFPS = MP_MinFPS;
		if (pINI->Exists(pSettingsSection, "MP.Protocol2.MinFPS"))
			MP_Protocol2MinFPS = pINI->ReadInteger(pSettingsSection, "MP.Protocol2.MinFPS", MP_MinFPS);
		else
			MP_Protocol2MinFPS = MP_MinFPS;
		MP_AdaptiveFPS = pINI->ReadBool(pSettingsSection, "MP.AdaptiveFPS", MP_AdaptiveFPS);

		// MP.SpeedTableMode / MP.SpeedTable0..6 (optional): when the mode is
		// enabled these 7 per-slot FPS targets replace MP.MaxFPS and MP.MinFPS
		// entirely. Slot 0 = fastest ... 6 = slowest (the engine's GameSpeed
		// index direction). Defaults are the engine's native values, so enabling
		// the mode alone reproduces native behaviour.
		static const int nativeSlotFPS[7] = { 60, 45, 30, 20, 15, 12, 10 };
		MP_SpeedTableMode = pINI->ReadBool(pSettingsSection, "MP.SpeedTableMode", MP_SpeedTableMode);
		for (int i = 0; i < 7; ++i)
		{
			char key[32];
			sprintf(key, "MP.SpeedTable%d", i);
			const int value = pINI->ReadInteger(pSettingsSection, key, nativeSlotFPS[i]);
			// Valid: -1 / 0 (uncapped) or 1..1000 (explicit). Anything else
			// falls back to the engine's native value for that slot.
			if (value >= -1 && value <= 1000)
			{
				MP_SpeedTable[i] = value;
			}
			else
			{
				MP_SpeedTable[i] = nativeSlotFPS[i];
				Debug::Log("Spawner: %s=%d out of range (-1/0 or 1..1000) -- using native %d\n",
					key, value, nativeSlotFPS[i]);
			}
		}
	}

	{ // Tunnel Options
		TunnelId   = pINI->ReadInteger(pSettingsSection, "Port", TunnelId);
		ListenPort = pINI->ReadInteger(pSettingsSection, "Port", ListenPort);

		const char* pTunnelSection = "Tunnel";
		if (pINI->GetSection(pTunnelSection))
		{
			pINI->ReadString(pTunnelSection, "Ip", TunnelIp, TunnelIp, sizeof(TunnelIp));
			TunnelPort = pINI->ReadInteger(pTunnelSection, "Port", TunnelPort);
		}
	}

	// Players Options
	for (char i = 0; i < (char)std::size(Players); ++i)
	{
		Players[i].LoadFromINIFile(pINI, i);
		Houses[i].LoadFromINIFile(pINI, i);
	}

	// Extended Options
	{
		Ra2Mode                  = pINI->ReadBool(pSettingsSection, "Ra2Mode", Ra2Mode);
		DisableGameSpeed         = pINI->ReadBool(pSettingsSection, "DisableGameSpeed", DisableGameSpeed);
		QuickMatch               = pINI->ReadBool(pSettingsSection, "QuickMatch", QuickMatch);
		// QuickMatch ��ѡ�INI ���иü���ʹ����ֵ������Ĭ�ϼ̳� QuickMatch ��ֵ
		if (pINI->Exists(pSettingsSection, "QuickMatch.ProgressScreen"))
			QuickMatch_ProgressScreen = pINI->ReadBool(pSettingsSection, "QuickMatch.ProgressScreen", QuickMatch_ProgressScreen);
		else
			QuickMatch_ProgressScreen = QuickMatch;
		if (pINI->Exists(pSettingsSection, "QuickMatch.Diplomacy"))
			QuickMatch_Diplomacy = pINI->ReadBool(pSettingsSection, "QuickMatch.Diplomacy", QuickMatch_Diplomacy);
		else
			QuickMatch_Diplomacy = QuickMatch;
		if (pINI->Exists(pSettingsSection, "QuickMatch.InGameDialog"))
			QuickMatch_InGameDialog = pINI->ReadBool(pSettingsSection, "QuickMatch.InGameDialog", QuickMatch_InGameDialog);
		else
			QuickMatch_InGameDialog = QuickMatch;
		if (pINI->Exists(pSettingsSection, "QuickMatch.WaitForPlayers"))
			QuickMatch_WaitForPlayers = pINI->ReadBool(pSettingsSection, "QuickMatch.WaitForPlayers", QuickMatch_WaitForPlayers);
		else
			QuickMatch_WaitForPlayers = QuickMatch;
		SkipScoreScreen          = pINI->ReadBool(pSettingsSection, "SkipScoreScreen", SkipScoreScreen);
		WriteStatistics          = pINI->ReadBool(pSettingsSection, "WriteStatistics", WriteStatistics);
		GenerateStatistics       = pINI->ReadBool(pSettingsSection, "GenerateStatistics", GenerateStatistics);
		AINamesByDifficulty      = pINI->ReadBool(pSettingsSection, "AINamesByDifficulty", AINamesByDifficulty);
		ContinueWithoutHumans    = pINI->ReadBool(pSettingsSection, "ContinueWithoutHumans", ContinueWithoutHumans);
		DefeatedBecomesObserver  = pINI->ReadBool(pSettingsSection, "DefeatedBecomesObserver", DefeatedBecomesObserver);
		CivilWarMode = pINI->ReadBool(pSettingsSection, "CivilWarMode", CivilWarMode);
		Observer_ShowAIOnSidebar = pINI->ReadBool(pSettingsSection, "Observer.ShowAIOnSidebar", Observer_ShowAIOnSidebar);
		ShowLoadingProgress     = pINI->ReadBool(pSettingsSection, "ShowLoadingProgress", ShowLoadingProgress);
		DisableChat              = pINI->ReadBool(pSettingsSection, "DisableChat", DisableChat);
	}
}

const char* PlayerSectionArray[8] = {
	"Settings",
	"Other1",
	"Other2",
	"Other3",
	"Other4",
	"Other5",
	"Other6",
	"Other7"
};

const char* MultiTagArray[8] = {
	"Multi1",
	"Multi2",
	"Multi3",
	"Multi4",
	"Multi5",
	"Multi6",
	"Multi7",
	"Multi8"
};

const char* AlliancesSectionArray[8] = {
	"Multi1_Alliances",
	"Multi2_Alliances",
	"Multi3_Alliances",
	"Multi4_Alliances",
	"Multi5_Alliances",
	"Multi6_Alliances",
	"Multi7_Alliances",
	"Multi8_Alliances"
};

const char* AlliancesTagArray[8] = {
	"HouseAllyOne",
	"HouseAllyTwo",
	"HouseAllyThree",
	"HouseAllyFour",
	"HouseAllyFive",
	"HouseAllySix",
	"HouseAllySeven",
	"HouseAllyEight"
};

void SpawnerConfig::PlayerConfig::LoadFromINIFile(CCINIClass* pINI, int index)
{
	if (!pINI || index >= 8)
		return;

	const char* pSection = PlayerSectionArray[index];
	const char* pMultiTag = MultiTagArray[index];

	if (pINI->GetSection(pSection))
	{
		this->IsHuman = true;
		this->Difficulty = -1;

		if (INIClassExt::ReadString_WithoutAresHook(pINI, pSection, "Name", "", Main::readBuffer, sizeof(Main::readBuffer)))
			MultiByteToWideChar(CP_UTF8, 0, Main::readBuffer, -1, this->Name, std::size(this->Name));

		this->Color      = pINI->ReadInteger(pSection, "Color", this->Color);
		this->Country    = pINI->ReadInteger(pSection, "Side", this->Country);
		this->IsObserver = pINI->ReadBool(pSection, "IsSpectator", this->IsObserver);

		pINI->ReadString(pSection, "Ip", this->Ip, this->Ip, sizeof(this->Ip));
		this->Port       = pINI->ReadInteger(pSection, "Port", this->Port);
	}
	else if (!IsHuman)
	{
		this->Color       = pINI->ReadInteger("HouseColors", pMultiTag, this->Color);
		this->Country     = pINI->ReadInteger("HouseCountries", pMultiTag, this->Country);
		this->Difficulty  = pINI->ReadInteger("HouseHandicaps", pMultiTag, this->Difficulty);
	}
}

void SpawnerConfig::HouseConfig::LoadFromINIFile(CCINIClass* pINI, int index)
{
	if (!pINI || index >= 8)
		return;

	const char* pAlliancesSection = AlliancesSectionArray[index];
	const char* pMultiTag = MultiTagArray[index];

	this->IsObserver         = pINI->ReadBool("IsSpectator", pMultiTag, this->IsObserver);
	this->SpawnLocations     = pINI->ReadInteger("SpawnLocations", pMultiTag, SpawnLocations);
	this->CreditsFactor      = pINI->ReadDouble("CreditsFactor", pMultiTag, CreditsFactor);
	this->HandicapDifficulty = pINI->ReadInteger("HandicapDifficulty", pMultiTag, this->HandicapDifficulty);

	if (pINI->GetSection(pAlliancesSection))
	{
		for (int i = 0; i < 8; i++)
			this->Alliances[i] = pINI->ReadInteger(pAlliancesSection, AlliancesTagArray[i], this->Alliances[i]);
	}
}

bool SpawnerConfig::GetMapNameFromMapID(char* pBuffer, std::size_t bufferSize) const
{
	if (!pBuffer || bufferSize == 0)
		return false;

	std::string_view mapID { this->MapID };
	const auto separator = mapID.find_last_of("/\\");
	if (separator != std::string_view::npos)
		mapID.remove_prefix(separator + 1);

	const auto mapName = mapID.substr(0, mapID.find_last_of('.'));
	if (mapName.empty() || mapName.size() >= bufferSize)
	{
		pBuffer[0] = '\0';
		return false;
	}

	mapName.copy(pBuffer, mapName.size());
	pBuffer[mapName.size()] = '\0';
	return true;
}
