#include <base/math.h>
#include <engine/graphics.h>
#include <engine/shared/config.h>
#include <engine/shared/localization.h>
#include <engine/textrender.h>

#include <game/client/components/menus.h>
#include <game/client/gameclient.h>
#include <game/client/ui.h>
#include <game/client/ui_scrollregion.h>
#include <game/localization.h>

enum
{
	WAESTA_TAB_AIMBOT = 0,
	WAESTA_TAB_MOVEMENT,
	WAESTA_TAB_FLIGHT,
	WAESTA_TAB_VISUAL,
	NUMBER_OF_WAESTA_TABS
};

static const float WcFontSize = 14.0f;
static const float WcLineSize = 20.0f;
static const float WcHeadlineFontSize = 20.0f;
static const float WcHeadlineHeight = 20.0f;
static const float WcMargin = 10.0f;
static const float WcMarginSmall = 5.0f;
static const float WcMarginBetweenSections = 30.0f;

void CMenus::RenderSettingsWaesta(CUIRect MainView)
{
	RenderSettingsWaestaAimbot(MainView);
}

void CMenus::RenderSettingsWaestaAimbot(CUIRect MainView)
{
	CUIRect Column, Button, Label;

	static CScrollRegion s_ScrollRegion;
	CScrollRegionParams ScrollParams;
	ScrollParams.m_ScrollUnit = 60.0f;
	s_ScrollRegion.Begin(&MainView, &ScrollParams);

	MainView.VSplitRight(5.0f, &MainView, nullptr);
	MainView.VSplitLeft(5.0f, nullptr, &MainView);

	Column = MainView;

	// Aimbot Master
	Column.HSplitTop(WcMargin, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Aimbot", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotEnabled, "Aimbot Aktif", &g_Config.m_WcAimbotEnabled, &Column, WcLineSize);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotHook, "Hook Aimbot", &g_Config.m_WcAimbotHook, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotWeapon, "Weapon Aimbot", &g_Config.m_WcAimbotWeapon, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotHidden, "Gizli Aim (imleciniz degismez)", &g_Config.m_WcAimbotHidden, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotMarker, "Hedef Isaretleyici", &g_Config.m_WcAimbotMarker, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotAutoShoot, "Otomatik Ates", &g_Config.m_WcAimbotAutoShoot, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotAutoHook, "Otomatik Hook", &g_Config.m_WcAimbotAutoHook, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotIgnoreFriends, "Arkadaslari Yoksay", &g_Config.m_WcAimbotIgnoreFriends, &Column, WcLineSize);

	Column.HSplitTop(WcMarginSmall, nullptr, &Column);
	Column.HSplitTop(WcLineSize, &Button, &Column);
	Ui()->DoScrollbarOption(&g_Config.m_WcAimbotMode, &g_Config.m_WcAimbotMode, &Button, "Aimbot Mod (0=yakin 1=dusukHP 2=tahmin)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");

	// Auto Hammer (from Aleria)
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Otomatik Cekic", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoHammer, "Auto Hammer", &g_Config.m_WcAutoHammer, &Column, WcLineSize);
	if(g_Config.m_WcAutoHammer)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAutoHammerDelay, &g_Config.m_WcAutoHammerDelay, &Button, "Gecikme (tick)", 1, 50, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAutoHammerMode, &g_Config.m_WcAutoHammerMode, &Button, "Mod (0=yakin 1=donmus-once)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");

		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoHammerFrozen, "Sadece Donmus Oyuncular", &g_Config.m_WcAutoHammerFrozen, &Column, WcLineSize);
	}

	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	// Aimbot Visual
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Aimbot Gorsel", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotDrawFov, "FOV Cizgileri Goster", &g_Config.m_WcAimbotDrawFov, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAimbotTargetBox, "Hedef Kutusu", &g_Config.m_WcAimbotTargetBox, &Column, WcLineSize);

	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	Column.HSplitTop(WcLineSize, &Button, &Column);
	Ui()->DoScrollbarOption(&g_Config.m_WcAimbotFov, &g_Config.m_WcAimbotFov, &Button, "FOV (Gorus Acisi)", 1, 360, &CUi::ms_LinearScrollbarScale, 0, "\xc2\xb0");

	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	Column.HSplitTop(WcLineSize, &Button, &Column);
	Ui()->DoScrollbarOption(&g_Config.m_WcAimbotRange, &g_Config.m_WcAimbotRange, &Button, "Menzil", 100, 10000, &CUi::ms_LinearScrollbarScale, 0, "");

	s_ScrollRegion.End();
}

void CMenus::RenderSettingsWaestaMovement(CUIRect MainView)
{
	CUIRect Column, Button, Label;

	static CScrollRegion s_ScrollRegion;
	CScrollRegionParams ScrollParams;
	ScrollParams.m_ScrollUnit = 60.0f;
	s_ScrollRegion.Begin(&MainView, &ScrollParams);

	MainView.VSplitRight(5.0f, &MainView, nullptr);
	MainView.VSplitLeft(5.0f, nullptr, &MainView);

	Column = MainView;

	// Movement Master
	Column.HSplitTop(WcMargin, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Hareket", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcMovementEnabled, "Hareket Yardimcilari Aktif", &g_Config.m_WcMovementEnabled, &Column, WcLineSize);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoJump, "Otomatik Ziplama", &g_Config.m_WcAutoJump, &Column, WcLineSize);
	if(g_Config.m_WcAutoJump)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAutoJumpMode, &g_Config.m_WcAutoJumpMode, &Button, "Mod (0=basit 1=noVel 2=velCheck)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");
	}
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoHook, "Otomatik Hook", &g_Config.m_WcAutoHook, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcMoonwalk, "Moonwalk", &g_Config.m_WcMoonwalk, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoFire, "Otomatik Ates (Auto Fire)", &g_Config.m_WcAutoFire, &Column, WcLineSize);

	// Ice Avoid Section
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Buz Koruma", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcIceAvoid, "Buzdan Kacinma", &g_Config.m_WcIceAvoid, &Column, WcLineSize);

	if(g_Config.m_WcIceAvoid)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcIceAvoidLookahead, &g_Config.m_WcIceAvoidLookahead, &Button, "Ileriye Bakma (tick)", 1, 50, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcIceAvoidMargin, &g_Config.m_WcIceAvoidMargin, &Button, "Mesafe (px)", 0, 20, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	// Protection Section
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Koruma", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcThrowProtect, "Atilma Korumasi", &g_Config.m_WcThrowProtect, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookHang, "Hook Asma", &g_Config.m_WcHookHang, &Column, WcLineSize);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookEscape, "Hook Kacis", &g_Config.m_WcHookEscape, &Column, WcLineSize);
	if(g_Config.m_WcHookEscape)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcHookEscapeLookahead, &g_Config.m_WcHookEscapeLookahead, &Button, "Kacis Ileriye Bakma (tick)", 1, 20, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcJumpRecover, "Ziplama Kurtarma", &g_Config.m_WcJumpRecover, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcFastStop, "Hizli Durma", &g_Config.m_WcFastStop, &Column, WcLineSize);
	if(g_Config.m_WcFastStop)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcFastStopMode, &g_Config.m_WcFastStopMode, &Button, "Mod (0=yon 1=yon+hook)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAutoRehook, "Otomatik Yeniden Hook", &g_Config.m_WcAutoRehook, &Column, WcLineSize);
	if(g_Config.m_WcAutoRehook)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAutoRehookMode, &g_Config.m_WcAutoRehookMode, &Button, "Mod (0=ayni-yon 1=en-iyi-yuzey)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcKillOnFreeze, "Freeze'de /kill", &g_Config.m_WcKillOnFreeze, &Column, WcLineSize);

	// New Aleria features
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAntiFling, "Anti Fling", &g_Config.m_WcAntiFling, &Column, WcLineSize);
	if(g_Config.m_WcAntiFling)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAntiFlingMode, &g_Config.m_WcAntiFlingMode, &Button, "Mod (0=durdur 1=ters)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcJumpSave, "Jump Save (Ziplama Koruma)", &g_Config.m_WcJumpSave, &Column, WcLineSize);
	if(g_Config.m_WcJumpSave)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcJumpSaveMode, &g_Config.m_WcJumpSaveMode, &Button, "Mod (0=freeze 1=death 2=ikisi)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcJumpSaveTicks, &g_Config.m_WcJumpSaveTicks, &Button, "Ileriye Bakma (tick)", 1, 50, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookAvoid, "Hook Avoid (hook tehlike engelle)", &g_Config.m_WcHookAvoid, &Column, WcLineSize);
	if(g_Config.m_WcHookAvoid)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcHookAvoidTicks, &g_Config.m_WcHookAvoidTicks, &Button, "Ileriye Bakma (tick)", 1, 30, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcHookAvoidMode, &g_Config.m_WcHookAvoidMode, &Button, "Mod (0=iptal 1=yonlendir)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAvoidFreeze, "Freeze Kacinma (gelismis)", &g_Config.m_WcAvoidFreeze, &Column, WcLineSize);
	if(g_Config.m_WcAvoidFreeze)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAvoidFreezeTicks, &g_Config.m_WcAvoidFreezeTicks, &Button, "Ileriye Bakma (tick)", 1, 50, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAvoidMode, &g_Config.m_WcAvoidMode, &Button, "Mod (0=ters 1=zipla 2=hook)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAvoidGreedy, "Greedy Avoid (agresif kacinma)", &g_Config.m_WcAvoidGreedy, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAvoidReleaseHook, "Kacinirken Hook Birak", &g_Config.m_WcAvoidReleaseHook, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAvoidUseHook, "Kacinma Hook Kullan", &g_Config.m_WcAvoidUseHook, &Column, WcLineSize);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcAntiAfk, "Anti AFK", &g_Config.m_WcAntiAfk, &Column, WcLineSize);
	if(g_Config.m_WcAntiAfk)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcAntiAfkSeconds, &g_Config.m_WcAntiAfkSeconds, &Button, "Anti AFK Aralik (sn)", 5, 120, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	// Fake Aim / Ghost Move Section
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Gizli Ozellikler", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcFakeAim, "Fake Aim", &g_Config.m_WcFakeAim, &Column, WcLineSize);
	if(g_Config.m_WcFakeAim)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcFakeAimMode, &g_Config.m_WcFakeAimMode, &Button, "Mod (0=spin 1=random 2=ters 3=yakin 4=sabit)", 0, 4, &CUi::ms_LinearScrollbarScale, 0, "");

		if(g_Config.m_WcFakeAimMode == 0) // Spinbot speed
		{
			Column.HSplitTop(WcMarginSmall, nullptr, &Column);
			Column.HSplitTop(WcLineSize, &Button, &Column);
			Ui()->DoScrollbarOption(&g_Config.m_WcFakeAimSpeed, &g_Config.m_WcFakeAimSpeed, &Button, "Spinbot Hizi", 1, 100, &CUi::ms_LinearScrollbarScale, 0, "");
		}
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcGhostMove, "Ghost Move", &g_Config.m_WcGhostMove, &Column, WcLineSize);
	if(g_Config.m_WcGhostMove)
	{
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcGhostMoveDirection, "Yon Gizle", &g_Config.m_WcGhostMoveDirection, &Column, WcLineSize);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcGhostMoveHook, "Hook Gizle", &g_Config.m_WcGhostMoveHook, &Column, WcLineSize);
		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcGhostMoveJump, "Ziplama Gizle", &g_Config.m_WcGhostMoveJump, &Column, WcLineSize);
	}

	// Balance Section
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Denge", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcBalance, "Kenar Dengesi", &g_Config.m_WcBalance, &Column, WcLineSize);
	if(g_Config.m_WcBalance)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcBalanceTolerance, &g_Config.m_WcBalanceTolerance, &Button, "Tolerans (px)", 0, 20, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcBalanceDistance, &g_Config.m_WcBalanceDistance, &Button, "Mesafe", 50, 1000, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcBalanceMode, &g_Config.m_WcBalanceMode, &Button, "Mod (0=yon 1=hook 2=ikisi)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcBalanceOffset, &g_Config.m_WcBalanceOffset, &Button, "Offset", -10, 10, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	s_ScrollRegion.End();
}

void CMenus::RenderSettingsWaestaFlight(CUIRect MainView)
{
	CUIRect Column, Button, Label;

	static CScrollRegion s_ScrollRegion;
	CScrollRegionParams ScrollParams;
	ScrollParams.m_ScrollUnit = 60.0f;
	s_ScrollRegion.Begin(&MainView, &ScrollParams);

	MainView.VSplitRight(5.0f, &MainView, nullptr);
	MainView.VSplitLeft(5.0f, nullptr, &MainView);

	Column = MainView;

	// Flight Master
	Column.HSplitTop(WcMargin, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Ucus", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcFlightEnabled, "Ucus Yardimcilari Aktif", &g_Config.m_WcFlightEnabled, &Column, WcLineSize);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	// Pilot
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcPilot, "Pilot (imlecinize ucun)", &g_Config.m_WcPilot, &Column, WcLineSize);
	if(g_Config.m_WcPilot)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcPilotPlanTicks, &g_Config.m_WcPilotPlanTicks, &Button, "Plan (tick)", 5, 100, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcPilotMode, &g_Config.m_WcPilotMode, &Button, "Mod (0=basit 1=yumusak 2=agresif)", 0, 2, &CUi::ms_LinearScrollbarScale, 0, "");

		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcPilotRender, "Pilot Yolu Goster", &g_Config.m_WcPilotRender, &Column, WcLineSize);
	}

	Column.HSplitTop(WcMarginSmall, nullptr, &Column);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookRide, "Hook Ride", &g_Config.m_WcHookRide, &Column, WcLineSize);
	if(g_Config.m_WcHookRide)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcHookRideMode, &g_Config.m_WcHookRideMode, &Button, "Mod (0=yukari 1=yonlu)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcFlyRide, "Fly Ride", &g_Config.m_WcFlyRide, &Column, WcLineSize);
	if(g_Config.m_WcFlyRide)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcFlyRideMode, &g_Config.m_WcFlyRideMode, &Button, "Mod (0=yakin 1=imleciniz)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	// Triple Fly
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Triple Fly", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcTripleFly, "Triple Fly", &g_Config.m_WcTripleFly, &Column, WcLineSize);
	if(g_Config.m_WcTripleFly)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcTripleFlyStart, &g_Config.m_WcTripleFlyStart, &Button, "Baslangic Mesafesi", 100, 800, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcTripleFlyRelease, &g_Config.m_WcTripleFlyRelease, &Button, "Birakma Mesafesi", 50, 400, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcTripleFlyMode, &g_Config.m_WcTripleFlyMode, &Button, "Mod (0=oto 1=manuel)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcTripleFlyTarget, &g_Config.m_WcTripleFlyTarget, &Button, "Hedef (-1=oto 0-63=ID)", -1, 63, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	// Hook Hover (from Aleria)
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Hook Hover", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookHover, "Hook Hover (havada asil kal)", &g_Config.m_WcHookHover, &Column, WcLineSize);
	if(g_Config.m_WcHookHover)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcHookHoverMode, &g_Config.m_WcHookHoverMode, &Button, "Mod (0=tavan 1=en yakin)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	// Laser Unfreeze (from Aleria)
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Laser Unfreeze", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcLaserUnfreeze, "Laser Unfreeze (donmusu coz)", &g_Config.m_WcLaserUnfreeze, &Column, WcLineSize);
	if(g_Config.m_WcLaserUnfreeze)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserUnfreezeAngles, &g_Config.m_WcLaserUnfreezeAngles, &Button, "Arama Acilari", 4, 64, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserUnfreezeFov, &g_Config.m_WcLaserUnfreezeFov, &Button, "FOV", 10, 360, &CUi::ms_LinearScrollbarScale, 0, "\xc2\xb0");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserUnfreezeMode, &g_Config.m_WcLaserUnfreezeMode, &Button, "Mod (0=yakin 1=en-donmus)", 0, 1, &CUi::ms_LinearScrollbarScale, 0, "");

		DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcLaserUnfreezeRender, "Hedef Cizgisi Goster", &g_Config.m_WcLaserUnfreezeRender, &Column, WcLineSize);
	}

	// Laser Solve
	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Laser Solve", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcLaserSolve, "Laser Cozucu", &g_Config.m_WcLaserSolve, &Column, WcLineSize);
	if(g_Config.m_WcLaserSolve)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserSolveAngle, &g_Config.m_WcLaserSolveAngle, &Button, "Arama Acisi", 1, 180, &CUi::ms_LinearScrollbarScale, 0, "\xc2\xb0");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserSolveDirections, &g_Config.m_WcLaserSolveDirections, &Button, "Yon Sayisi", 4, 64, &CUi::ms_LinearScrollbarScale, 0, "");

		Column.HSplitTop(WcMarginSmall, nullptr, &Column);
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcLaserSolveSimTicks, &g_Config.m_WcLaserSolveSimTicks, &Button, "Simulasyon (tick)", 5, 50, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	s_ScrollRegion.End();
}

void CMenus::RenderSettingsWaestaVisual(CUIRect MainView)
{
	CUIRect Column, Button, Label;

	static CScrollRegion s_ScrollRegion;
	CScrollRegionParams ScrollParams;
	ScrollParams.m_ScrollUnit = 60.0f;
	s_ScrollRegion.Begin(&MainView, &ScrollParams);

	MainView.VSplitRight(5.0f, &MainView, nullptr);
	MainView.VSplitLeft(5.0f, nullptr, &MainView);

	Column = MainView;

	// Visual Master
	Column.HSplitTop(WcMargin, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Gorsel", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcVisualEnabled, "Gorsel Yardimcilari Aktif", &g_Config.m_WcVisualEnabled, &Column, WcLineSize);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcModulePanel, "Modul Paneli (HUD)", &g_Config.m_WcModulePanel, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcRemainingJumps, "Kalan Ziplama Sayisi", &g_Config.m_WcRemainingJumps, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcOffscreenArrows, "Ekran Disi Oyuncu Oklari", &g_Config.m_WcOffscreenArrows, &Column, WcLineSize);

	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Menzil Gostericileri", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHookRangeCircle, "Hook Menzil Cemberi", &g_Config.m_WcHookRangeCircle, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHammerArea, "Hammer Vurus Alani", &g_Config.m_WcHammerArea, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcHammerFov, "Hammer FOV Goster", &g_Config.m_WcHammerFov, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcDrawAimLines, "Silah Nishan Cizgisi", &g_Config.m_WcDrawAimLines, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcEnemyJumps, "Dusman Ziplama Sayisi", &g_Config.m_WcEnemyJumps, &Column, WcLineSize);

	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Tahmin & ESP", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcPredictedPath, "Tahmin Edilen Yol", &g_Config.m_WcPredictedPath, &Column, WcLineSize);
	if(g_Config.m_WcPredictedPath)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcPredictedPathTicks, &g_Config.m_WcPredictedPathTicks, &Button, "Tahmin (tick)", 5, 100, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcTrajectoryEsp, "Trajectory ESP (tum oyuncular)", &g_Config.m_WcTrajectoryEsp, &Column, WcLineSize);
	if(g_Config.m_WcTrajectoryEsp)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcTrajectoryEspTicks, &g_Config.m_WcTrajectoryEspTicks, &Button, "ESP Tahmin (tick)", 5, 50, &CUi::ms_LinearScrollbarScale, 0, "");
	}

	Column.HSplitTop(WcMarginBetweenSections, nullptr, &Column);
	Column.HSplitTop(WcHeadlineHeight, &Label, &Column);
	Ui()->DoLabel(&Label, "Harita & Efektler", WcHeadlineFontSize, TEXTALIGN_ML);
	Column.HSplitTop(WcMarginSmall, nullptr, &Column);

	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcTileOutlines, "Tile Outlines (Freeze/Death)", &g_Config.m_WcTileOutlines, &Column, WcLineSize);
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcRainbowTee, "Rainbow Tee", &g_Config.m_WcRainbowTee, &Column, WcLineSize);
	if(g_Config.m_WcRainbowTee)
	{
		Column.HSplitTop(WcLineSize, &Button, &Column);
		Ui()->DoScrollbarOption(&g_Config.m_WcRainbowSpeed, &g_Config.m_WcRainbowSpeed, &Button, "Rainbow Hizi", 1, 50, &CUi::ms_LinearScrollbarScale, 0, "");
	}
	DoButton_CheckBoxAutoVMarginAndSet(&g_Config.m_WcTrail, "Trail (iz)", &g_Config.m_WcTrail, &Column, WcLineSize);

	s_ScrollRegion.End();
}
