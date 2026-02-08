// TODO: gas attack

#include "cbase.h"
#include "npc_scanner.h"
#include "tier0/memdbgon.h"

class CNPC_Combot : public CNPC_CScanner
{
public:
	DECLARE_CLASS(CNPC_Combot, CNPC_CScanner);
	void Precache();
	void Spawn();
};

LINK_ENTITY_TO_CLASS(npc_combot, CNPC_Combot);

void CNPC_Combot::Precache()
{
	BaseClass::Precache();

	PrecacheModel("models/combot.mdl");
}

void CNPC_Combot::Spawn()
{
	BaseClass::Spawn();

	Precache();
	SetModel("models/combot.mdl");
}