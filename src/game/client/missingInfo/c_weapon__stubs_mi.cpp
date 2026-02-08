//========= Copyright Valve Corporation, All rights reserved. ============//
//
// Purpose: Client side registration of missing information weapons
// NOTE: Only declare NEW weapons here that weren't present in c_weapon__stubs_hl2.cpp
//
//=============================================================================//

#include "cbase.h"
#include "c_weapon__stubs.h"
#include "basehlcombatweapon_shared.h"
#include "c_basehlcombatweapon.h"

// memdbgon must be the last include file in a .cpp file!!!
#include "tier0/memdbgon.h"

STUB_WEAPON_CLASS( weapon_iceaxe, WeaponIceAxe, C_BaseHLBludgeonWeapon );
STUB_WEAPON_CLASS( weapon_hopwire, WeaponHopwireOld, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_hopwire_episodic, WeaponHopwire, C_BaseHLCombatWeapon);
STUB_WEAPON_CLASS( weapon_stickylauncher, WeaponStickyLauncher, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_extinguisher, WeaponExtinguisher, C_HLSelectFireMachineGun );
STUB_WEAPON_CLASS( weapon_oicw, WeaponOICW, C_HLSelectFireMachineGun );
STUB_WEAPON_CLASS( weapon_ar1, WeaponAR1, C_HLMachineGun );
STUB_WEAPON_CLASS( weapon_irifle, WeaponIRifle, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_immolator, WeaponImmolator, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_smg2, WeaponSMG2, C_HLMachineGun );
STUB_WEAPON_CLASS( weapon_sniperrifle, WeaponSniperRifle, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_molotov, WeaponMolotov, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_cguard, WeaponCGuard, C_BaseHLCombatWeapon );
STUB_WEAPON_CLASS( weapon_hmg1, WeaponHMG1, C_HLSelectFireMachineGun );