#ifndef GAME_CLIENT_COMPONENTS_TCLIENT_WAESTA_H
#define GAME_CLIENT_COMPONENTS_TCLIENT_WAESTA_H

#include <game/client/component.h>

struct CNetObj_PlayerInput;

class CWaestaClient : public CComponent
{
	// Aimbot
	int FindClosestPlayer(bool ForHook);
	vec2 GetAimTarget(int TargetId);
	bool IsInFov(vec2 TargetPos, float FovDegrees);
	bool IsInRange(vec2 TargetPos, float Range);

	// Visual
	void RenderModulePanel();
	void RenderRemainingJumps();
	void RenderOffscreenArrows();
	void RenderHookRangeCircle();
	void RenderHammerArea();
	void RenderPredictedPath();
	void RenderAimbotMarker();
	void RenderAimbotFov();
	void RenderTrajectoryEsp();
	void RenderTileOutlines();
	void RenderDrawAimLines();
	void RenderAimbotTargetBox();
	void RenderHammerFov();
	void RenderEnemyJumps();
	void RenderLaserUnfreezeLine();
	void RenderPilotPath();

	// Helpers
	vec2 PredictPosition(int ClientId, int Ticks);
	bool IsOnIce(vec2 Pos);
	bool WillHitFreeze(vec2 Pos, vec2 Vel, int Ticks);
	vec2 GetLocalCharPos();
	vec2 GetLocalCharVel();
	bool IsLocalAlive();
	int GetLocalClientId();

	// State
	int m_AimbotTargetId;
	int m_TripleFlyTargetId;
	bool m_HookWasAttached;
	int m_LastHookState;
	float m_FakeAimAngle;
	int m_MoonwalkTick;
	int64_t m_LastAntiAfkTime;
	bool m_KillOnFreezeSent;
	int m_AutoHammerTick;
	vec2 m_LastFlingVel;
	vec2 m_LaserUnfreezeTarget;
	bool m_LaserUnfreezeActive;

public:
	CWaestaClient();
	int Sizeof() const override { return sizeof(*this); }
	void OnInit() override;
	void OnConsoleInit() override;
	void OnRender() override;
	void OnNewSnapshot() override;

	void ProcessInput(CNetObj_PlayerInput *pInput);
};

#endif
