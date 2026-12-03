#include "hijack.h"

#include "../header/local.h"

// test function
void saw_test(void)
{
	gi.dprintf("Test!\n");
}

// update the hud or something
void saw_hud(edict_t* ent)
{
	if (!ent)
	{
		return;
	}
	
	ent->client->ps.stats[STAT_SAW_POINTS] = 10;

}

// configures pm before client calls Pmove()
void saw_pmove(pmove_t* pm)
{
	
}

// check if any custom commands, otherwise return false to ClientCommands()
qboolean saw_cmds(edict_t* ent)
{
	const char* cmd;

	cmd = gi.argv(0);

	if (Q_stricmp(cmd, "fart+") == 0)
	{
		gi.dprintf("Key up!\n");
	}
	else if (Q_stricmp(cmd, "fart-") == 0)
	{
		gi.dprintf("Key down!\n");
	}
	
	else
	{
		return 0;
	}

	return 1;
}
