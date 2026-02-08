//========= Copyright © 1996-2001, Valve LLC, All rights reserved. ============
//
// Purpose: Implements binoculars.
//			
//			Primary attack button: zoom in.
//			Secondary attack button: zoom out.
//
// UNDONE: Black mask around view when zoomed in.
// UNDONE: New reticle & hud effects.
// UNDONE: Animated zoom effect?
// UNDONE: Remove sound related stuff ?
// UNDONE: Clean up the code.
// 
// Credits:
// Poki -original fixed code for Source 2013
// MazdoTheWolf -cleaned up code, reworked zooming, fixed some bugs
//
// $NoKeywords: $Missing Information
//=============================================================================

/*

NOTE:
mi_togglezoomplayerspeed ConVar is used to slow player speed when zoomed in.
You will need to define this ConVar in your mod to use this feature.
If you don't want this feature, remove the references to this ConVar as well
refence to hl2_normspeed.
To remove the white circle crosshair, go in hud_crosshair.cpp and in 
the Paint function, add this code:
if (pWeapon && FClassnameIs(pWeapon, "weapon_binoculars"))
return;

PS: for c++ experts, sorry, but this code might be horrible to look at
*/

#include "cbase.h"
#include "NPCEvent.h"
#include "basehlcombatweapon.h"
#include "basecombatcharacter.h"
#include "AI_BaseNPC.h"
#include "player.h"
#include "gamerules.h"				// For g_pGameRules
#include "entitylist.h"
#include "soundenvelope.h"
#include "in_buttons.h"
#include "engine/IEngineSound.h"


#define BINOCULARS_MAXSOURCES	50
#define BINOCULARS_CACHEFREQ	1.0
#define BINOCULARS_FAKEDIST		99999
#define BINOCULARS_ZOOM_RATE	0.25


#define WB_STATIC_CHANNEL	CHAN_VOICE
#define WB_SIGNAL_CHANNEL	CHAN_BODY

ConVar mi_binoculars_sounds( "mi_binoculars_sounds", "1", FCVAR_ARCHIVE, "Set to 0 to disable binoculars sounds." );
extern ConVar hl2_normspeed;
extern ConVar mi_togglezoomplayerspeed;

enum ZoomMode_t
{
	Zoom_Exit = 0,
	Zoom_In,
	Zoom_Out
};


//-----------------------------------------------------------------------------
// Discrete zoom levels for the scope.
//-----------------------------------------------------------------------------
static int g_nZoomFOV[] =
{
	0,	// No zoom
	40,	// 1x zoom
	30,	// 2x zoom
	20,	// 3x zoom
	10, // 4x zoom
	5	// 8x zoom
};


class CWeaponBinoculars : public CBaseHLCombatWeapon
{
public:
	DECLARE_CLASS(CWeaponBinoculars, CBaseHLCombatWeapon);

	DECLARE_SERVERCLASS();

	void Spawn(void);
	CWeaponBinoculars(void);
	~CWeaponBinoculars(void);
	void Precache(void);
	int CapabilitiesGet(void);
	bool Holster(CBaseCombatWeapon* pSwitchingTo = NULL);
	virtual void Drop(const Vector& vecVelocity);
	void ItemPostFrame(void);
	void Zoom(ZoomMode_t eMode);
	bool Deploy(void);

	void PrimaryAttack(void);
	void SecondaryAttack(void);

	CBaseEntity* LocateBestSound(void);
	float GetSoundDist(CBaseEntity* pSound, const Vector& vecLOS);

	void ZoomIn(void);
	void ZoomOut(void);
	void StopZoomEffects(void);

protected:

	CSoundPatch* m_pSoundStatic;
	CSoundPatch* m_pSoundSignal;

	float m_fNextZoom;
	int m_nZoomLevel;

	static const char* pStaticSounds[];
	static const char* pSignalSounds[];

	float m_NextCacheTime;
	EHANDLE	m_hSources[BINOCULARS_MAXSOURCES];

	color32 lightYellow;

	DECLARE_DATADESC();

	DECLARE_ACTTABLE();
};

IMPLEMENT_SERVERCLASS_ST(CWeaponBinoculars, DT_WeaponBinoculars)
END_SEND_TABLE()

LINK_ENTITY_TO_CLASS(weapon_binoculars, CWeaponBinoculars);
PRECACHE_WEAPON_REGISTER(weapon_binoculars);

BEGIN_DATADESC(CWeaponBinoculars)

DEFINE_FIELD(m_NextCacheTime, FIELD_TIME),
DEFINE_SOUNDPATCH(m_pSoundSignal),
DEFINE_SOUNDPATCH(m_pSoundStatic),
DEFINE_FIELD(m_fNextZoom, FIELD_FLOAT),
DEFINE_FIELD(m_nZoomLevel, FIELD_INTEGER),
DEFINE_ARRAY(m_hSources, FIELD_EHANDLE, BINOCULARS_MAXSOURCES),
DEFINE_FIELD(lightYellow, FIELD_COLOR32),

END_DATADESC()

acttable_t CWeaponBinoculars::m_acttable[] =
{
	{ ACT_RANGE_ATTACK1, ACT_RANGE_ATTACK_SLAM, true },
	{ ACT_HL2MP_IDLE,					ACT_HL2MP_IDLE_SLAM,					false },
	{ ACT_HL2MP_RUN,					ACT_HL2MP_RUN_SLAM,					false },
	{ ACT_HL2MP_IDLE_CROUCH,			ACT_HL2MP_IDLE_CROUCH_SLAM,			false },
	{ ACT_HL2MP_WALK_CROUCH,			ACT_HL2MP_WALK_CROUCH_SLAM,			false },
	{ ACT_HL2MP_GESTURE_RANGE_ATTACK,	ACT_HL2MP_GESTURE_RANGE_ATTACK_SLAM,	false },
	{ ACT_HL2MP_GESTURE_RELOAD,			ACT_HL2MP_GESTURE_RELOAD_SLAM,		false },
	{ ACT_HL2MP_JUMP,					ACT_HL2MP_JUMP_SLAM,					false },
};

IMPLEMENT_ACTTABLE(CWeaponBinoculars);


//---------------------------------------------------------
//---------------------------------------------------------
void CWeaponBinoculars::Spawn(void)
{
	BaseClass::Spawn();

	int i;

	for (i = 0; i < BINOCULARS_MAXSOURCES; i++)
	{
		m_hSources[i] = NULL;
	}
}

//-----------------------------------------------------------------------------
// Binocular radio sounds
//-----------------------------------------------------------------------------
const char* CWeaponBinoculars::pStaticSounds[] =
{
	// These sounds are played constantly whilst the binoculars are
	// in use.
	"Weapon_Binoculars.Buzz",
};

//---------------------------------------------------------
//---------------------------------------------------------
const char* CWeaponBinoculars::pSignalSounds[] =
{
	// These sounds play when the binoculars are nearly locked onto a signal
	"Weapon_Binoculars.Signal",
};

//-----------------------------------------------------------------------------
//-----------------------------------------------------------------------------
bool CWeaponBinoculars::Deploy()
{
	// Ensure that we cache sounds as soon as the binoculars zoom in.
	m_NextCacheTime = gpGlobals->curtime;

	CSoundEnvelopeController& controller = CSoundEnvelopeController::GetController();

	// Create our sounds the first time we're used
	if (!m_pSoundStatic || !m_pSoundSignal)
	{
		CPASAttenuationFilter filter(this, ATTN_NONE);
		m_pSoundStatic = controller.SoundCreate(filter, entindex(), WB_STATIC_CHANNEL, pStaticSounds[0], ATTN_NONE);
		m_pSoundSignal = controller.SoundCreate(filter, entindex(), WB_SIGNAL_CHANNEL, pSignalSounds[0], ATTN_NONE);
	}

	controller.CommandClear(m_pSoundStatic);
	controller.CommandClear(m_pSoundSignal);

	if (mi_binoculars_sounds.GetBool())
	{
		controller.Play(m_pSoundStatic, 0.0, 100);
		controller.Play(m_pSoundSignal, 0.0, 100);
	}

	return BaseClass::Deploy();
}

//-----------------------------------------------------------------------------
// Purpose: Constructor.
//-----------------------------------------------------------------------------
CWeaponBinoculars::CWeaponBinoculars(void)
{
	m_fNextZoom = gpGlobals->curtime;
	m_nZoomLevel = 0;
	m_pSoundStatic = NULL;
	m_pSoundSignal = NULL;
	lightYellow = { 200, 180, 50, 14 };
	m_bAltFiresUnderwater = true;
}

//-----------------------------------------------------------------------------
// Purpose: Destructor - Free the sound resources we allocate in Spawn()
//-----------------------------------------------------------------------------
CWeaponBinoculars::~CWeaponBinoculars(void)
{
	CSoundEnvelopeController& controller = CSoundEnvelopeController::GetController();
	controller.SoundDestroy(m_pSoundStatic);
	controller.SoundDestroy(m_pSoundSignal);
}

//-----------------------------------------------------------------------------
// Purpose: 
// Output : int
//-----------------------------------------------------------------------------
int CWeaponBinoculars::CapabilitiesGet(void)
{
	return 0;
}

//-----------------------------------------------------------------------------
// Purpose: Turns off the zoom when the binoculars are holstered.
//-----------------------------------------------------------------------------
bool CWeaponBinoculars::Holster(CBaseCombatWeapon* pSwitchingTo)
{
	StopZoomEffects();

	return BaseClass::Holster(pSwitchingTo);
}

//-----------------------------------------------------------------------------
// Purpose: Sound ?
//-----------------------------------------------------------------------------
float CWeaponBinoculars::GetSoundDist(CBaseEntity* pSound, const Vector& vecLOS)
{
	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());
	if (!pPlayer)
		return 0.0f;

	Vector	vecDirToSound;
	float	flDot;
	float	flDist;

	vecDirToSound = pSound->GetAbsOrigin() - pPlayer->GetAbsOrigin();
	VectorNormalize(vecDirToSound);

	flDot = DotProduct(vecDirToSound, vecLOS);

	flDist = (pSound->GetAbsOrigin() - pPlayer->GetAbsOrigin()).Length();

	return flDist * (1.0 - flDot);
}

//-----------------------------------------------------------------------------
// Purpose: Sound ?
//-----------------------------------------------------------------------------
CBaseEntity* CWeaponBinoculars::LocateBestSound(void)
{
	// go through the sound list and find the sound the player is probably trying to listen to.
	EHANDLE* pIterate;
	CBaseEntity* pBestSound = NULL;
	float		flBestSoundDist;
	float		flTestDist;
	Vector		vecLOS;

	flBestSoundDist = BINOCULARS_FAKEDIST;
	pIterate = m_hSources;

	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());
	if (!pPlayer)
		return NULL;

	pPlayer->EyeVectors(&vecLOS);

	while (*pIterate)
	{
		flTestDist = GetSoundDist(*pIterate, vecLOS);

		if (flTestDist < flBestSoundDist)
		{
			flBestSoundDist = flTestDist;
			pBestSound = *pIterate;
		}

		pIterate++;
	}

	return pBestSound;
}

//-----------------------------------------------------------------------------
// Purpose: Overloaded to handle the zoom functionality.
//-----------------------------------------------------------------------------
void CWeaponBinoculars::ItemPostFrame(void)
{
	CBaseEntity* pSound;

	pSound = LocateBestSound();

	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());
	if (pPlayer == NULL)
	{
		return;
	}

	float flStaticVolume;
	float flSignalVolume;
	float flDot;

	if (m_nZoomLevel != 0)
	{
		Vector vecToSound;
		Vector vecFacing;

		pPlayer->EyeVectors(&vecFacing);

		if (pSound)
		{
			// Trying to tune a sound in.
			vecToSound = pSound->GetLocalOrigin() - pPlayer->GetLocalOrigin();
			VectorNormalize(vecToSound);

			flDot = DotProduct(vecToSound, vecFacing);

			// static volume gets louder the farther you are from sound
			// signal volume gets louder as you near sound.
			flStaticVolume = (1.0 - flDot) * 2.0;

			// signal volume gets louder as you near, quieter as you get VERY near.
			if (flDot < 0.90 || flDot > 0.9995)
			{
				flSignalVolume = 0.1;
			}
			else
			{
				//flSignalVolume = (flDot - 0.6) * 2;
				flSignalVolume = flDot;
			}
		}
		else
		{
			// No sound. Static.
			flSignalVolume = 0.0;
			flStaticVolume = 1.0;
		}

#if 0
		Msg("Dot:%f - Static:%f - Signal:%f\n", flDot, flStaticVolume, flSignalVolume);
#endif
	}
	else
	{
		flStaticVolume = flSignalVolume = 0.0;
	}

	CSoundEnvelopeController& controller = CSoundEnvelopeController::GetController();
	controller.SoundChangeVolume(m_pSoundStatic, flStaticVolume, 0.1);
	controller.SoundChangeVolume(m_pSoundSignal, flSignalVolume, 0.1);

	if (pPlayer->m_nButtons & IN_ATTACK)
	{
		if (m_fNextZoom <= gpGlobals->curtime)
		{
			PrimaryAttack();
			pPlayer->m_nButtons &= ~IN_ATTACK;
		}
	}

	BaseClass::ItemPostFrame();
}

//-----------------------------------------------------------------------------
// Purpose: Set to zoom in.
//-----------------------------------------------------------------------------
void CWeaponBinoculars::PrimaryAttack(void)
{
	m_flNextPrimaryAttack = gpGlobals->curtime + BINOCULARS_ZOOM_RATE;
	Zoom(Zoom_In);
}

//-----------------------------------------------------------------------------
// Purpose: Set to zoom out.
//-----------------------------------------------------------------------------
void CWeaponBinoculars::SecondaryAttack(void)
{
	m_flNextSecondaryAttack = gpGlobals->curtime + BINOCULARS_ZOOM_RATE;
	Zoom(Zoom_Out);
}


//-----------------------------------------------------------------------------
// Purpose: Precache
//-----------------------------------------------------------------------------
void CWeaponBinoculars::Precache(void)
{
	BaseClass::Precache();
	PrecacheScriptSound("Weapon_Binoculars.Special1");
	PrecacheScriptSound("Weapon_Binoculars.Special2");
	PrecacheScriptSound("Weapon_Binoculars.Reload");
	PrecacheScriptSound("Weapon_Binoculars.Signal");
	PrecacheScriptSound("Weapon_Binoculars.Buzz");
}

//-----------------------------------------------------------------------------
// Purpose: Zooms in using the sniper rifle scope.
//-----------------------------------------------------------------------------
void CWeaponBinoculars::Zoom(ZoomMode_t eMode)
{
	switch (eMode)
	{

		case Zoom_Exit:
		{
			StopZoomEffects();
			break;
		}

		case Zoom_In:
		{
			ZoomIn();

			m_fNextZoom = gpGlobals->curtime + BINOCULARS_ZOOM_RATE;
			break;
		}

		case Zoom_Out:
		{
			ZoomOut();

			m_fNextZoom = gpGlobals->curtime + BINOCULARS_ZOOM_RATE;
			break;
		}

		default:
		{
			break;
		}
	}
}

//-----------------------------------------------------------------------------
// Purpose: Stop Binoculars effects when dropped
//-----------------------------------------------------------------------------
void CWeaponBinoculars::Drop(const Vector& vecVelocity)
{
	StopZoomEffects();

	BaseClass::Drop(vecVelocity);
}

//-----------------------------------------------------------------------------
// Purpose: Zooming In
//-----------------------------------------------------------------------------
void CWeaponBinoculars::ZoomIn(void)
{
	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());
	
	if ((m_nZoomLevel + 1) < (sizeof(g_nZoomFOV) / sizeof(g_nZoomFOV[0])))
	{
		m_nZoomLevel++;
		WeaponSound(SPECIAL1);
		pPlayer->SetFOV(this, g_nZoomFOV[m_nZoomLevel], 0.1f);

		if (g_nZoomFOV[m_nZoomLevel] != 0)
		{
			pPlayer->ShowViewModel(false);
			UTIL_ScreenFade(pPlayer, lightYellow, 0.2f, 0, (FFADE_OUT | FFADE_PURGE | FFADE_STAYOUT));
			pPlayer->SetMaxSpeed(mi_togglezoomplayerspeed.GetFloat());
			pPlayer->ShowCrosshair(false);
		}
	}
	else
	{
		// Can't zoom in any further; play a special sound.
		WeaponSound(RELOAD);
	}
}

//-----------------------------------------------------------------------------
// Purpose: Zooming Out
//-----------------------------------------------------------------------------
void CWeaponBinoculars::ZoomOut(void)
{
	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());

	if (m_nZoomLevel > 0)
	{
		m_nZoomLevel--;
		WeaponSound(SPECIAL2);
		pPlayer->SetFOV(this, g_nZoomFOV[m_nZoomLevel], 0.1f);

		if (g_nZoomFOV[m_nZoomLevel] == 0)
		{
			pPlayer->ShowViewModel(true);
			pPlayer->ShowCrosshair(true);
			UTIL_ScreenFade(pPlayer, lightYellow, 0.2f, 0, (FFADE_IN | FFADE_PURGE));
			pPlayer->SetMaxSpeed(hl2_normspeed.GetFloat());
		}
	}
}

//-----------------------------------------------------------------------------
// Purpose: Stop Binoculars effects
//-----------------------------------------------------------------------------
void CWeaponBinoculars::StopZoomEffects(void)
{
	CBasePlayer* pPlayer = ToBasePlayer(GetOwner());

	if (m_nZoomLevel != 0)
	{
		pPlayer->ShowViewModel(true);
		pPlayer->ShowCrosshair(true);
		WeaponSound(SPECIAL2);
		UTIL_ScreenFade(pPlayer, lightYellow, 0.2f, 0, (FFADE_IN | FFADE_PURGE));
		pPlayer->SetMaxSpeed(hl2_normspeed.GetFloat());
		pPlayer->SetFOV(this, 0);
		m_nZoomLevel = 0;
	}

	CSoundEnvelopeController& controller = CSoundEnvelopeController::GetController();

	controller.SoundDestroy(m_pSoundStatic);
	controller.SoundDestroy(m_pSoundSignal);
	m_pSoundStatic = NULL;
	m_pSoundSignal = NULL;
}