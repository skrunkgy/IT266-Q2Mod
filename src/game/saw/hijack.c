#include "hijack.h"

#include "../header/local.h"

// test function
void saw_test(void)
{
	gi.dprintf("Test!\n");
}

// simply does flag flips
void saw_toggle_hud(edict_t* ent)
{

	if (!ent)
	{
		return;
	}

	ent->client->showinventory = false;
	ent->client->showscores = false;
	ent->client->showhelp = false;
	
	if ( ent->client->showhud )
	{
		ent->client->showhud = false;
		return;
	}

	ent->client->showhud = true;
}

// sends the layout, only if layout is enabled
void saw_send_hud(edict_t* ent)
{
	
	if (!ent)
	{
		return;
	}

	if (!ent->client->showhud)
	{
		return;
	}

	char string[1024];
	Com_sprintf(string, 1024,
			"xv 100 yv 100 string2 \"round: %i, points: %i\" " 
			 , level.round, ent->client->points);
	gi.WriteByte(svc_layout);
	gi.WriteString(string);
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
	else if (Q_stricmp(cmd, "sawhud") == 0)
	{
		saw_toggle_hud(ent);
	}
	
	else
	{
		return 0;
	}

	return 1;
}
