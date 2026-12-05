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
qboolean latchwall;

void saw_cthink(edict_t* ent, usercmd_t* ucmd)
{

	// general movement shit
	vec3_t movement, forward, right;

	// walljump
	vec3_t start, dir;
	trace_t walltouch;

	VectorClear(movement);

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorMA(movement, ucmd->forwardmove, forward, movement);
	VectorMA(movement, ucmd->sidemove, right, movement);
	movement[2] = 0;
	
	VectorSet(start, 0, 0, ent->viewheight);
	VectorMA(start, 1, ent->s.origin, start);

	VectorMA(start, .1, ent->velocity, dir);
	VectorMA(dir, 1, movement, dir);

	walltouch = gi.trace(start, ent->mins, ent->maxs, dir, ent, MASK_ALL);
	if (walltouch.fraction < 1)
	{
		vec3_t normal;
		vec3_t up;
		VectorSet(up, 0, 0, 1);
		VectorCopy(walltouch.plane.normal, normal);
		gi.dprintf("Dot product is %f\n", DotProduct(normal, up));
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
				ucmd->forwardmove = 1; // doesnt matter what it is!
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
