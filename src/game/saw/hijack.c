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

// replaces layout for the help screen
void saw_help(edict_t* ent)
{
	char string[1024];
	Com_sprintf(string, sizeof(string),
		"xv 0 yv 0 picn conback "
		"xv 0 yv 0 cstring2 \"Help screen\nsample \""
	);
	gi.WriteByte(svc_layout);
	gi.WriteString(string);
	gi.unicast(ent, false);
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

// for processing the game!
void saw_init(edict_t* ent)
{

}

void saw_frame(edict_t* ent)
{

}
