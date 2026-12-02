#include "hijack.h"

#include "../header/local.h"

// test function
void saw_test(void)
{
	gi.dprintf("Test!\n");
}

// sends hud layout
void saw_hud(edict_t* ent)
{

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
