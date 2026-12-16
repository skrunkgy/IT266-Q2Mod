#include "saw.h"
#include "../header/local.h"


// update hud stats using statusbar program
void saw_hud(edict_t* ent)
{
	int i;
	short* nperk;

	if (!ent)
	{
		return;
	}
	
	ent->client->ps.stats[STAT_SAW_ROUND] = level.roundnum;
	ent->client->ps.stats[STAT_SAW_POINTS] = ent->client->points;

	for (i = 0; i < 5; i++)
	{
		nperk = (short*)&ent->client->ps.stats + STAT_SAW_PERKS + i;
		*nperk = ((int*)&ent->client->perks)[i] - level.framenum;
		if (*nperk < 0)
		{
			*nperk = 0;
		}
	}
}

// replaces layout for the help screen
void saw_help(edict_t* ent)
{
	char string[1024];

	Com_sprintf(string, sizeof(string),
		"xv 0 yv 0 picn conback "
		"xv 0 yv 0 cstring2 \"HELP SCREEN AND SHOP MENU!!!\" "
		"yv 10 string \"In this gamemode, you shall whoop zombie\" "
		"yv 20 string \"ass with SPELLS!!! There are 5 perks you \" "
		"yv 30 string \"you can unlock by doing challenges. \" "
		"yv 40 string \"Below are the items and cost: \" "
		"yv 50 string \"\" "
		"yv 70 string \"(2) Spell  2: \" "
		"yv 80 string \"(3) Spell  3: \" "
		"yv 90 string \"(4) Spell  4: \" "
		"yv 100 string \"(5) Spell  5: \" "
		"yv 110 string \"(6) Spell  6: \" "
		"yv 120 string \"(7) Spell  7: \" "
		"yv 130 string \"(8) Spell  8: \" "
		"yv 140 string \"(9) Spell  9: \" "
		"yv 150 string \"(0) Spell 10: \" "
	);
	gi.WriteByte(svc_layout);
	gi.WriteString(string);
	gi.unicast(ent, false);
}

qboolean unlockshop = false; // should be a cvar...

// check if the player is buying an item, can afford it, etc
qboolean saw_buy_spells(edict_t* ent, gitem_t* it)
{
	edict_t* it_ent;
	gitem_t* ammo;

	if (!ent->client->showhelp)
	{
		return false; // premature return, not here to buy spells
	}

	if (!Q_stricmp(it->classname, "weapon_blaster"))
	{
		gi.dprintf("No need to purchase this spell!\n");
		return true;
	}
	
	ammo = FindItem(it->ammo);

	if (ent->client->points < ammo->price && !unlockshop)
	{
		gi.dprintf("You can't buy this...\n");
		return true;
	}
	
	// mostly stolen from give command, some twists...
	
	it_ent = G_Spawn();
	it_ent->classname = it->classname;

	// if we arent full on ammo
	if (ent->client->pers.inventory[ITEM_INDEX(ammo)] != ammo->quantity)
	{
		ent->client->pers.inventory[ITEM_INDEX(ammo)] = 0;
	}
	else
	{
		gi.dprintf("Already full on %s\n", it->pickup_name);
		return true;
	}

	SpawnItem(it_ent, it);
	Touch_Item(it_ent, ent, NULL, NULL);

	if (it_ent->inuse)
	{
		G_FreeEdict(it_ent);
	}

	ent->client->points -= unlockshop ? 0 : it->price;
	gi.dprintf("CHACHING!\n");

	return true;
}

#define MAX_DASHES 1

int airdashes = MAX_DASHES;

// check if any custom commands, otherwise return false to ClientCommands()
qboolean saw_cmds(edict_t* ent)
{
	const char* cmd;

	cmd = gi.argv(0);

	if (!Q_stricmp(cmd, "dash"))
	{
		// air dash
		// move out plz
		if (!ent->groundentity && airdashes)
		{
			vec3_t dir;

			VectorClear(dir);
			AngleVectors(ent->client->v_angle, dir, NULL, NULL);
			dir[2] = 0; // dont go up
			VectorNormalize(dir);
			VectorSet(ent->velocity, dir[0] * 600, dir[1] * 600, 50);
			gi.sound(ent, CHAN_AUTO, gi.soundindex(
				"world/steam1.wav"), 1, ATTN_NORM, 0);

			airdashes--;
		}
	}
	else if (!Q_stricmp(cmd, "recall"))
	{
		// perhaps make a separate chain? this is supposed to be for pursuit
		edict_t* trail;
		trail = PlayerTrail_LastSpot();

		if (VectorLength(trail->s.origin))
		{
			VectorCopy(trail->s.origin, ent->s.origin);
			VectorClear(ent->velocity);
			gi.WriteByte(svc_temp_entity);
			gi.WriteByte(TE_BFG_BIGEXPLOSION);
			gi.WritePosition(ent->s.origin);
			gi.multicast(ent->s.origin, true);
			gi.sound(ent, CHAN_AUTO, gi.soundindex(
				"misc/tele1.wav"), 1, ATTN_NORM, 0);
		}
		// otherwise, we cannot
	}
	else if (!Q_stricmp(cmd, "unlockshop"))
	{
		if (!unlockshop)
		{
			gi.dprintf("CONGRATS! YOU FOUND THE SAWNITE ITEM SHOP TOKEN! SPEND AS YOU PLEASE!\n");
		}
		else
		{
			gi.dprintf("It's already unlocked go play.\n");
		}
		unlockshop = true;
	}
	else
	{
		return false;
	}

	return true;
}

// called in ClientThink, separate logic plz
vec3_t crouchslide;

// for walljump
vec3_t walldir = {0};
qboolean canwalljump = false;

// groundpound
qboolean groundpound = false;
qboolean groundpounding = false;

void saw_move(edict_t* ent, usercmd_t* ucmd)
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
		if (fabs(normal[2]) < .1)
		{
			// wall should be from normal
			VectorMA(walldir, -1, normal, walldir);
		}
	}
	
	// trace if we latched
	if (VectorLength(walldir))
	{
		VectorMA(ent->s.origin, 10.f, walldir, end); // here for length for sticking on wall
		walltr = gi.trace(ent->s.origin, ent->mins, ent->maxs, end, ent, CONTENTS_SOLID | CONTENTS_WINDOW );
		if (walltr.fraction < 1 && ent->velocity[2] < 0)
		{
			if (ucmd->upmove > 0 && canwalljump)
			{
				vec3_t newvel;
				VectorSet(newvel, 0, 0, 400);
				VectorMA(newvel, 300, walltr.plane.normal, newvel);
				VectorAdd(newvel, ent->velocity, ent->velocity);
			}
			else
			{
				canwalljump = true;
			}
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

			VectorMA(ent->velocity, (ent->client->perks.p3 >= level.framenum) ? 600.f : 400.f, movement, crouchslide);
		}
	}
	else
	{
		VectorClear(crouchslide);
	}

	VectorSet(end, 0, 0, -40);
	VectorMA(end, 1.f, ent->s.origin, end);

	// ground pound
	if (ucmd->upmove >= 0 && gi.trace(ent->s.origin, ent->mins, ent->maxs, end, ent, CONTENTS_SOLID).fraction == 1)
	{
		// reset ability to ground pound
		groundpound = true;
	}
	if (ucmd->upmove < 0 && groundpound)
	{
		groundpound = false;
		groundpounding = true;
	}
	else if (groundpounding)
	{
		if (ent->groundentity)
		{
			groundpounding = false;

			gi.sound(ent, CHAN_AUTO, gi.soundindex(
				"tank/thud.wav"), 1, ATTN_NORM, 0);
		}
		else
		{
			VectorSet(ent->velocity, 0, 0, -500);
		}
	}

	// airdash (reset)
	if (ent->groundentity)
	{
		airdashes = MAX_DASHES + (ent->client->perks.p1 > level.framenum ? 1 : 0);
	}
}


// this circular array works backwards, so the "head" is the last entry
int streakframes[3] = {0}; // circular array
int head = 0; // points to head of array

int nonstopkills = 0; // based on movement, reset when players horizontal movement is 0

void saw_monster_die(edict_t* targ, edict_t* attacker)
{
	if (!attacker->client)
	{
		return;
	}

	if (attacker->client && (targ->svflags & SVF_MONSTER) && (targ->deadflag != DEAD_DEAD))
	{
		attacker->client->points += (50 + 25 * level.roundnum) * (attacker->client->perks.p5 > level.framenum ? 1.5 : 1.0);

		// airdash perk
		if (!attacker->groundentity && attacker->client->perks.p1 <= level.framenum)
		{
			attacker->client->perks.p1 = level.framenum + 50; // 10 seconds
			gi.dprintf("EXTRA DASH GRANTED!\n");
		}
		
		// damage boost perk
		streakframes[head] = level.framenum;
		head = (head + 1) % 3;
		if (level.framenum - streakframes[head] <= 50 && streakframes[head] != 0)
		{
			attacker->client->perks.p2 = level.framenum + 50;
			gi.dprintf("DAMAGE BOOST GRANTED\n");
		}

		// crouch slide perk
		if (VectorLengthSquared(crouchslide) && attacker->client->perks.p3 < level.framenum)
		{
			attacker->client->perks.p3 = level.framenum + 50;
			gi.dprintf("SUPER SLIDE GRANTED\n");
		}

		// health regen
		if (attacker->health < 50 && attacker->client->perks.p4 < level.framenum)
		{
			attacker->client->perks.p4 = level.framenum + 50;
			gi.dprintf("HEALTH REGEN GRANTED\n");
		}

		// points mult
		if (nonstopkills >= 5 &&  attacker->client->perks.p5 < level.framenum)
		{
			attacker->client->perks.p5 = level.framenum + 50;
			gi.dprintf("POINT MULT GRANTED\n");
		}

		nonstopkills++;
	}
}


// for processing the game!
int numzombies;
int maxzombies = 0;
int zombiesspawned = 0; // in the round
int zmframenum = 0;

// spawn zombie function, not declared
edict_t* spawn_zombie(edict_t* player)
{
	edict_t* zombie;
	trace_t tr;
	vec3_t end;

	zombie = G_Spawn();
	zombie->classname = "monster_soldier";

	ED_CallSpawn(zombie);

	zombie->zombie_fl = true;
	zombie->s.effects |= EF_FLAG1;

	float ra = frandk() * 2 * M_PI;

	VectorSet(end, 500 * cos(ra), 500 * sin(ra), 0);
	VectorAdd(player->s.origin,end, end);

	tr = gi.trace(player->s.origin, zombie->mins, zombie->maxs, end, player, CONTENTS_SOLID & ~CONTENTS_MONSTER);

	VectorCopy(tr.endpos, zombie->s.origin);
	zombie->s.origin[2] += 6;

	// effect
	gi.WriteByte(svc_temp_entity);
	gi.WriteByte(TE_BFG_EXPLOSION);
	gi.WritePosition(zombie->s.origin);
	gi.multicast(zombie->s.origin, true);

	return zombie;
}

// called in SpawnEntities()
void saw_init()
{
	level.roundnum = 0;
	zmframenum = level.framenum + 40;

	// for some stupid fucking reason, the music wont loop :(
	gi.cvar_set("ogg_shuffle", "0");
	gi.AddCommandString("ogg play IntotheFire.ogg\n");
}

// called in ClientThink()
// this SHOULD be called in G_RunFrame or something
void saw_frame(edict_t* player)
{
	// zombie stuff
	edict_t* ent;

	// process the gamemode
	
	// go through every zombie, update count
	numzombies = 0;

	// debug: num of clients
	for (ent = g_edicts; ent < &g_edicts[MAX_EDICTS]; ent++)
	{
		if (!ent)
		{
			continue;
		}
		if (ent->zombie_fl)
		{
			if (ent->deadflag == DEAD_DEAD)
			{
				ent->zombie_fl = false;
				ent->s.effects &= ~EF_FLAG1;
				continue;
			}
			numzombies++;
		}
	}
	
	if (zombiesspawned == maxzombies && numzombies == 0 && level.framenum > zmframenum)
	{
		level.roundnum++;
		gi.centerprintf(player, "ROUND    %i    FIGHT!", level.roundnum);
		maxzombies = level.roundnum + 2;
		zmframenum = level.framenum + 30;
		zombiesspawned = 0;
	}
	if (zombiesspawned < maxzombies && level.framenum > zmframenum)
	{
		if (numzombies < (3 + level.roundnum / 3))
		{
			spawn_zombie(player);
			zombiesspawned++;
		}
		// polls every 2 seconds to spawn a zombie or not,
		zmframenum = level.framenum + 20;
	}

	// give player health if perk activated
	if (player->client->perks.p4 > level.framenum && player->health < 100)
	{
		if ((player->client->perks.p4 - level.framenum) % 5 == 0 )
		{
			player->health++;
		}
	}

	// check player velocity, if zero reset top
	vec3_t movement;
	VectorSet(movement, player->velocity[0], player->velocity[1], 0);
	if (!VectorLengthSquared(movement))
	{
		nonstopkills = 0;
	}
}
