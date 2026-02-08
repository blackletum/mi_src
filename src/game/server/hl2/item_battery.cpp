//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Handling for the suit batteries.
//
// $NoKeywords: $
//=============================================================================//

#include "cbase.h"
#include "hl2_player.h"
#include "basecombatweapon.h"
#include "gamerules.h"
#include "items.h"
#include "engine/IEngineSound.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

extern ConVar retail_mode;
#define BATTERY_MODEL_HL1 "models/w_battery.mdl"
#define BATTERY_MODEL_HL2 "models/items/battery.mdl"

class CItemBattery : public CItem
{
public:
	DECLARE_CLASS( CItemBattery, CItem );

	void Spawn( void )
	{ 
		Precache( );
		if (retail_mode.GetBool() )
		{
			SetModel( BATTERY_MODEL_HL2 );
		}
		else
		{
			SetModel(BATTERY_MODEL_HL1);
		}
		BaseClass::Spawn( );
	}
	void Precache( void )
	{
		PrecacheModel(BATTERY_MODEL_HL1);
		PrecacheModel(BATTERY_MODEL_HL2);

		PrecacheScriptSound( "ItemBattery.Touch" );

	}
	bool MyTouch( CBasePlayer *pPlayer )
	{
		CHL2_Player *pHL2Player = dynamic_cast<CHL2_Player *>( pPlayer );
		return ( pHL2Player && pHL2Player->ApplyBattery() );
	}
};

LINK_ENTITY_TO_CLASS(item_battery, CItemBattery);
PRECACHE_REGISTER(item_battery);

