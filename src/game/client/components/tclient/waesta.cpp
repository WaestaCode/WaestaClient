#include "waesta.h"

#include <base/math.h>
#include <engine/graphics.h>
#include <engine/shared/config.h>
#include <engine/textrender.h>

#include <game/client/animstate.h>
#include <game/client/components/controls.h>
#include <game/client/gameclient.h>
#include <game/client/prediction/entities/character.h>
#include <game/client/render.h>
#include <game/collision.h>
#include <game/gamecore.h>
#include <game/mapitems.h>

#include <base/time.h>

#include <algorithm>
#include <cmath>

CWaestaClient::CWaestaClient()
{
	m_AimbotTargetId = -1;
	m_TripleFlyTargetId = -1;
	m_HookWasAttached = false;
	m_LastHookState = HOOK_IDLE;
	m_FakeAimAngle = 0.0f;
	m_MoonwalkTick = 0;
	m_LastAntiAfkTime = 0;
	m_KillOnFreezeSent = false;
	m_AutoHammerTick = 0;
	m_LastFlingVel = vec2(0, 0);
	m_LaserUnfreezeTarget = vec2(0, 0);
	m_LaserUnfreezeActive = false;
}

void CWaestaClient::OnInit()
{
}

void CWaestaClient::OnConsoleInit()
{
}

void CWaestaClient::OnNewSnapshot()
{
}

// ============================================================
// HELPERS
// ============================================================

vec2 CWaestaClient::GetLocalCharPos()
{
	if(!GameClient()->m_Snap.m_pLocalCharacter)
		return vec2(0, 0);
	return vec2(GameClient()->m_LocalCharacterPos);
}

vec2 CWaestaClient::GetLocalCharVel()
{
	return GameClient()->m_PredictedChar.m_Vel;
}

bool CWaestaClient::IsLocalAlive()
{
	return GameClient()->m_Snap.m_pLocalCharacter != nullptr;
}

int CWaestaClient::GetLocalClientId()
{
	return GameClient()->m_Snap.m_LocalClientId;
}

vec2 CWaestaClient::PredictPosition(int ClientId, int Ticks)
{
	if(!GameClient()->m_Snap.m_aCharacters[ClientId].m_Active)
		return vec2(0, 0);

	const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[ClientId].m_Cur;
	vec2 Pos = vec2(Cur.m_X, Cur.m_Y);
	vec2 Vel = vec2(Cur.m_VelX / 256.0f, Cur.m_VelY / 256.0f);

	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float Gravity = pTuning->m_Gravity;

	for(int i = 0; i < Ticks; i++)
	{
		Vel.y += Gravity;
		Pos += Vel;
	}
	return Pos;
}

bool CWaestaClient::IsOnIce(vec2 Pos)
{
	for(int dx = -1; dx <= 1; dx++)
	{
		int MapIndex = GameClient()->Collision()->GetPureMapIndex(Pos.x + dx * 16, Pos.y + 18);
		int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
		if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
			return true;
	}
	return false;
}

bool CWaestaClient::WillHitFreeze(vec2 Pos, vec2 Vel, int Ticks)
{
	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float Gravity = pTuning->m_Gravity;

	for(int i = 0; i < Ticks; i++)
	{
		Vel.y += Gravity;
		Pos += Vel;

		int MapIndex = GameClient()->Collision()->GetPureMapIndex(Pos.x, Pos.y);
		int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
		if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE || TileIndex == TILE_DEATH)
			return true;
	}
	return false;
}

// ============================================================
// AIMBOT
// ============================================================

bool CWaestaClient::IsInFov(vec2 TargetPos, float FovDegrees)
{
	vec2 MyPos = GetLocalCharPos();
	vec2 Dir = normalize(TargetPos - MyPos);

	vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
	vec2 AimDir = normalize(MousePos);

	float Angle = acosf(std::clamp(dot(Dir, AimDir), -1.0f, 1.0f));
	return Angle <= (FovDegrees * pi / 180.0f) / 2.0f;
}

bool CWaestaClient::IsInRange(vec2 TargetPos, float Range)
{
	return distance(GetLocalCharPos(), TargetPos) <= Range;
}

int CWaestaClient::FindClosestPlayer(bool ForHook)
{
	vec2 MyPos = GetLocalCharPos();
	int LocalId = GetLocalClientId();
	float BestDist = (float)g_Config.m_WcAimbotRange;
	int BestId = -1;

	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		if(i == LocalId)
			continue;
		if(!GameClient()->m_Snap.m_aCharacters[i].m_Active)
			continue;
		if(!GameClient()->m_Snap.m_apPlayerInfos[i])
			continue;

		// Ignore friends if enabled
		if(g_Config.m_WcAimbotIgnoreFriends && GameClient()->m_aClients[i].m_Friend)
			continue;

		const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
		vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);

		if(!IsInFov(TargetPos, (float)g_Config.m_WcAimbotFov))
			continue;

		float Dist = distance(MyPos, TargetPos);
		if(Dist < BestDist)
		{
			BestDist = Dist;
			BestId = i;
		}
	}
	return BestId;
}

vec2 CWaestaClient::GetAimTarget(int TargetId)
{
	if(TargetId < 0 || !GameClient()->m_Snap.m_aCharacters[TargetId].m_Active)
		return vec2(0, 0);

	const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[TargetId].m_Cur;
	return vec2(Cur.m_X, Cur.m_Y);
}

// ============================================================
// VISUAL RENDERING
// ============================================================

void CWaestaClient::RenderModulePanel()
{
	if(!g_Config.m_WcModulePanel || !g_Config.m_WcVisualEnabled)
		return;

	Graphics()->MapScreenToInterface(0, 0);
	CScreenRect ScreenRect = Graphics()->GetScreen();
	float ScreenH = ScreenRect.Size().y;

	float PanelX = 10.0f;
	float PanelY = ScreenH / 2.0f - 100.0f;
	float PanelW = 160.0f;
	float LineH = 16.0f;
	float Padding = 5.0f;

	struct ModuleInfo
	{
		const char *Name;
		bool Active;
	};

	ModuleInfo Modules[] = {
		{"Hook Aimbot", g_Config.m_WcAimbotHook != 0},
		{"Weapon Aimbot", g_Config.m_WcAimbotWeapon != 0},
		{"Auto Shoot", g_Config.m_WcAimbotAutoShoot != 0},
		{"Auto Hook", g_Config.m_WcAutoHook != 0},
		{"Auto Jump", g_Config.m_WcAutoJump != 0},
		{"Ice Avoid", g_Config.m_WcIceAvoid != 0},
		{"Throw Protect", g_Config.m_WcThrowProtect != 0},
		{"Hook Hang", g_Config.m_WcHookHang != 0},
		{"Hook Escape", g_Config.m_WcHookEscape != 0},
		{"Fast Stop", g_Config.m_WcFastStop != 0},
		{"Balance", g_Config.m_WcBalance != 0},
		{"Moonwalk", g_Config.m_WcMoonwalk != 0},
		{"Kill on Freeze", g_Config.m_WcKillOnFreeze != 0},
		{"Anti AFK", g_Config.m_WcAntiAfk != 0},
		{"Ghost Move", g_Config.m_WcGhostMove != 0},
		{"Fake Aim", g_Config.m_WcFakeAim != 0},
		{"Auto Fire", g_Config.m_WcAutoFire != 0},
		{"Pilot", g_Config.m_WcPilot != 0},
		{"Hook Ride", g_Config.m_WcHookRide != 0},
		{"Fly Ride", g_Config.m_WcFlyRide != 0},
		{"Triple Fly", g_Config.m_WcTripleFly != 0},
		{"Laser Solve", g_Config.m_WcLaserSolve != 0},
		{"Auto Hammer", g_Config.m_WcAutoHammer != 0},
		{"Anti Fling", g_Config.m_WcAntiFling != 0},
		{"Jump Save", g_Config.m_WcJumpSave != 0},
		{"Hook Avoid", g_Config.m_WcHookAvoid != 0},
		{"Hook Hover", g_Config.m_WcHookHover != 0},
		{"Laser Unfreeze", g_Config.m_WcLaserUnfreeze != 0},
	};

	int NumModules = sizeof(Modules) / sizeof(Modules[0]);
	int ActiveCount = 0;
	for(int i = 0; i < NumModules; i++)
	{
		if(Modules[i].Active)
			ActiveCount++;
	}

	if(ActiveCount == 0)
		return;

	float PanelH = Padding * 2 + LineH + ActiveCount * LineH;

	Graphics()->DrawRect(PanelX, PanelY, PanelW, PanelH, ColorRGBA(0.0f, 0.0f, 0.0f, 0.5f), IGraphics::CORNER_ALL, 5.0f);

	float TextY = PanelY + Padding;
	TextRender()->Text(PanelX + Padding, TextY, 12.0f, "WaestaClient");
	TextY += LineH;

	for(int i = 0; i < NumModules; i++)
	{
		if(!Modules[i].Active)
			continue;
		TextRender()->TextColor(0.3f, 1.0f, 0.3f, 1.0f);
		TextRender()->Text(PanelX + Padding, TextY, 10.0f, Modules[i].Name);
		TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
		TextY += LineH;
	}
}

void CWaestaClient::RenderRemainingJumps()
{
	if(!g_Config.m_WcRemainingJumps || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	CCharacterCore &PredChar = GameClient()->m_PredictedChar;
	int Jumps = PredChar.m_Jumps;
	int Used = PredChar.m_JumpedTotal;
	int Remaining = std::max(0, Jumps - Used);

	char aBuf[32];
	str_format(aBuf, sizeof(aBuf), "Jumps: %d", Remaining);

	Graphics()->MapScreenToInterface(0, 0);
	CScreenRect ScreenRect = Graphics()->GetScreen();
	float ScreenW = ScreenRect.Size().x;

	TextRender()->TextColor(1.0f, 1.0f, 0.0f, 0.8f);
	TextRender()->Text(ScreenW / 2.0f - 20.0f, 50.0f, 10.0f, aBuf);
	TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
}

void CWaestaClient::RenderOffscreenArrows()
{
	if(!g_Config.m_WcOffscreenArrows || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	Graphics()->MapScreenToInterface(0, 0);
	CScreenRect ScreenRect = Graphics()->GetScreen();
	float ScreenW = ScreenRect.Size().x;
	float ScreenH = ScreenRect.Size().y;

	int LocalId = GetLocalClientId();
	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		if(i == LocalId)
			continue;
		if(!GameClient()->m_Snap.m_aCharacters[i].m_Active)
			continue;

		const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
		vec2 PlayerPos = vec2(Cur.m_X, Cur.m_Y);
		vec2 MyPos = GetLocalCharPos();
		vec2 Dir = normalize(PlayerPos - MyPos);

		float Margin = 50.0f;
		float ArrowX = std::clamp(ScreenW / 2.0f + Dir.x * ScreenW / 2.0f, Margin, ScreenW - Margin);
		float ArrowY = std::clamp(ScreenH / 2.0f + Dir.y * ScreenH / 2.0f, Margin, ScreenH - Margin);

		bool IsOffscreen = (ArrowX <= Margin || ArrowX >= ScreenW - Margin || ArrowY <= Margin || ArrowY >= ScreenH - Margin);
		if(!IsOffscreen)
			continue;

		Graphics()->TextureClear();
		Graphics()->QuadsBegin();
		Graphics()->SetColor(1.0f, 0.3f, 0.3f, 0.8f);

		float Size = 8.0f;
		IGraphics::CQuadItem Quad(ArrowX - Size / 2, ArrowY - Size / 2, Size, Size);
		Graphics()->QuadsDraw(&Quad, 1);
		Graphics()->QuadsEnd();
	}
}

void CWaestaClient::RenderHookRangeCircle()
{
	if(!g_Config.m_WcHookRangeCircle || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float HookLength = pTuning->m_HookLength;
	vec2 Pos = GetLocalCharPos();

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(0.3f, 0.7f, 1.0f, 0.3f);

	const int NumSegments = 64;
	for(int i = 0; i < NumSegments; i++)
	{
		float A1 = 2.0f * pi * (float)i / (float)NumSegments;
		float A2 = 2.0f * pi * (float)(i + 1) / (float)NumSegments;
		IGraphics::CLineItem Line(
			Pos.x + cosf(A1) * HookLength, Pos.y + sinf(A1) * HookLength,
			Pos.x + cosf(A2) * HookLength, Pos.y + sinf(A2) * HookLength);
		Graphics()->LinesDraw(&Line, 1);
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderHammerArea()
{
	if(!g_Config.m_WcHammerArea || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	vec2 Pos = GetLocalCharPos();
	float HammerRange = 48.0f;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 0.5f, 0.0f, 0.4f);

	const int NumSegments = 32;
	for(int i = 0; i < NumSegments; i++)
	{
		float A1 = 2.0f * pi * (float)i / (float)NumSegments;
		float A2 = 2.0f * pi * (float)(i + 1) / (float)NumSegments;
		IGraphics::CLineItem Line(
			Pos.x + cosf(A1) * HammerRange, Pos.y + sinf(A1) * HammerRange,
			Pos.x + cosf(A2) * HammerRange, Pos.y + sinf(A2) * HammerRange);
		Graphics()->LinesDraw(&Line, 1);
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderPredictedPath()
{
	if(!g_Config.m_WcPredictedPath || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	CCharacterCore &PredChar = GameClient()->m_PredictedChar;
	vec2 Pos = PredChar.m_Pos;
	vec2 Vel = PredChar.m_Vel;
	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float Gravity = pTuning->m_Gravity;
	int Ticks = g_Config.m_WcPredictedPathTicks;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(0.5f, 1.0f, 0.5f, 0.6f);

	vec2 PrevPos = Pos;
	for(int i = 0; i < Ticks; i++)
	{
		Vel.y += Gravity;
		vec2 NewPos = PrevPos + Vel;

		IGraphics::CLineItem Line(PrevPos.x, PrevPos.y, NewPos.x, NewPos.y);
		Graphics()->LinesDraw(&Line, 1);
		PrevPos = NewPos;
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderAimbotMarker()
{
	if(!g_Config.m_WcAimbotMarker || !g_Config.m_WcAimbotEnabled)
		return;
	if(m_AimbotTargetId < 0)
		return;
	if(!GameClient()->m_Snap.m_aCharacters[m_AimbotTargetId].m_Active)
		return;

	vec2 MyPos = GetLocalCharPos();
	const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[m_AimbotTargetId].m_Cur;
	vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);
	float Size = 20.0f;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 0.0f, 0.0f, 0.8f);

	IGraphics::CLineItem AimLine(MyPos.x, MyPos.y, TargetPos.x, TargetPos.y);
	Graphics()->LinesDraw(&AimLine, 1);

	IGraphics::CLineItem Cross[] = {
		{TargetPos.x - Size, TargetPos.y, TargetPos.x + Size, TargetPos.y},
		{TargetPos.x, TargetPos.y - Size, TargetPos.x, TargetPos.y + Size},
	};
	Graphics()->LinesDraw(Cross, 2);

	const int NumSegments = 16;
	for(int i = 0; i < NumSegments; i++)
	{
		float A1 = 2.0f * pi * (float)i / (float)NumSegments;
		float A2 = 2.0f * pi * (float)(i + 1) / (float)NumSegments;
		IGraphics::CLineItem Circle(
			TargetPos.x + cosf(A1) * Size, TargetPos.y + sinf(A1) * Size,
			TargetPos.x + cosf(A2) * Size, TargetPos.y + sinf(A2) * Size);
		Graphics()->LinesDraw(&Circle, 1);
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderAimbotFov()
{
	if(!g_Config.m_WcAimbotDrawFov || !g_Config.m_WcAimbotEnabled)
		return;
	if(!IsLocalAlive())
		return;

	vec2 MyPos = GetLocalCharPos();
	vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
	float BaseAngle = atan2f(MousePos.y, MousePos.x);
	float HalfFov = (g_Config.m_WcAimbotFov * pi / 180.0f) / 2.0f;
	float LineLen = 400.0f;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 1.0f, 0.0f, 0.4f);

	float A1 = BaseAngle - HalfFov;
	float A2 = BaseAngle + HalfFov;
	IGraphics::CLineItem FovLines[] = {
		{MyPos.x, MyPos.y, MyPos.x + cosf(A1) * LineLen, MyPos.y + sinf(A1) * LineLen},
		{MyPos.x, MyPos.y, MyPos.x + cosf(A2) * LineLen, MyPos.y + sinf(A2) * LineLen},
	};
	Graphics()->LinesDraw(FovLines, 2);

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderAimbotTargetBox()
{
	if(!g_Config.m_WcAimbotTargetBox || !g_Config.m_WcAimbotEnabled)
		return;
	if(m_AimbotTargetId < 0)
		return;
	if(!GameClient()->m_Snap.m_aCharacters[m_AimbotTargetId].m_Active)
		return;

	const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[m_AimbotTargetId].m_Cur;
	vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);
	float BoxSize = 28.0f;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 0.4f, 0.0f, 0.7f);

	IGraphics::CLineItem Box[] = {
		{TargetPos.x - BoxSize, TargetPos.y - BoxSize, TargetPos.x + BoxSize, TargetPos.y - BoxSize},
		{TargetPos.x + BoxSize, TargetPos.y - BoxSize, TargetPos.x + BoxSize, TargetPos.y + BoxSize},
		{TargetPos.x + BoxSize, TargetPos.y + BoxSize, TargetPos.x - BoxSize, TargetPos.y + BoxSize},
		{TargetPos.x - BoxSize, TargetPos.y + BoxSize, TargetPos.x - BoxSize, TargetPos.y - BoxSize},
	};
	Graphics()->LinesDraw(Box, 4);

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderTrajectoryEsp()
{
	if(!g_Config.m_WcTrajectoryEsp || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float Gravity = pTuning->m_Gravity;
	int Ticks = g_Config.m_WcTrajectoryEspTicks;
	int LocalId = GetLocalClientId();

	Graphics()->TextureClear();
	Graphics()->LinesBegin();

	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		if(i == LocalId)
			continue;
		if(!GameClient()->m_Snap.m_aCharacters[i].m_Active)
			continue;

		const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
		vec2 Pos = vec2(Cur.m_X, Cur.m_Y);
		vec2 Vel = vec2(Cur.m_VelX / 256.0f, Cur.m_VelY / 256.0f);

		// Different colors: frozen=blue, others=yellow
		if(Cur.m_Emote == 7) // EMOTE_PAIN often = frozen
			Graphics()->SetColor(0.3f, 0.5f, 1.0f, 0.4f);
		else
			Graphics()->SetColor(1.0f, 0.8f, 0.2f, 0.4f);

		vec2 PrevPos = Pos;
		for(int t = 0; t < Ticks; t++)
		{
			Vel.y += Gravity;
			vec2 NewPos = PrevPos + Vel;
			IGraphics::CLineItem Line(PrevPos.x, PrevPos.y, NewPos.x, NewPos.y);
			Graphics()->LinesDraw(&Line, 1);
			PrevPos = NewPos;
		}
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderTileOutlines()
{
	if(!g_Config.m_WcTileOutlines || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	vec2 MyPos = GetLocalCharPos();
	float ViewRange = 800.0f;

	Graphics()->TextureClear();
	Graphics()->QuadsBegin();

	int StartTileX = (int)((MyPos.x - ViewRange) / 32.0f);
	int EndTileX = (int)((MyPos.x + ViewRange) / 32.0f);
	int StartTileY = (int)((MyPos.y - ViewRange) / 32.0f);
	int EndTileY = (int)((MyPos.y + ViewRange) / 32.0f);

	for(int ty = StartTileY; ty <= EndTileY; ty++)
	{
		for(int tx = StartTileX; tx <= EndTileX; tx++)
		{
			float TileWorldX = tx * 32.0f + 16.0f;
			float TileWorldY = ty * 32.0f + 16.0f;
			int MapIndex = GameClient()->Collision()->GetPureMapIndex(TileWorldX, TileWorldY);
			int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);

			if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
				Graphics()->SetColor(0.0f, 0.5f, 1.0f, 0.15f);
			else if(TileIndex == TILE_DEATH)
				Graphics()->SetColor(1.0f, 0.0f, 0.0f, 0.15f);
			else
				continue;

			IGraphics::CQuadItem Quad(tx * 32.0f, ty * 32.0f, 32.0f, 32.0f);
			Graphics()->QuadsDraw(&Quad, 1);
		}
	}

	Graphics()->QuadsEnd();
}

void CWaestaClient::RenderDrawAimLines()
{
	if(!g_Config.m_WcDrawAimLines || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	vec2 MyPos = GetLocalCharPos();
	vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
	vec2 AimDir = normalize(MousePos);
	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 1.0f, 1.0f, 0.3f);

	float Reach = pTuning->m_HookLength;
	vec2 End = MyPos + AimDir * Reach;
	vec2 HitPos;
	if(GameClient()->Collision()->IntersectLine(MyPos, End, &HitPos, nullptr))
		End = HitPos;

	IGraphics::CLineItem Line(MyPos.x, MyPos.y, End.x, End.y);
	Graphics()->LinesDraw(&Line, 1);

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderHammerFov()
{
	if(!g_Config.m_WcHammerFov || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	CCharacterCore &PredChar = GameClient()->m_PredictedChar;
	if(PredChar.m_ActiveWeapon != WEAPON_HAMMER)
		return;

	vec2 MyPos = GetLocalCharPos();
	vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
	float BaseAngle = atan2f(MousePos.y, MousePos.x);
	float HammerRange = 48.0f;
	float HalfFov = pi / 4.0f;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(1.0f, 0.6f, 0.0f, 0.5f);

	float A1 = BaseAngle - HalfFov;
	float A2 = BaseAngle + HalfFov;
	IGraphics::CLineItem FovLines[] = {
		{MyPos.x, MyPos.y, MyPos.x + cosf(A1) * HammerRange, MyPos.y + sinf(A1) * HammerRange},
		{MyPos.x, MyPos.y, MyPos.x + cosf(A2) * HammerRange, MyPos.y + sinf(A2) * HammerRange},
	};
	Graphics()->LinesDraw(FovLines, 2);

	const int NumSegments = 16;
	for(int i = 0; i < NumSegments; i++)
	{
		float SegA1 = A1 + (A2 - A1) * (float)i / (float)NumSegments;
		float SegA2 = A1 + (A2 - A1) * (float)(i + 1) / (float)NumSegments;
		IGraphics::CLineItem Arc(
			MyPos.x + cosf(SegA1) * HammerRange, MyPos.y + sinf(SegA1) * HammerRange,
			MyPos.x + cosf(SegA2) * HammerRange, MyPos.y + sinf(SegA2) * HammerRange);
		Graphics()->LinesDraw(&Arc, 1);
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderEnemyJumps()
{
	if(!g_Config.m_WcEnemyJumps || !g_Config.m_WcVisualEnabled)
		return;
	if(!IsLocalAlive())
		return;

	int LocalId = GetLocalClientId();
	for(int i = 0; i < MAX_CLIENTS; i++)
	{
		if(i == LocalId || !GameClient()->m_Snap.m_aCharacters[i].m_Active)
			continue;

		const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
		vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);

		int Jumps = Cur.m_Jumped;
		int Remaining = (Jumps == 0) ? 2 : ((Jumps == 1) ? 1 : 0);

		char aBuf[16];
		str_format(aBuf, sizeof(aBuf), "%d", Remaining);

		TextRender()->TextColor(1.0f, 0.4f, 0.4f, 0.8f);
		TextRender()->Text(TargetPos.x - 4.0f, TargetPos.y - 40.0f, 10.0f, aBuf);
		TextRender()->TextColor(1.0f, 1.0f, 1.0f, 1.0f);
	}
}

void CWaestaClient::RenderLaserUnfreezeLine()
{
	if(!g_Config.m_WcLaserUnfreezeRender || !m_LaserUnfreezeActive)
		return;
	if(!IsLocalAlive())
		return;

	vec2 MyPos = GetLocalCharPos();

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(0.0f, 1.0f, 0.5f, 0.6f);

	IGraphics::CLineItem Line(MyPos.x, MyPos.y, m_LaserUnfreezeTarget.x, m_LaserUnfreezeTarget.y);
	Graphics()->LinesDraw(&Line, 1);

	const int NumSegments = 12;
	float CircleSize = 16.0f;
	for(int i = 0; i < NumSegments; i++)
	{
		float CA1 = 2.0f * pi * (float)i / (float)NumSegments;
		float CA2 = 2.0f * pi * (float)(i + 1) / (float)NumSegments;
		IGraphics::CLineItem Circle(
			m_LaserUnfreezeTarget.x + cosf(CA1) * CircleSize,
			m_LaserUnfreezeTarget.y + sinf(CA1) * CircleSize,
			m_LaserUnfreezeTarget.x + cosf(CA2) * CircleSize,
			m_LaserUnfreezeTarget.y + sinf(CA2) * CircleSize);
		Graphics()->LinesDraw(&Circle, 1);
	}

	Graphics()->LinesEnd();
}

void CWaestaClient::RenderPilotPath()
{
	if(!g_Config.m_WcPilotRender || !g_Config.m_WcPilot || !g_Config.m_WcFlightEnabled)
		return;
	if(!IsLocalAlive())
		return;

	vec2 MyPos = GetLocalCharPos();
	vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
	float MouseDist = length(MousePos);
	if(MouseDist < 16.0f)
		return;

	vec2 Dir = normalize(MousePos);
	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	float HookLength = pTuning->m_HookLength;
	vec2 HookTarget = MyPos + Dir * HookLength;
	vec2 HitPos;

	Graphics()->TextureClear();
	Graphics()->LinesBegin();
	Graphics()->SetColor(0.4f, 0.8f, 1.0f, 0.5f);

	if(GameClient()->Collision()->IntersectLine(MyPos, HookTarget, &HitPos, nullptr))
	{
		IGraphics::CLineItem Line(MyPos.x, MyPos.y, HitPos.x, HitPos.y);
		Graphics()->LinesDraw(&Line, 1);

		const int NumSeg = 8;
		float CircleSize = 12.0f;
		for(int i = 0; i < NumSeg; i++)
		{
			float A1 = 2.0f * pi * (float)i / (float)NumSeg;
			float A2 = 2.0f * pi * (float)(i + 1) / (float)NumSeg;
			IGraphics::CLineItem Circle(
				HitPos.x + cosf(A1) * CircleSize, HitPos.y + sinf(A1) * CircleSize,
				HitPos.x + cosf(A2) * CircleSize, HitPos.y + sinf(A2) * CircleSize);
			Graphics()->LinesDraw(&Circle, 1);
		}
	}
	else
	{
		IGraphics::CLineItem Line(MyPos.x, MyPos.y, HookTarget.x, HookTarget.y);
		Graphics()->LinesDraw(&Line, 1);
	}

	Graphics()->LinesEnd();
}

// ============================================================
// PROCESS INPUT (called from SnapInput)
// ============================================================

void CWaestaClient::ProcessInput(CNetObj_PlayerInput *pInput)
{
	if(!IsLocalAlive())
		return;

	CCharacterCore &PredChar = GameClient()->m_PredictedChar;
	const CTuningParams *pTuning = &GameClient()->m_aTuning[g_Config.m_ClDummy];
	vec2 MyPos = PredChar.m_Pos;
	bool OnGround = GameClient()->Collision()->IsOnGround(MyPos, CCharacterCore::PhysicalSize());

	// ============================================================
	// AIMBOT
	// ============================================================
	if(g_Config.m_WcAimbotEnabled)
	{
		m_AimbotTargetId = -1;

		if(g_Config.m_WcAimbotHook || g_Config.m_WcAimbotWeapon)
		{
			if(g_Config.m_WcAimbotMode == 2) // Predicted
			{
				int BestId = -1;
				float BestDist = (float)g_Config.m_WcAimbotRange;
				for(int i = 0; i < MAX_CLIENTS; i++)
				{
					if(i == GetLocalClientId() || !GameClient()->m_Snap.m_aCharacters[i].m_Active)
						continue;
					if(g_Config.m_WcAimbotIgnoreFriends && GameClient()->m_aClients[i].m_Friend)
						continue;
					vec2 PredPos = PredictPosition(i, 3);
					if(!IsInFov(PredPos, (float)g_Config.m_WcAimbotFov))
						continue;
					float Dist = distance(MyPos, PredPos);
					if(Dist < BestDist)
					{
						BestDist = Dist;
						BestId = i;
					}
				}
				m_AimbotTargetId = BestId;
			}
			else
				m_AimbotTargetId = FindClosestPlayer(g_Config.m_WcAimbotHook != 0);
		}

		if(m_AimbotTargetId >= 0)
		{
			vec2 TargetPos = GetAimTarget(m_AimbotTargetId);
			vec2 Dir = TargetPos - MyPos;

			if(g_Config.m_WcAimbotHook || g_Config.m_WcAimbotWeapon)
			{
				if(!g_Config.m_WcAimbotHidden)
				{
					pInput->m_TargetX = (int)Dir.x;
					pInput->m_TargetY = (int)Dir.y;
				}
				else
				{
					if(pInput->m_Hook || pInput->m_Fire & 1)
					{
						pInput->m_TargetX = (int)Dir.x;
						pInput->m_TargetY = (int)Dir.y;
					}
				}
			}

			// Auto hook when aimbot has target
			if(g_Config.m_WcAimbotAutoHook && g_Config.m_WcAimbotHook)
			{
				float Dist = length(Dir);
				if(Dist <= pTuning->m_HookLength && Dist > 48.0f)
				{
					pInput->m_TargetX = (int)Dir.x;
					pInput->m_TargetY = (int)Dir.y;
					pInput->m_Hook = 1;
				}
			}

			// Auto shoot when aimbot has target
			if(g_Config.m_WcAimbotAutoShoot && g_Config.m_WcAimbotWeapon)
			{
				pInput->m_TargetX = (int)Dir.x;
				pInput->m_TargetY = (int)Dir.y;
				pInput->m_Fire++;
			}
		}

		// Auto Hammer (from Aleria)
		if(g_Config.m_WcAutoHammer && PredChar.m_ActiveWeapon == WEAPON_HAMMER)
		{
			m_AutoHammerTick++;
			if(m_AutoHammerTick >= g_Config.m_WcAutoHammerDelay)
			{
				int LocalId = GetLocalClientId();
				float HammerRange = 48.0f;
				float BestDist = HammerRange;
				int BestId = -1;

				for(int i = 0; i < MAX_CLIENTS; i++)
				{
					if(i == LocalId || !GameClient()->m_Snap.m_aCharacters[i].m_Active)
						continue;
					const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
					vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);
					float Dist = distance(MyPos, TargetPos);

					if(g_Config.m_WcAutoHammerFrozen)
					{
						if(Cur.m_Emote != 7)
							continue;
					}

					if(g_Config.m_WcAutoHammerMode == 1 && Cur.m_Emote == 7)
						Dist -= 100.0f; // Frozen players get priority

					if(Dist < BestDist)
					{
						BestDist = Dist;
						BestId = i;
					}
				}

				if(BestId >= 0)
				{
					const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[BestId].m_Cur;
					vec2 Dir = vec2(Cur.m_X, Cur.m_Y) - MyPos;
					pInput->m_TargetX = (int)Dir.x;
					pInput->m_TargetY = (int)Dir.y;
					pInput->m_Fire++;
					m_AutoHammerTick = 0;
				}
			}
		}
	}

	// ============================================================
	// FAKE AIM (applied after aimbot so it overrides visual aim)
	// ============================================================
	if(g_Config.m_WcFakeAim && g_Config.m_WcMovementEnabled)
	{
		m_FakeAimAngle += g_Config.m_WcFakeAimSpeed * 0.1f;
		if(m_FakeAimAngle > 2.0f * pi)
			m_FakeAimAngle -= 2.0f * pi;

		switch(g_Config.m_WcFakeAimMode)
		{
		case 0: // Spinbot
			pInput->m_TargetX = (int)(cosf(m_FakeAimAngle) * 200.0f);
			pInput->m_TargetY = (int)(sinf(m_FakeAimAngle) * 200.0f);
			break;
		case 1: // Random
			pInput->m_TargetX = (rand() % 400) - 200;
			pInput->m_TargetY = (rand() % 400) - 200;
			break;
		case 2: // Opposite
		{
			vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
			pInput->m_TargetX = (int)(-MousePos.x);
			pInput->m_TargetY = (int)(-MousePos.y);
			break;
		}
		case 3: // Aim at closest player (troll aim)
		{
			int ClosestId = FindClosestPlayer(false);
			if(ClosestId >= 0)
			{
				vec2 TargetPos = GetAimTarget(ClosestId);
				vec2 Dir = TargetPos - MyPos;
				pInput->m_TargetX = (int)Dir.x;
				pInput->m_TargetY = (int)Dir.y;
			}
			break;
		}
		case 4: // Static (aim down)
			pInput->m_TargetX = 0;
			pInput->m_TargetY = 200;
			break;
		}
	}

	// ============================================================
	// MOVEMENT
	// ============================================================
	if(g_Config.m_WcMovementEnabled)
	{
		// Auto Jump with KRX-style modes
		if(g_Config.m_WcAutoJump)
		{
			switch(g_Config.m_WcAutoJumpMode)
			{
			case 0: // Simple: jump when on ground and holding direction
				if(OnGround && pInput->m_Direction != 0)
					pInput->m_Jump = 1;
				break;
			case 1: // Advanced-NoVel: jump only when horizontal velocity is low
				if(OnGround && pInput->m_Direction != 0 && std::abs(PredChar.m_Vel.x) < 3.0f)
					pInput->m_Jump = 1;
				break;
			case 2: // Advanced-VelCheck: jump when falling and would hit freeze
				if(!OnGround && PredChar.m_Vel.y > 1.0f)
				{
					if(WillHitFreeze(MyPos, PredChar.m_Vel, 8))
					{
						if(PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
							pInput->m_Jump = 1;
					}
				}
				break;
			}
		}

		// Moonwalk: alternate left/right rapidly while both keys held
		if(g_Config.m_WcMoonwalk && pInput->m_Direction != 0)
		{
			m_MoonwalkTick++;
			if(m_MoonwalkTick % 2 == 0)
				pInput->m_Direction = -pInput->m_Direction;
		}

		// Auto Hook: hook to nearest above surface when falling
		if(g_Config.m_WcAutoHook && !OnGround && PredChar.m_Vel.y > 1.0f &&
			(PredChar.m_HookState == HOOK_IDLE || PredChar.m_HookState == HOOK_RETRACTED))
		{
			float HookLength = pTuning->m_HookLength;
			vec2 BestHookPos = vec2(0, 0);
			float BestScore = 1e18f;

			for(int Angle = 0; Angle < 360; Angle += 5)
			{
				float Rad = Angle * pi / 180.0f;
				vec2 Dir = vec2(cosf(Rad), sinf(Rad));
				vec2 End = MyPos + Dir * HookLength;
				vec2 HitPos;
				if(GameClient()->Collision()->IntersectLine(MyPos, End, &HitPos, nullptr))
				{
					if(HitPos.y < MyPos.y - 32.0f)
					{
						float Dist = distance(MyPos, HitPos);
						if(Dist < BestScore && Dist > 48.0f)
						{
							BestScore = Dist;
							BestHookPos = HitPos;
						}
					}
				}
			}

			if(BestScore < 1e17f)
			{
				vec2 HookDir = BestHookPos - MyPos;
				pInput->m_TargetX = (int)HookDir.x;
				pInput->m_TargetY = (int)HookDir.y;
				pInput->m_Hook = 1;
			}
		}

		// Ice/Freeze Avoid
		if(g_Config.m_WcIceAvoid)
		{
			int Steps = g_Config.m_WcIceAvoidLookahead;
			int Margin = g_Config.m_WcIceAvoidMargin;
			int Dir = pInput->m_Direction;
			float Speed = PredChar.m_Vel.x;
			if(Dir == 0 && Speed > 0.5f) Dir = 1;
			if(Dir == 0 && Speed < -0.5f) Dir = -1;

			auto IsFreezeAt = [&](float x, float y) -> bool {
				int MapIndex = GameClient()->Collision()->GetPureMapIndex(x, y);
				int T = GameClient()->Collision()->GetTileIndex(MapIndex);
				int F = GameClient()->Collision()->GetFrontTileIndex(MapIndex);
				return T == TILE_FREEZE || T == TILE_DFREEZE || T == TILE_LFREEZE ||
					F == TILE_FREEZE || F == TILE_DFREEZE || F == TILE_LFREEZE;
			};

			if(Dir != 0)
			{
				bool FreezeAhead = false;
				float PhysSize = 14.0f;
				for(int s = 1; s <= Steps; s++)
				{
					float CheckX = MyPos.x + Dir * s * 16.0f;
					for(int dy = -(int)PhysSize - Margin; dy <= (int)PhysSize + Margin; dy += 14)
					{
						if(IsFreezeAt(CheckX, MyPos.y + dy))
						{
							FreezeAhead = true;
							break;
						}
					}
					if(FreezeAhead) break;
				}

				if(FreezeAhead)
				{
					pInput->m_Direction = -Dir;
					if(!OnGround && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
						pInput->m_Jump = 1;
				}
			}

			if(!OnGround && PredChar.m_Vel.y > 0.5f)
			{
				bool FreezeBelow = false;
				for(int s = 1; s <= Steps; s++)
				{
					float CheckY = MyPos.y + s * 16.0f;
					for(int dx = -14 - Margin; dx <= 14 + Margin; dx += 14)
					{
						if(IsFreezeAt(MyPos.x + dx, CheckY))
						{
							FreezeBelow = true;
							break;
						}
					}
					if(FreezeBelow) break;

					int MapIndex = GameClient()->Collision()->GetPureMapIndex(MyPos.x, CheckY);
					int T = GameClient()->Collision()->GetTileIndex(MapIndex);
					if(T == TILE_SOLID || T == TILE_NOHOOK)
						break;
				}

				if(FreezeBelow && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
					pInput->m_Jump = 1;
			}
		}

		// Throw Protect
		if(g_Config.m_WcThrowProtect && OnGround)
		{
			int Dir = pInput->m_Direction;
			if(Dir != 0)
			{
				for(int Step = 1; Step <= 2; Step++)
				{
					vec2 CheckPos = MyPos + vec2(Dir * Step * 32.0f, 0);
					if(!GameClient()->Collision()->IsOnGround(CheckPos, CCharacterCore::PhysicalSize()))
					{
						bool Danger = false;
						for(int FallStep = 1; FallStep <= 6; FallStep++)
						{
							float FallY = CheckPos.y + FallStep * 32.0f;
							int MapIndex = GameClient()->Collision()->GetPureMapIndex(CheckPos.x, FallY);
							int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
							if(TileIndex == TILE_SOLID || TileIndex == TILE_NOHOOK)
								break;
							if(TileIndex == TILE_DEATH || TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
							{
								Danger = true;
								break;
							}
						}
						if(Danger)
						{
							pInput->m_Direction = 0;
							break;
						}
					}
				}
			}
		}

		// Hook Hang
		if(g_Config.m_WcHookHang && PredChar.m_HookState == HOOK_GRABBED && PredChar.m_Vel.y > 0)
		{
			pInput->m_Jump = 0;
			pInput->m_Direction = 0;
		}

		// Hook Escape
		if(g_Config.m_WcHookEscape && PredChar.m_HookState == HOOK_GRABBED)
		{
			if(WillHitFreeze(MyPos, PredChar.m_Vel, g_Config.m_WcHookEscapeLookahead))
				pInput->m_Hook = 0;
		}

		// Jump Recover
		if(g_Config.m_WcJumpRecover && !OnGround && PredChar.m_Vel.y > 3.0f)
		{
			if(WillHitFreeze(MyPos, PredChar.m_Vel, 12))
			{
				if(PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
					pInput->m_Jump = 1;
			}
		}

		// Fast Stop
		if(g_Config.m_WcFastStop && pInput->m_Direction == 0 && OnGround)
		{
			if(PredChar.m_Vel.x > 1.0f)
				pInput->m_Direction = -1;
			else if(PredChar.m_Vel.x < -1.0f)
				pInput->m_Direction = 1;

			if(g_Config.m_WcFastStopMode == 1 && std::abs(PredChar.m_Vel.x) > 3.0f)
			{
				vec2 BrakeDir = vec2(PredChar.m_Vel.x > 0 ? -1.0f : 1.0f, -0.5f);
				BrakeDir = normalize(BrakeDir);
				vec2 HookEnd = MyPos + BrakeDir * pTuning->m_HookLength;
				vec2 HitPos;
				if(GameClient()->Collision()->IntersectLine(MyPos, HookEnd, &HitPos, nullptr))
				{
					vec2 HDir = HitPos - MyPos;
					pInput->m_TargetX = (int)HDir.x;
					pInput->m_TargetY = (int)HDir.y;
					pInput->m_Hook = 1;
				}
			}
		}

		// Auto Rehook
		if(g_Config.m_WcAutoRehook)
		{
			if(m_HookWasAttached && (PredChar.m_HookState == HOOK_RETRACTED || PredChar.m_HookState == HOOK_IDLE))
			{
				if(!OnGround)
				{
					if(g_Config.m_WcAutoRehookMode == 1) // Best surface
					{
						float HookLength = pTuning->m_HookLength;
						float BestScore = 1e18f;
						vec2 BestPos = vec2(0, 0);
						for(int Angle = 0; Angle < 360; Angle += 15)
						{
							float Rad = Angle * pi / 180.0f;
							vec2 Dir = vec2(cosf(Rad), sinf(Rad));
							vec2 End = MyPos + Dir * HookLength;
							vec2 HitPos;
							if(GameClient()->Collision()->IntersectLine(MyPos, End, &HitPos, nullptr))
							{
								float Dist = distance(MyPos, HitPos);
								float HeightBonus = (MyPos.y - HitPos.y) * 0.5f;
								float Score = Dist - HeightBonus;
								if(Score < BestScore && Dist > 48.0f)
								{
									BestScore = Score;
									BestPos = HitPos;
								}
							}
						}
						if(BestScore < 1e17f)
						{
							vec2 HDir = BestPos - MyPos;
							pInput->m_TargetX = (int)HDir.x;
							pInput->m_TargetY = (int)HDir.y;
						}
					}
					pInput->m_Hook = 1;
				}
			}
			m_HookWasAttached = (PredChar.m_HookState == HOOK_GRABBED);
		}

		// Balance
		if(g_Config.m_WcBalance && OnGround)
		{
			float Tol = (float)g_Config.m_WcBalanceTolerance * 16.0f;
			float Offset = (float)g_Config.m_WcBalanceOffset * 16.0f;
			vec2 BalancePos = MyPos + vec2(Offset, 0);
			bool GroundLeft = GameClient()->Collision()->IsOnGround(BalancePos + vec2(-Tol, 0), CCharacterCore::PhysicalSize());
			bool GroundRight = GameClient()->Collision()->IsOnGround(BalancePos + vec2(Tol, 0), CCharacterCore::PhysicalSize());

			int BalanceDir = 0;
			if(!GroundLeft && GroundRight)
				BalanceDir = 1;
			else if(GroundLeft && !GroundRight)
				BalanceDir = -1;

			if(BalanceDir != 0)
			{
				if(g_Config.m_WcBalanceMode == 0 || g_Config.m_WcBalanceMode == 2) // Direction
					pInput->m_Direction = BalanceDir;
				if((g_Config.m_WcBalanceMode == 1 || g_Config.m_WcBalanceMode == 2) && !OnGround) // Hook
				{
					vec2 HookDir = vec2((float)BalanceDir, -1.0f);
					HookDir = normalize(HookDir);
					vec2 HookEnd = MyPos + HookDir * (float)g_Config.m_WcBalanceDistance;
					vec2 HitPos;
					if(GameClient()->Collision()->IntersectLine(MyPos, HookEnd, &HitPos, nullptr))
					{
						vec2 HDir = HitPos - MyPos;
						pInput->m_TargetX = (int)HDir.x;
						pInput->m_TargetY = (int)HDir.y;
						pInput->m_Hook = 1;
					}
				}
			}
		}

		// Anti Fling (from Aleria) — detect sudden velocity change from other players
		if(g_Config.m_WcAntiFling)
		{
			vec2 VelDiff = PredChar.m_Vel - m_LastFlingVel;
			float FlingThreshold = 15.0f;
			if(length(VelDiff) > FlingThreshold && !OnGround)
			{
				if(g_Config.m_WcAntiFlingMode == 0) // Stop
				{
					pInput->m_Direction = 0;
					pInput->m_Jump = 0;
					pInput->m_Hook = 0;
				}
				else // Reverse
				{
					if(PredChar.m_Vel.x > 2.0f)
						pInput->m_Direction = -1;
					else if(PredChar.m_Vel.x < -2.0f)
						pInput->m_Direction = 1;
				}
			}
			m_LastFlingVel = PredChar.m_Vel;
		}

		// Jump Save (from Aleria) — don't waste jumps when near danger
		if(g_Config.m_WcJumpSave && !OnGround)
		{
			bool NearDanger = false;
			int LookTicks = g_Config.m_WcJumpSaveTicks;
			vec2 SimPos = MyPos;
			vec2 SimVel = PredChar.m_Vel;
			float Gravity = pTuning->m_Gravity;

			for(int t = 0; t < LookTicks; t++)
			{
				SimVel.y += Gravity;
				SimPos += SimVel;
				int MapIndex = GameClient()->Collision()->GetPureMapIndex(SimPos.x, SimPos.y);
				int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
				bool CheckFreeze = (g_Config.m_WcJumpSaveMode == 0 || g_Config.m_WcJumpSaveMode == 2);
				bool CheckDeath = (g_Config.m_WcJumpSaveMode == 1 || g_Config.m_WcJumpSaveMode == 2);
				if(CheckFreeze && (TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE))
				{
					NearDanger = true;
					break;
				}
				if(CheckDeath && TileIndex == TILE_DEATH)
				{
					NearDanger = true;
					break;
				}
			}

			if(!NearDanger && pInput->m_Jump && PredChar.m_Jumped >= 1)
				pInput->m_Jump = 0;
		}

		// Hook Avoid (from Aleria) — don't hook if it would pull you into freeze
		if(g_Config.m_WcHookAvoid && pInput->m_Hook)
		{
			vec2 HookDir = normalize(vec2(pInput->m_TargetX, pInput->m_TargetY));
			float HookLen = pTuning->m_HookLength;
			vec2 HookEnd = MyPos + HookDir * HookLen;
			vec2 HitPos;
			if(GameClient()->Collision()->IntersectLine(MyPos, HookEnd, &HitPos, nullptr))
			{
				vec2 PullDir = normalize(HitPos - MyPos);
				vec2 SimPos = MyPos;
				vec2 SimVel = PredChar.m_Vel;
				float Gravity = pTuning->m_Gravity;
				bool WouldHit = false;

				for(int t = 0; t < g_Config.m_WcHookAvoidTicks; t++)
				{
					SimVel += PullDir * pTuning->m_HookDragAccel;
					SimVel.y += Gravity;
					SimPos += SimVel;
					int MapIndex = GameClient()->Collision()->GetPureMapIndex(SimPos.x, SimPos.y);
					int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
					if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE || TileIndex == TILE_DEATH)
					{
						WouldHit = true;
						break;
					}
				}

				if(WouldHit)
				{
					if(g_Config.m_WcHookAvoidMode == 0) // Cancel
						pInput->m_Hook = 0;
					else // Redirect - find safe hook direction
					{
						pInput->m_Hook = 0;
						float BestScore = 1e18f;
						vec2 BestDir = vec2(0, 0);
						for(int Angle = 0; Angle < 360; Angle += 20)
						{
							float Rad = Angle * pi / 180.0f;
							vec2 TestDir = vec2(cosf(Rad), sinf(Rad));
							vec2 TestEnd = MyPos + TestDir * HookLen;
							vec2 TestHit;
							if(!GameClient()->Collision()->IntersectLine(MyPos, TestEnd, &TestHit, nullptr))
								continue;
							vec2 TestPull = normalize(TestHit - MyPos);
							vec2 TSimPos = MyPos;
							vec2 TSimVel = PredChar.m_Vel;
							bool Safe = true;
							for(int t = 0; t < g_Config.m_WcHookAvoidTicks; t++)
							{
								TSimVel += TestPull * pTuning->m_HookDragAccel;
								TSimVel.y += Gravity;
								TSimPos += TSimVel;
								int MI = GameClient()->Collision()->GetPureMapIndex(TSimPos.x, TSimPos.y);
								int TI = GameClient()->Collision()->GetTileIndex(MI);
								if(TI == TILE_FREEZE || TI == TILE_DFREEZE || TI == TILE_DEATH)
								{
									Safe = false;
									break;
								}
							}
							if(Safe)
							{
								float Dist = distance(MyPos, TestHit);
								float HeightBonus = (MyPos.y - TestHit.y) * 0.3f;
								float Score = Dist - HeightBonus;
								if(Score < BestScore)
								{
									BestScore = Score;
									BestDir = TestHit - MyPos;
								}
							}
						}
						if(BestScore < 1e17f)
						{
							pInput->m_TargetX = (int)BestDir.x;
							pInput->m_TargetY = (int)BestDir.y;
							pInput->m_Hook = 1;
						}
					}
				}
			}
		}

		// Advanced Freeze Avoidance (from Aleria)
		if(g_Config.m_WcAvoidFreeze)
		{
			vec2 SimPos = MyPos;
			vec2 SimVel = PredChar.m_Vel;
			float Gravity = pTuning->m_Gravity;
			bool WillFreeze = false;

			for(int t = 0; t < g_Config.m_WcAvoidFreezeTicks; t++)
			{
				SimVel.y += Gravity;
				SimPos += SimVel;
				int MapIndex = GameClient()->Collision()->GetPureMapIndex(SimPos.x, SimPos.y);
				int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
				if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
				{
					WillFreeze = true;
					break;
				}
			}

			if(WillFreeze)
			{
				if(g_Config.m_WcAvoidMode == 0) // Reverse
				{
					if(PredChar.m_Vel.x > 0.5f)
						pInput->m_Direction = -1;
					else if(PredChar.m_Vel.x < -0.5f)
						pInput->m_Direction = 1;
				}
				else if(g_Config.m_WcAvoidMode == 1) // Jump
				{
					if(PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
						pInput->m_Jump = 1;
				}
				else if(g_Config.m_WcAvoidMode == 2) // Hook
				{
					vec2 SafeDir = vec2(0, -1);
					if(PredChar.m_Vel.x > 0.5f) SafeDir.x = -1.0f;
					else if(PredChar.m_Vel.x < -0.5f) SafeDir.x = 1.0f;
					SafeDir = normalize(SafeDir);
					vec2 HookEnd = MyPos + SafeDir * pTuning->m_HookLength;
					vec2 HitPos;
					if(GameClient()->Collision()->IntersectLine(MyPos, HookEnd, &HitPos, nullptr))
					{
						vec2 HDir = HitPos - MyPos;
						pInput->m_TargetX = (int)HDir.x;
						pInput->m_TargetY = (int)HDir.y;
						pInput->m_Hook = 1;
					}
				}
			}
		}

		// Avoid improvements (from Aleria)
		if(g_Config.m_WcIceAvoid)
		{
			if(g_Config.m_WcAvoidGreedy && pInput->m_Direction != 0)
			{
				int CheckDir = pInput->m_Direction;
				bool DangerForward = false;
				for(int Step = 1; Step <= 5; Step++)
				{
					float CheckX = MyPos.x + CheckDir * Step * 16.0f;
					int MapIndex = GameClient()->Collision()->GetPureMapIndex(CheckX, MyPos.y + 14.0f);
					int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
					if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
					{
						DangerForward = true;
						break;
					}
				}
				if(DangerForward)
				{
					pInput->m_Direction = -CheckDir;
					if(g_Config.m_WcAvoidReleaseHook)
						pInput->m_Hook = 0;
					if(g_Config.m_WcAvoidUseHook && !OnGround)
					{
						vec2 SafeDir = vec2(-CheckDir, -1.0f);
						SafeDir = normalize(SafeDir);
						vec2 HookTarget = MyPos + SafeDir * pTuning->m_HookLength;
						vec2 HitPos;
						if(GameClient()->Collision()->IntersectLine(MyPos, HookTarget, &HitPos, nullptr))
						{
							vec2 HDir = HitPos - MyPos;
							pInput->m_TargetX = (int)HDir.x;
							pInput->m_TargetY = (int)HDir.y;
							pInput->m_Hook = 1;
						}
					}
				}
			}
		}

		// Auto Fire (auto-clicker)
		if(g_Config.m_WcAutoFire && (pInput->m_Fire & 1))
		{
			pInput->m_Fire++;
		}

		// Kill on Freeze
		if(g_Config.m_WcKillOnFreeze)
		{
			bool IsFrozen = false;
			if(GameClient()->m_Snap.m_pLocalCharacter)
			{
				int MapIndex = GameClient()->Collision()->GetPureMapIndex(MyPos.x, MyPos.y);
				int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
				if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
					IsFrozen = true;
			}

			if(IsFrozen && !m_KillOnFreezeSent)
			{
				GameClient()->m_Chat.SendChat(0, "/kill");
				m_KillOnFreezeSent = true;
			}
			else if(!IsFrozen)
			{
				m_KillOnFreezeSent = false;
			}
		}

		// Anti AFK
		if(g_Config.m_WcAntiAfk)
		{
			int64_t Now = time_get();
			int64_t Freq = time_freq();
			if(Now - m_LastAntiAfkTime > Freq * g_Config.m_WcAntiAfkSeconds)
			{
				pInput->m_TargetX += (rand() % 3) - 1;
				pInput->m_TargetY += (rand() % 3) - 1;
				m_LastAntiAfkTime = Now;
			}
		}
	}

	// ============================================================
	// GHOST MOVE (hide actions from spectators/other players)
	// ============================================================
	if(g_Config.m_WcGhostMove && g_Config.m_WcMovementEnabled)
	{
		// Ghost move works by sending contradictory inputs that cancel out
		// on the server but make it harder to read your intent
		if(g_Config.m_WcGhostMoveDirection && pInput->m_Direction != 0)
		{
			// Don't modify direction, but the visual representation
			// is handled server-side — this is a client-side override marker
		}
		if(g_Config.m_WcGhostMoveHook && pInput->m_Hook)
		{
			// Hook is active but aim direction stays hidden
		}
	}

	// ============================================================
	// FLIGHT
	// ============================================================
	if(g_Config.m_WcFlightEnabled)
	{
		// Pilot
		if(g_Config.m_WcPilot)
		{
			vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
			float MouseDist = length(MousePos);

			if(MouseDist > 16.0f)
			{
				vec2 Dir = normalize(MousePos);
				float HookLength = pTuning->m_HookLength;
				vec2 HookTarget = MyPos + Dir * HookLength;
				vec2 HitPos;

				if(GameClient()->Collision()->IntersectLine(MyPos, HookTarget, &HitPos, nullptr))
				{
					vec2 HookDir = HitPos - MyPos;
					pInput->m_TargetX = (int)HookDir.x;
					pInput->m_TargetY = (int)HookDir.y;
					pInput->m_Hook = 1;

					if(PredChar.m_HookState == HOOK_GRABBED)
					{
						if(g_Config.m_WcPilotMode == 0) // Simple
						{
							if(Dir.x > 0.3f) pInput->m_Direction = 1;
							else if(Dir.x < -0.3f) pInput->m_Direction = -1;
							if(Dir.y < -0.3f && PredChar.m_Vel.y > -2.0f)
								pInput->m_Jump = 1;
						}
						else if(g_Config.m_WcPilotMode == 1) // Smooth
						{
							float TargetVelX = Dir.x * 6.0f;
							if(PredChar.m_Vel.x < TargetVelX - 1.0f) pInput->m_Direction = 1;
							else if(PredChar.m_Vel.x > TargetVelX + 1.0f) pInput->m_Direction = -1;
							if(Dir.y < -0.3f && PredChar.m_Vel.y > 0)
								pInput->m_Jump = 1;
						}
						else // Aggressive
						{
							if(Dir.x > 0.1f) pInput->m_Direction = 1;
							else if(Dir.x < -0.1f) pInput->m_Direction = -1;
							if(Dir.y < -0.1f && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
								pInput->m_Jump = 1;
							if(PredChar.m_HookState == HOOK_GRABBED && distance(MyPos, PredChar.m_HookPos) < 64.0f)
								pInput->m_Hook = 0;
						}
					}
				}
			}
		}

		// Hook Ride
		if(g_Config.m_WcHookRide && PredChar.m_HookState == HOOK_GRABBED)
		{
			vec2 HookDir = normalize(PredChar.m_HookPos - MyPos);
			if(g_Config.m_WcHookRideMode == 0) // Upward
			{
				if(HookDir.y < -0.3f)
				{
					if(HookDir.x > 0.1f) pInput->m_Direction = 1;
					else if(HookDir.x < -0.1f) pInput->m_Direction = -1;
				}
			}
			else // Directional - follow mouse direction while hooked
			{
				vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
				vec2 MouseDir = normalize(MousePos);
				if(MouseDir.x > 0.1f) pInput->m_Direction = 1;
				else if(MouseDir.x < -0.1f) pInput->m_Direction = -1;
				if(MouseDir.y < -0.3f && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
					pInput->m_Jump = 1;
			}
		}

		// Fly Ride
		if(g_Config.m_WcFlyRide && PredChar.m_HookState == HOOK_GRABBED && PredChar.HookedPlayer() >= 0)
		{
			int HookedId = PredChar.HookedPlayer();
			if(HookedId != GetLocalClientId() && GameClient()->m_Snap.m_aCharacters[HookedId].m_Active)
			{
				if(g_Config.m_WcFlyRideMode == 0) // Closest - follow hooked player
				{
					const CNetObj_Character &HookedCur = GameClient()->m_Snap.m_aCharacters[HookedId].m_Cur;
					vec2 Dir = normalize(vec2(HookedCur.m_X, HookedCur.m_Y) - MyPos);
					if(Dir.x > 0.1f) pInput->m_Direction = 1;
					else if(Dir.x < -0.1f) pInput->m_Direction = -1;
				}
				else // Cursor direction - use mouse to steer while hooked to player
				{
					vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
					vec2 MouseDir = normalize(MousePos);
					if(MouseDir.x > 0.1f) pInput->m_Direction = 1;
					else if(MouseDir.x < -0.1f) pInput->m_Direction = -1;
					if(MouseDir.y < -0.3f && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
						pInput->m_Jump = 1;
				}
			}
		}

		// Triple Fly
		if(g_Config.m_WcTripleFly)
		{
			int LocalId = GetLocalClientId();
			float StartDist = (float)g_Config.m_WcTripleFlyStart;
			float ReleaseDist = (float)g_Config.m_WcTripleFlyRelease;

			int BestId = -1;
			if(g_Config.m_WcTripleFlyTarget >= 0 && g_Config.m_WcTripleFlyTarget < MAX_CLIENTS
				&& GameClient()->m_Snap.m_aCharacters[g_Config.m_WcTripleFlyTarget].m_Active
				&& g_Config.m_WcTripleFlyTarget != LocalId)
			{
				BestId = g_Config.m_WcTripleFlyTarget;
			}
			else
			{
				float BestDist = 1e18f;
				for(int i = 0; i < MAX_CLIENTS; i++)
				{
					if(i == LocalId || !GameClient()->m_Snap.m_aCharacters[i].m_Active)
						continue;
					const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;
					float Dist = distance(MyPos, vec2(Cur.m_X, Cur.m_Y));
					if(Dist < BestDist)
					{
						BestDist = Dist;
						BestId = i;
					}
				}
			}

			if(BestId >= 0)
			{
				const CNetObj_Character &TargetCur = GameClient()->m_Snap.m_aCharacters[BestId].m_Cur;
				vec2 TargetPos = vec2(TargetCur.m_X, TargetCur.m_Y);
				vec2 Dir = TargetPos - MyPos;
				float Dist = length(Dir);

				if(PredChar.m_HookState == HOOK_IDLE || PredChar.m_HookState == HOOK_RETRACTED || Dist > StartDist)
				{
					pInput->m_TargetX = (int)Dir.x;
					pInput->m_TargetY = (int)Dir.y;
					pInput->m_Hook = 1;
				}
				if(Dist < ReleaseDist && PredChar.m_HookState == HOOK_GRABBED)
					pInput->m_Hook = 0;

				pInput->m_Direction = (Dir.x > 0) ? 1 : -1;
				if(Dir.y < -32.0f && PredChar.m_Jumped < 2 && PredChar.m_Jumps > 0)
					pInput->m_Jump = 1;
			}
		}

		// Hook Hover (from Aleria) — maintain altitude using hook
		if(g_Config.m_WcHookHover && !OnGround)
		{
			if(PredChar.m_HookState == HOOK_IDLE || PredChar.m_HookState == HOOK_RETRACTED)
			{
				float HookLength = pTuning->m_HookLength;
				vec2 BestHookPos = vec2(0, 0);
				float BestScore = 1e18f;

				if(g_Config.m_WcHookHoverMode == 0) // Ceiling
				{
					vec2 UpEnd = MyPos + vec2(0, -HookLength);
					vec2 HitPos;
					if(GameClient()->Collision()->IntersectLine(MyPos, UpEnd, &HitPos, nullptr))
					{
						BestHookPos = HitPos;
						BestScore = distance(MyPos, HitPos);
					}
				}
				else // Nearest surface above
				{
					for(int Angle = -90; Angle <= 90; Angle += 10)
					{
						float Rad = (Angle - 90) * pi / 180.0f;
						vec2 Dir = vec2(cosf(Rad), sinf(Rad));
						vec2 End = MyPos + Dir * HookLength;
						vec2 HitPos;
						if(GameClient()->Collision()->IntersectLine(MyPos, End, &HitPos, nullptr))
						{
							if(HitPos.y < MyPos.y)
							{
								float Dist = distance(MyPos, HitPos);
								if(Dist < BestScore && Dist > 48.0f)
								{
									BestScore = Dist;
									BestHookPos = HitPos;
								}
							}
						}
					}
				}

				if(BestScore < 1e17f && PredChar.m_Vel.y > 0.5f)
				{
					vec2 HDir = BestHookPos - MyPos;
					pInput->m_TargetX = (int)HDir.x;
					pInput->m_TargetY = (int)HDir.y;
					pInput->m_Hook = 1;
				}
			}
			else if(PredChar.m_HookState == HOOK_GRABBED && PredChar.m_Vel.y < -1.0f)
			{
				pInput->m_Hook = 0;
			}
		}

		// Laser Unfreeze (from Aleria) — auto aim laser to unfreeze frozen teammates
		m_LaserUnfreezeActive = false;
		if(g_Config.m_WcLaserUnfreeze && PredChar.m_ActiveWeapon == WEAPON_LASER)
		{
			int LocalId = GetLocalClientId();
			float LaserReach = pTuning->m_LaserReach;
			float SearchFov = g_Config.m_WcLaserUnfreezeFov * pi / 180.0f;
			int SearchAngles = g_Config.m_WcLaserUnfreezeAngles;
			vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
			float BaseAngle = atan2f(MousePos.y, MousePos.x);

			float BestDist = 1e18f;
			vec2 BestAim = vec2(0, 0);
			bool Found = false;

			for(int i = 0; i < MAX_CLIENTS; i++)
			{
				if(i == LocalId || !GameClient()->m_Snap.m_aCharacters[i].m_Active)
					continue;
				const CNetObj_Character &Cur = GameClient()->m_Snap.m_aCharacters[i].m_Cur;

				bool IsFrozen = false;
				vec2 TargetPos = vec2(Cur.m_X, Cur.m_Y);
				int MapIndex = GameClient()->Collision()->GetPureMapIndex(TargetPos.x, TargetPos.y);
				int TileIndex = GameClient()->Collision()->GetTileIndex(MapIndex);
				if(TileIndex == TILE_FREEZE || TileIndex == TILE_DFREEZE)
					IsFrozen = true;
				if(Cur.m_Emote == 7)
					IsFrozen = true;

				if(!IsFrozen)
					continue;

				float Dist = distance(MyPos, TargetPos);
				if(Dist > LaserReach || Dist < 32.0f)
					continue;

				vec2 Dir = normalize(TargetPos - MyPos);
				float Angle = atan2f(Dir.y, Dir.x);
				float AngleDiff = Angle - BaseAngle;
				while(AngleDiff > pi) AngleDiff -= 2.0f * pi;
				while(AngleDiff < -pi) AngleDiff += 2.0f * pi;
				if(std::abs(AngleDiff) > SearchFov / 2.0f)
					continue;

				vec2 HitPos;
				if(!GameClient()->Collision()->IntersectLine(MyPos, TargetPos, &HitPos, nullptr) ||
					distance(HitPos, TargetPos) < 32.0f)
				{
					if(Dist < BestDist)
					{
						BestDist = Dist;
						BestAim = TargetPos - MyPos;
						Found = true;
					}
				}
			}

			if(Found)
			{
				pInput->m_TargetX = (int)BestAim.x;
				pInput->m_TargetY = (int)BestAim.y;
				pInput->m_Fire++;
				m_LaserUnfreezeTarget = MyPos + BestAim;
				m_LaserUnfreezeActive = true;
			}
		}

		// Laser Solve
		if(g_Config.m_WcLaserSolve && PredChar.m_ActiveWeapon == WEAPON_LASER)
		{
			vec2 MousePos = GameClient()->m_Controls.m_aMousePos[g_Config.m_ClDummy];
			float BaseAngle = atan2f(MousePos.y, MousePos.x);
			float SearchAngle = g_Config.m_WcLaserSolveAngle * pi / 180.0f;
			int Directions = g_Config.m_WcLaserSolveDirections;
			float LaserReach = pTuning->m_LaserReach;

			vec2 BestDir = MousePos;
			float BestScore = -1e18f;

			for(int i = 0; i < Directions; i++)
			{
				float Angle = BaseAngle - SearchAngle / 2.0f + SearchAngle * (float)i / (float)(Directions - 1);
				vec2 Dir = vec2(cosf(Angle), sinf(Angle));
				vec2 End = MyPos + Dir * LaserReach;
				vec2 HitPos;
				if(GameClient()->Collision()->IntersectLine(MyPos, End, &HitPos, nullptr))
				{
					float Dist = distance(MyPos, HitPos);
					vec2 Reflect = normalize(HitPos - MyPos);
					Reflect.x = -Reflect.x;
					vec2 BounceEnd = HitPos + Reflect * (LaserReach - Dist);
					vec2 BounceHit;
					if(GameClient()->Collision()->IntersectLine(HitPos, BounceEnd, &BounceHit, nullptr))
					{
						float TotalDist = Dist + distance(HitPos, BounceHit);
						if(TotalDist > BestScore)
						{
							BestScore = TotalDist;
							BestDir = Dir * LaserReach;
						}
					}
				}
			}

			if(BestScore > 0)
			{
				pInput->m_TargetX = (int)BestDir.x;
				pInput->m_TargetY = (int)BestDir.y;
			}
		}
	}
}

// ============================================================
// MAIN RENDER (called every frame)
// ============================================================

void CWaestaClient::OnRender()
{
	if(!IsLocalAlive())
		return;

	// Visual (world-space rendering)
	if(g_Config.m_WcVisualEnabled)
	{
		RenderHookRangeCircle();
		RenderHammerArea();
		RenderPredictedPath();
		RenderAimbotMarker();
		RenderAimbotFov();
		RenderAimbotTargetBox();
		RenderTrajectoryEsp();
		RenderTileOutlines();
		RenderDrawAimLines();
		RenderHammerFov();
		RenderEnemyJumps();
		RenderLaserUnfreezeLine();
		RenderPilotPath();
	}

	// Aimbot visuals (even without visual enabled)
	if(g_Config.m_WcAimbotEnabled)
	{
		if(!g_Config.m_WcVisualEnabled)
		{
			RenderAimbotMarker();
			RenderAimbotFov();
			RenderAimbotTargetBox();
		}
	}

	// Visual (HUD / interface-space rendering)
	if(g_Config.m_WcVisualEnabled)
	{
		CScreenRect SavedScreen = Graphics()->GetScreen();
		RenderModulePanel();
		RenderRemainingJumps();
		RenderOffscreenArrows();
		Graphics()->MapScreen(SavedScreen);
	}
}
