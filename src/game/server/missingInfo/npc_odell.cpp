//========= Missing Information Port ==========================================//
//
// Purpose: Odell npc
// Ooooooooh Odell, Odell, i hate you so much...
// If it's not the bug were you're scared of things behind a wall
// you have a bug with your bbox... I hate you... kys Odell...
// 18/09/2025: fuck you odell
// 
// TODO: Add a gibs system when he dies, because i hate you, odell
// TODO: Clean/Optimise ? I think it's alright for now
// 
// NOTE: If you're reading this, just so you know, this stupid npc was
// the worst thing to work on, bullshit over bullshit, everytime
// i've added/fixed something, new random bugs would come for no reason.
// So, LEAVE THIS FILE ALONE, or Odell will come to eat you at 3 A.M !!
//
//=============================================================================//

#include "cbase.h"
#include "npc_citizen17.h"
#include "npcevent.h"
#include "tier0/memdbgon.h"

static int AE_ODELL_WELDER_ATTACHMENT; // thx ItzVladik

class CNPC_Odell : public CNPC_Citizen
{
public:
	DECLARE_CLASS(CNPC_Odell, CNPC_Citizen);
	void Precache();
	void Spawn();

	Class_T Classify(void);

	void HandleAnimEvent(animevent_t* pEvent);

	void Event_Killed(const CTakeDamageInfo& info);
	void RemoveWelder() { if (welder) { welder->Remove(); welder = NULL; } } // ew, hacky

	void CreateWelder();

	EHANDLE	welder;
	DECLARE_DATADESC();
	DEFINE_CUSTOM_AI;
};

LINK_ENTITY_TO_CLASS(npc_odell, CNPC_Odell);

BEGIN_DATADESC(CNPC_Odell)
	DEFINE_FIELD(welder, FIELD_EHANDLE),
END_DATADESC()

//-----------------------------------------------------------------------------
// Purpose: Precache
//-----------------------------------------------------------------------------
void CNPC_Odell::Precache()
{
	BaseClass::Precache();
	m_Type = CT_UNIQUE;
	PrecacheModel("models/odell.mdl");
	PrecacheModel("models/props_scart/welding_torch.mdl");
}

//-----------------------------------------------------------------------------
// Purpose: Spawn
//-----------------------------------------------------------------------------
void CNPC_Odell::Spawn()
{
	BaseClass::Spawn();

	Precache();
	SetModel("models/odell.mdl");
	SetHullType(HULL_HUMAN);
	SetHullSizeSmall(); // Thank you TheMaster974

	CreateWelder();

	AddSpawnFlags(SF_CITIZEN_NOT_COMMANDABLE);
	AddSpawnFlags(SF_NPC_NO_PLAYER_PUSHAWAY);
}

//-----------------------------------------------------------------------------
// Purpose: NPC relationships with other npcs
//-----------------------------------------------------------------------------
Class_T	CNPC_Odell::Classify(void)
{
	return CLASS_ODELL; // bullshit
}

//-----------------------------------------------------------------------------
// Purpose: Remove welder on death
//-----------------------------------------------------------------------------
void CNPC_Odell::Event_Killed(const CTakeDamageInfo& info)
{
	RemoveWelder();

	BaseClass::Event_Killed(info);
}

//-----------------------------------------------------------------------------
// Purpose: Create welder and attach it to Odell
//-----------------------------------------------------------------------------
void CNPC_Odell::CreateWelder()
{
	welder = (CBaseAnimating*)CreateEntityByName("prop_dynamic");
	if (welder)
	{
		welder->SetModel("models/props_scart/welding_torch.mdl");
		welder->SetName(AllocPooledString("ODEL_WELDER"));
		int iAttachment = LookupAttachment("Welder_Holster");
		welder->SetParent(this, iAttachment);
		welder->SetOwnerEntity(this);
		welder->SetSolid(SOLID_NONE);
		welder->SetLocalOrigin(Vector(0, 0, 0));
		welder->SetLocalAngles(QAngle(0, 0, 0));
		welder->AddSpawnFlags(SF_DYNAMICPROP_NO_VPHYSICS);
		welder->AddEffects(EF_PARENT_ANIMATES);
		welder->Spawn();
	}
}

//-----------------------------------------------------------------------------
// Purpose: 
//-----------------------------------------------------------------------------
void CNPC_Odell::HandleAnimEvent(animevent_t* pEvent)
{
	if (pEvent->event == AE_ODELL_WELDER_ATTACHMENT)
	{
		int iAttachment = LookupAttachment(pEvent->options);
		welder->SetParent(this, iAttachment);
		welder->SetLocalAngles(QAngle(65, 0, 0));
		welder->SetLocalOrigin(vec3_origin);
	}

	if (!stricmp(pEvent->options, "Welder_Holster"))
	{
		welder->SetLocalOrigin(Vector(0, 0, 0));
		welder->SetLocalAngles(QAngle(0, 0, 0));
	}

	BaseClass::HandleAnimEvent(pEvent); // fix
}

AI_BEGIN_CUSTOM_NPC(npc_odell, CNPC_Odell)
	DECLARE_ANIMEVENT(AE_ODELL_WELDER_ATTACHMENT)
AI_END_CUSTOM_NPC()