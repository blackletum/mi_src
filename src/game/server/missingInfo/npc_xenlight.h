#ifndef	XENLIGHT_H
#define	XENLIGHT_H

#include "ai_basenpc.h"
#include "entityoutput.h"

// Sprite fade in/out
enum XenlightFade_t
{
	FADE_NONE,
	FADE_OUT,
	FADE_IN,
};

class CSprite;

class CNPC_XenLight : public CAI_BaseNPC
{
public:
	DECLARE_CLASS( CNPC_XenLight, CAI_BaseNPC );

	void				Spawn(void);
	void				Precache(void);
	void				Touch(CBaseEntity* pOther);
	void				Think(void);
	void				LightRise(void);
	void				LightLower(void);

	void				LightOn(void);
	void				LightOff(void);

	COutputEvent		m_OnRise;
	COutputEvent		m_OnLower;

private:
	float				m_flHideEndTime;
	float				m_flStartFadeTime;
	XenlightFade_t		m_nFadeDir;
	CSprite*			m_pGlow;

public:
	DECLARE_DATADESC();
};

#endif