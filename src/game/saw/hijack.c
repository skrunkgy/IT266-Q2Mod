#include "saw.h"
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
		*(int*)(&ent->client->perks) = 0xFFFFFFFF;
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

// check if any custom commands, otherwise return false to ClientCommands()
qboolean saw_cmds(edict_t* ent)
{
	const char* cmd;

	cmd = gi.argv(0);

	if (!Q_stricmp(cmd, "dash"))
	{
		// air dash
		// move out plz
		if (!ent->groundentity)
		{
			vec3_t dir;

			VectorClear(dir);
			AngleVectors(ent->client->v_angle, dir, NULL, NULL);
			dir[2] = 0; // dont go up
			VectorNormalize(dir);
			VectorMA(ent->velocity, 600.f, dir, ent->velocity);
		}
	}
	else
	{
		return false;
	}

	return true;
}

// called in ClientThink, separate logic plz
vec3_t crouchslide; // should be moved out'

// for walljump
vec3_t walldir = {0};

void saw_cthink(edict_t* ent, usercmd_t* ucmd)
{

	// general movement shit
	vec3_t movement, forward, right;

	// walljump
	vec3_t end;
	trace_t walltr;

	VectorClear(movement);
	VectorClear(end);

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorMA(movement, ucmd->forwardmove, forward, movement);
	VectorMA(movement, ucmd->sidemove, right, movement);
	movement[2] = 0;

	VectorNormalize(movement);
	
	VectorMA(ent->s.origin, 50.f, movement, end); // here for length detecting wall

	// trace for initial latch
	walltr = gi.trace(ent->s.origin, ent->mins, ent->maxs, end, ent, CONTENTS_SOLID | CONTENTS_WINDOW );

	if (walltr.fraction < 1)
	{
		vec3_t normal;
		VectorCopy(walltr.plane.normal, normal);
		if (fabs(normal[2]) < .2)
		{
			// wall should be from normal
			gi.dprintf("wall and framenum %i\n", level.framenum);
			VectorMA(walldir, -1, normal, walldir);
		}
	}
	
	// trace if we latched
	if (VectorLength(walldir))
	{
		VectorMA(ent->s.origin, 10.f, walldir, end); // here for length for sticking on wall
		walltr = gi.trace(ent->s.origin, ent->mins, ent->maxs, end, ent, CONTENTS_SOLID | CONTENTS_WINDOW );
		if (walltr.fraction < 1 && ucmd->upmove > 0 && ent->velocity[2] < 0)
		{
			vec3_t newvel;
			VectorSet(newvel, 0, 0, 400);
			VectorMA(newvel, 300, walltr.plane.normal, newvel);
			VectorAdd(newvel, ent->velocity, ent->velocity);
			gi.dprintf("impulse is %i\n", ucmd->impulse);
		}
		else
		{
			VectorClear(walldir);
		}
	}

	// crouch slide
	if (ucmd->upmove < 0)
	{
		
		if (VectorLength(crouchslide))
		{
			ent->velocity[0] = crouchslide[0];
			ent->velocity[1] = crouchslide[1];
			// we leave vertical alone for gravity
		}
		else if (ent->groundentity)
		{
			VectorClear(movement);

			AngleVectors(ent->client->v_angle, forward, right, NULL);

			if (!ucmd->forwardmove && !ucmd->sidemove)
			{
				ucmd->forwardmove = 1; // doesnt matter what it is
			}

			VectorMA(movement, ucmd->forwardmove, forward, movement);
			VectorMA(movement, ucmd->sidemove, right, movement);
			movement[2] = 0;

			VectorNormalize(movement);

			VectorMA(ent->velocity, 400.f, movement, crouchslide);
		}
	}
	else
	{
		VectorClear(crouchslide);
	}
}

// spawn zombie function, not declared
void spawn_zombie(vec3_t origin)
{
	edict_t* zombie;

	zombie = G_Spawn();
	zombie->classname = ""; // TODO: find a classname to rock our shit
	zombie->zombie_fl = true;

	ED_CallSpawn(zombie);
}

void saw_monster_die(edict_t* ent)
{

}

// for processing the game!
// called in SpawnEntities()
void saw_init()
{
	level.roundnum = 1;
}

// called in G_RunFrame(), runs every .1 seconds!
void saw_frame()
{
	// player stuff
	gclient_t* player;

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
	for (int* perk = (int*)&player->perks; perk < &player->perks.p5; perk++)
	{
		// process each perk... TODO
	}

	// process the gamemode
	// TODO: ...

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
