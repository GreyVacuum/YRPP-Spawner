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

#include <Spawner/Spawner.h>
#include <Utilities/Debug.h>
#include <Utilities/Macro.h>

#include <CCINIClass.h>
#include <GameStrings.h>
#include <HouseTypeClass.h>
#include <MPGameModeClass.h>
#include <SessionClass.h>
#include <SideClass.h>
#include <StringTable.h>
#include <Surface.h>
#include <Unsorted.h>

#include <cstring>
#include <cstdio>
#include <windows.h>

namespace
{
	wchar_t CoopLoadBriefing[0x200] = {};
	wchar_t NativeLoadBriefing[0x200] = {};
	bool ShowCountryBriefing = true;
	bool CoopBriefingOnTop = false;

	// The engine INI parser drops values that contain ANSI (non-ASCII) bytes,
	// so literal Chinese text cannot be read through CCINIClass::ReadString.
	// Parse the file directly to get the raw value bytes.
	bool ReadRawINIValue(const char* pFileName, const char* pSection, const char* pKey,
		char* pBuffer, std::size_t bufferSize)
	{
		if (!pFileName || !pSection || !pKey || !pBuffer || bufferSize < 2)
			return false;

		pBuffer[0] = '\0';

		FILE* pFile = nullptr;
		if (fopen_s(&pFile, pFileName, "rb") != 0 || !pFile)
			return false;

		bool inSection = false;
		bool found = false;
		char line[0x400] = "";

		while (!found && fgets(line, sizeof(line), pFile))
		{
			char* p = line;

			// Skip the UTF-8 BOM if present.
			if (static_cast<unsigned char>(p[0]) == 0xEF
				&& static_cast<unsigned char>(p[1]) == 0xBB
				&& static_cast<unsigned char>(p[2]) == 0xBF)
			{
				p += 3;
			}

			while (*p == ' ' || *p == '\t')
				++p;

			if (*p == ';' || *p == '\r' || *p == '\n' || *p == '\0')
				continue;

			if (*p == '[')
			{
				char* pBracket = strchr(p, ']');
				if (!pBracket)
					continue;

				*pBracket = '\0';
				inSection = _stricmp(p + 1, pSection) == 0;
				continue;
			}

			if (!inSection)
				continue;

			char* pEquals = strchr(p, '=');
			if (!pEquals)
				continue;

			// Trim the key.
			char* pKeyEnd = pEquals;
			while (pKeyEnd > p && (pKeyEnd[-1] == ' ' || pKeyEnd[-1] == '\t'))
				--pKeyEnd;
			*pKeyEnd = '\0';

			if (_stricmp(p, pKey) != 0)
				continue;

			// Trim the value.
			char* pValue = pEquals + 1;
			while (*pValue == ' ' || *pValue == '\t')
				++pValue;

			std::size_t length = strlen(pValue);
			while (length > 0)
			{
				const char c = pValue[length - 1];
				if (c != '\r' && c != '\n' && c != ' ' && c != '\t')
					break;
				pValue[--length] = '\0';
			}

			strncpy_s(pBuffer, bufferSize, pValue, _TRUNCATE);
			found = true;
		}

		fclose(pFile);
		return found;
	}

	// Resolve the side of a country through the game's own side list, so
	// Ares/mod custom sides and countries work without hardcoded names.
	const char* GetSideNameForCountry(int countryIndex)
	{
		for (auto pSide : SideClass::Array)
		{
			for (int houseType : pSide->HouseTypes)
			{
				if (houseType == countryIndex)
					return pSide->ID;
			}
		}

		return nullptr;
	}

	// Stock loading screen text bounds: 640 uses one small spot, other
	// resolutions use the top (y=158) or bottom (y=380) spot, centered when
	// the screen is larger than 800x600.
	RectangleStruct GetBriefingRect(bool topLeft)
	{
		const int screenWidth = *reinterpret_cast<const int*>(0x8A00A4);
		const int screenHeight = *reinterpret_cast<const int*>(0x8A00A8);

		RectangleStruct rect;
		if (screenWidth == 640)
		{
			rect = { 16, 126, 318, 104 };
		}
		else
		{
			rect = { 20, topLeft ? 158 : 380, 398, 130 };
		}

		if (screenWidth >= 800)
		{
			rect.X += (screenWidth - 800) / 2;
			rect.Y += (screenHeight - 600) / 2;
		}

		return rect;
	}
}

// Preload the co-op loading screen briefing from MISSIONMD.INI. Called from
// Spawner::StartScenario, where reading INI files is safe.
//
// Keys in the [mapname.MAP] section, highest priority last:
//   CoopLoadBriefing               - default for all players
//   CoopLoadBriefing.Side.<id>     - by side of the local player
//   CoopLoadBriefing.Country.<id>  - by country of the local player
//   CoopLoadBriefing.ShowCountry   - show the stock country text on the other spot
//   CoopLoadBriefing.Position      - Top (default) or Bottom
void UI_PreloadCooperativeLoadingBriefing()
{
	CoopLoadBriefing[0] = L'\0';

	// Cooperative mode only.
	const auto pGameMode = SessionClass::Instance.MPGameMode;
	if (!pGameMode || !pGameMode->IsCooperative())
		return;

	const auto pConfig = Spawner::GetConfig();
	if (!pConfig || !pConfig->MapID[0])
	{
		Debug::Log("[LoadingBriefing] Skipped: no config or empty MapID\n");
		return;
	}

	char missionSection[sizeof(pConfig->MapID)];
	if (!pConfig->GetMapNameFromMapID(missionSection, sizeof(missionSection) - 5))
	{
		Debug::Log("[LoadingBriefing] Skipped: bad MapID=[%s]\n", pConfig->MapID);
		return;
	}

	strcat_s(missionSection, ".MAP");
	_strupr_s(missionSection, sizeof(missionSection));

	auto pINI = CCINIClass::LoadINIFile(GameStrings::MISSIONMD_INI);
	if (!pINI)
	{
		Debug::Log("[LoadingBriefing] Skipped: cannot load MISSIONMD.INI\n");
		return;
	}

	char buffer[0x200] = "";

	// Engine parser first (handles MIX-packed files), raw file read as a
	// fallback for ANSI literal values the engine parser drops.
	auto ReadValue = [&](const char* pKey) -> bool
	{
		char value[0x200] = "";
		if (pINI->ReadString(missionSection, pKey, "", value, sizeof(value)) > 0)
		{
			strcpy_s(buffer, value);
			return true;
		}

		if (ReadRawINIValue(GameStrings::MISSIONMD_INI, missionSection, pKey, value, sizeof(value)))
		{
			strcpy_s(buffer, value);
			return true;
		}

		return false;
	};

	ReadValue("CoopLoadBriefing");

	ShowCountryBriefing = pINI->ReadBool(missionSection, "CoopLoadBriefing.ShowCountry", true);

	char position[0x20] = "";
	pINI->ReadString(missionSection, "CoopLoadBriefing.Position", "Top", position, sizeof(position));
	CoopBriefingOnTop = _stricmp(position, "Top") == 0;

	const int countryIndex = pConfig->Players[0].Country;

	if (const char* pSideName = GetSideNameForCountry(countryIndex))
	{
		char sideKey[0x60] = "CoopLoadBriefing.Side.";
		strcat_s(sideKey, pSideName);
		ReadValue(sideKey);
	}

	if (auto pCountry = HouseTypeClass::Array.GetItem(countryIndex))
	{
		char countryKey[0x60] = "CoopLoadBriefing.Country.";
		strcat_s(countryKey, pCountry->ID);
		ReadValue(countryKey);
	}

	if (buffer[0])
	{
		// Prefer a CSF lookup, fall back to literal text (UTF-8, then ANSI).
		if (const auto pText = StringTable::TryFetchString(buffer, nullptr))
		{
			wcscpy_s(CoopLoadBriefing, pText);
		}
		else if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, buffer, -1,
			CoopLoadBriefing, static_cast<int>(std::size(CoopLoadBriefing))) == 0)
		{
			MultiByteToWideChar(CP_ACP, 0, buffer, -1,
				CoopLoadBriefing, static_cast<int>(std::size(CoopLoadBriefing)));
		}
	}

	CCINIClass::UnloadINIFile(pINI);
}

// The multiplayer/co-op loading screen always shows the stock
// LoadBrief:<country> text. CoopLoadBriefing replaces it on the configured
// spot, while the stock text optionally stays on the other one. Keep this
// hook free of INI access: it runs while the scenario INI is still open and
// would re-enter the INI system.
DEFINE_HOOK(0x553E54, LoadProgressMgr_Draw_CooperativeBriefing, 0x6)
{
	if (!Spawner::Enabled || !CoopLoadBriefing[0])
		return 0;

	GET(UINT, nativeText, ESI);
	if (nativeText)
		wcscpy_s(NativeLoadBriefing, reinterpret_cast<const wchar_t*>(nativeText));
	else
		NativeLoadBriefing[0] = L'\0';

	if (CoopBriefingOnTop)
	{
		// Coop briefing goes to the top-left spot; the bottom-left spot
		// keeps the stock text unless it is disabled.
		if (!ShowCountryBriefing)
			R->ESI(reinterpret_cast<DWORD>(L""));
	}
	else
	{
		R->ESI(reinterpret_cast<DWORD>(CoopLoadBriefing));
	}

	return 0;
}

// Draw the secondary text on the top-left spot before the original call below
// draws the bottom-left one.
DEFINE_HOOK(0x554022, LoadProgressMgr_Draw_NativeBriefingTopLeft, 0x5)
{
	if (!Spawner::Enabled || !CoopLoadBriefing[0])
		return 0;

	// 640x480 uses a single spot only.
	if (*reinterpret_cast<const int*>(0x8A00A4) == 640)
		return 0;

	const wchar_t* pText = CoopBriefingOnTop
		? CoopLoadBriefing
		: (ShowCountryBriefing ? NativeLoadBriefing : nullptr);

	if (!pText || !pText[0])
		return 0;

	GET_STACK(unsigned short, color, 0x4);
	GET_STACK(char, a5, 0x8);
	GET_BASE(DSurface*, pSurface, 0x60);

	RectangleStruct topRect = GetBriefingRect(true);

	// Measure the text with the game's own font handler. The original flow
	// sizes the shadow rect to the measured text height (sub_42E410), while
	// the text itself is drawn in the full slot rect.
	int textWidth = 0;
	int textHeight = 0;
	using MeasureTextFunc = char(__thiscall*)(void*, const wchar_t*, int*, int*, int);
	reinterpret_cast<MeasureTextFunc>(0x433CF0)(
		*reinterpret_cast<void**>(0x89C4D0), pText, &textWidth, &textHeight, topRect.Width);

	// Nothing measured means the text cannot be drawn this frame. Skip the
	// shadow as well so it never shows up without the text.
	if (textHeight <= 0)
		return 0;

	// The original flow expands the measured text rect by 4px (sub_72A9E0(rect, -4))
	// and draws a shadow (sub_621B80) before the text itself.
	RectangleStruct shadowRect = topRect;
	shadowRect.Height = textHeight;
	shadowRect.X -= 4;
	shadowRect.Y -= 4;
	shadowRect.Width += 8;
	shadowRect.Height += 8;

	using DrawShadowFunc = void(__fastcall*)(RectangleStruct*, DSurface*, int, int);
	reinterpret_cast<DrawShadowFunc>(0x621B80)(&shadowRect, pSurface, 0, 159);

	using DrawBriefingFunc = void(__fastcall*)(const wchar_t*, DSurface*, RectangleStruct*, unsigned short, char);
	reinterpret_cast<DrawBriefingFunc>(0x554280)(
		pText, pSurface, &topRect, color, a5);

	return 0;
}
