//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: The various ammo types for Missing Information
// 
// NOTE: Removed stuff about g_pGameRules->ItemShouldRespawn
// TODO: Add custom ammo crate
//
//=============================================================================//

#include "cbase.h"
#include "player.h"
#include "gamerules.h"
#include "items.h"
#include "items_mi.h"
#include "ammodef.h"
#include "eventlist.h"
#include "npcevent.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

// ???
extern int ITEM_GiveAmmo(CBasePlayer* pPlayer, float flCount, const char* pszAmmoName, bool bSuppressSound = false);

// ========================================================================
//	>> MI_BoxSRounds
// ========================================================================
class CItem_MI_BoxSRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_BoxSRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/boxssrounds_old.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/boxssrounds_old.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_SMALLROUND, "SmallRound"))
		{
			UTIL_Remove(this);
			return true; // Player took the ammo.
		}
		return false; // Player didn't take the ammo yet.
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_smg2, CItem_MI_BoxSRounds);

// ========================================================================
//	>> MI_LargeBoxSRounds
// ========================================================================
class CItem_MI_LargeBoxSRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_LargeBoxSRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/largeboxsrounds.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/largeboxsrounds.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_SMALLROUND_LARGE, "SmallRound"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_smg2_large, CItem_MI_LargeBoxSRounds);

// ========================================================================
//	>> MI_BoxMRounds
// ========================================================================
class CItem_MI_BoxMRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_BoxMRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/boxmrounds_old.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/boxmrounds_old.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_MEDIUMROUND, "MediumRound"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_oicw, CItem_MI_BoxMRounds);

// ========================================================================
//	>> MI_LargeBoxMRounds
// ========================================================================
class CItem_MI_LargeBoxMRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_LargeBoxMRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/largeboxmrounds.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/largeboxmrounds.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_MEDIUMROUND_LARGE, "MediumRound"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_oicw_large, CItem_MI_LargeBoxMRounds);

// ========================================================================
//	>> MI_BoxLRounds
// ========================================================================
class CItem_MI_BoxLRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_BoxLRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/boxbrounds.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/boxbrounds.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_LARGEROUND, "LargeRound"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_hmg1, CItem_MI_BoxLRounds);

// ========================================================================
//	>> MI_LargeBoxLRounds
// ========================================================================
class CItem_MI_LargeBoxLRounds : public CItem
{
public:
	DECLARE_CLASS(CItem_MI_LargeBoxLRounds, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/largeboxbrounds.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/largeboxbrounds.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_LARGEROUND_LARGE, "LargeRound"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_hmg1_large, CItem_MI_LargeBoxLRounds);

// ========================================================================
//	>> OICW_Grenade
// ========================================================================
class CItem_OICW_Grenade : public CItem
{
public:
	DECLARE_CLASS(CItem_OICW_Grenade, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/OICW_Grenade.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/OICW_Grenade.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_OICW_GRENADE, "OICW_Grenade"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_oicw_grenade, CItem_OICW_Grenade);

// ========================================================================
//	>> GaussEnergy
// ========================================================================
class CItem_GaussEnergy : public CItem
{
public:
	DECLARE_CLASS(CItem_GaussEnergy, CItem);

	void Spawn(void)
	{
		Precache();
		SetModel("models/items/OICW_Grenade.mdl");
		BaseClass::Spawn();
	}
	void Precache(void)
	{
		PrecacheModel("models/items/OICW_Grenade.mdl");
	}
	bool MyTouch(CBasePlayer* pPlayer)
	{
		if (ITEM_GiveAmmo(pPlayer, SIZE_AMMO_URANIUM, "GaussEnergy"))
		{
			UTIL_Remove(this);
			return true;
		}
		return false;
	}
};
LINK_ENTITY_TO_CLASS(item_ammo_uranium, CItem_GaussEnergy);