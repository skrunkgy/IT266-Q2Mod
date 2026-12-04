#include "hijack.h"
#include "../header/local.h"

// update hud stats using statusbar program
void saw_hud(edict_t* ent)
{
	int i;

	if (!ent)
	{
		return;
	}
	
	ent->client->ps.stats[STAT_SAW_ROUND] = level.roundnum;
	ent->client->ps.stats[STAT_SAW_POINTS] = ent->client->points;

	for (i = 0; i < 5; i++)
	{
		ent->client->ps.stats[STAT_SAW_PERKS + i]
			= *(int*)(&ent->client->perks + i);
	}
	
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
		return false;
	}

	return true;
}

// spawn zombie function, not declared
void spawn_zombie(vec3_t origin)
{
	edict_t* zombie;

	zombie = G_Spawn();
	zombie->classname = ""; // TODO: find a classname to rock our shit
	zombie->zombie_fl = true;

	// i want to add some kind of indicator for zombies, todo?

	ED_CallSpawn(zombie);
}

// for processing the game!
// called in SpawnEntities()
void saw_init()
{
	level.roundnum = 1;
}

// called in G_RunFrame(), runs every .1 seconds!
// note: g_edicts has pointer to entities
void saw_frame()
{
	int i;

	// player stuff
	gclient_t* player;
	short* perk;

	// zombie stuff
	edict_t* ent;

	// game process stuff
	// trace_t tr;

	player = game.clients; // assume our player is the only client
	if (!player)
	{
		return;
	}

	// update perks, using pointer fuckery from class
	for (perk = player->ps.stats + STAT_SAW_PERKS; perk < player->ps.stats + STAT_SAW_MAXP; perk++)
	{
		if (*perk < 0) // seems to get triggered, set perk bits!
		{
			gi.error("Perks should never be negative... %i\n", *perk);
			*perk = 0;
		}
		else if (*perk)
		{
			(*perk)--;
		}
	}
	//
	// // process the gamemode
	// // TODO: ...
	//
	// // go through every zombie, update count
	level.zombies = 0;
	for (ent = g_edicts; ent < &g_edicts[MAX_EDICTS]; ent++)
	{
		if (!ent)
		{
			continue;
		}
		if (ent->zombie_fl)
		{
			level.zombies++;

			// particle to show it is a zombie
			gi.WriteByte(svc_temp_entity);
			gi.WriteByte(TE_PARASITE_ATTACK);
			gi.WriteShort(ent - g_edicts);
			gi.WritePosition(ent->s.origin);
			gi.WritePosition(ent->s.origin);
			gi.multicast(ent->s.origin, MULTICAST_PVS);

		}
	}

}
