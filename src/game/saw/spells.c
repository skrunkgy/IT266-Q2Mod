// andrew: this is really fucking ugly, but weapon generic is defined in p_weapon.c, so we will simply add this code and fuck shit up. im so sorry

#include "../header/local.h"

// zap spell (blaster)
void saw_spell1_fire(edict_t *ent)
{
	vec3_t forward, right;
	vec3_t offset;
	vec3_t start, end;
	trace_t tr;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorSet(offset, 24, 8, ent->viewheight - 8);

	G_ProjectSource(ent->s.origin, offset, forward, right, start);
	VectorMA(start, 1000.f, forward, end);
	
	tr = gi.trace(start, NULL, NULL, end, ent, MASK_ALL);

	if (tr.fraction < 1)
	{
		gi.WriteByte(svc_temp_entity);
		gi.WriteByte(TE_LIGHTNING);
		gi.WriteShort(tr.ent - g_edicts);
		gi.WriteShort(ent - g_edicts);
		gi.WritePosition(tr.endpos);
		gi.WritePosition(start);
		gi.multicast(ent->s.origin, MULTICAST_PVS);
		if (tr.ent->takedamage)
		{
			T_Damage(tr.ent, ent, ent, forward, tr.endpos, tr.plane.normal, 20, 10, DAMAGE_NO_KNOCKBACK, MOD_HIT);
		}
	}

	ent->client->ps.gunframe++;
}

// shank spell (SHOTGUN)
// similar to zap, but close range and does lots of damage if backstabbed
void saw_spell2(edict_t* ent)
{
	vec3_t forward, right;
	vec3_t offset;
	vec3_t start, end;
	trace_t tr;

	float damage;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorSet(offset, 24, 8, ent->viewheight - 8);

	G_ProjectSource(ent->s.origin, offset, forward, right, start);
	VectorMA(start, 30.f, forward, end);
	
	tr = gi.trace(start, NULL, NULL, end, ent, MASK_ALL);

	if (tr.fraction < 1 && tr.ent->takedamage)
	{
		if (tr.ent->takedamage)
		{
			damage = 20.f;
			if (DotProduct(forward, tr.ent->s.angles) > 0)
			{
				damage *= 1000000.f;
			}
			T_Damage(tr.ent, ent, ent, forward, tr.endpos, tr.plane.normal, damage, 0, DAMAGE_YES, MOD_HIT);
		}
	}

	ent->client->ps.gunframe++;
}

// break spell (super shotgun)
void saw_spell3(edict_t* ent)
{
	edict_t* r_ents = NULL;
	while ((r_ents = findradius(r_ents, ent->s.origin, 500)) != NULL)
	{
		if (r_ents == ent)
		{
			continue;
		}
		if (r_ents->svflags & SVF_MONSTER)
		{
			// apply a force away from everybody
			vec3_t dir;
			float distance;
			VectorSubtract(r_ents->s.origin, ent->s.origin, dir);
			distance = VectorLength(dir);
			dir[2] = 0;
			VectorNormalize(dir);

			VectorScale(dir, 70000.f / distance, dir);
			dir[2] = 200.f;

			VectorCopy(dir, r_ents->velocity);
		}
	}

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// freeze spell (smg)
void saw_spell4(edict_t* ent)
{
	vec3_t forward, right;
	vec3_t offset;
	vec3_t start, end;
	trace_t tr;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorSet(offset, 24, 8, ent->viewheight - 8);

	G_ProjectSource(ent->s.origin, offset, forward, right, start);
	VectorMA(start, 1000.f, forward, end);
	
	tr = gi.trace(start, NULL, NULL, end, ent, MASK_ALL);

	if (tr.fraction < 1)
	{
		gi.WriteByte(svc_temp_entity);
		gi.WriteByte(TE_RAILTRAIL);
		gi.WritePosition(tr.endpos);
		gi.WritePosition(start);
		gi.multicast(ent->s.origin, MULTICAST_PVS);
		if (tr.ent->svflags & SVF_MONSTER)
		{
			tr.ent->nextthink = level.time + 5.0f;
		}
	}

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// friend spell (chaingun)
void saw_spell5(edict_t* ent)
{
	vec3_t forward, right;
	vec3_t offset;
	vec3_t start, end;
	trace_t tr;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorSet(offset, 24, 8, ent->viewheight - 8);

	G_ProjectSource(ent->s.origin, offset, forward, right, start);
	VectorMA(start, 1000.f, forward, end);
	
	tr = gi.trace(start, NULL, NULL, end, ent, MASK_ALL);

	if (tr.fraction < 1)
	{
		gi.WriteByte(svc_temp_entity);
		gi.WriteByte(TE_BFG_LASER);
		gi.WritePosition(tr.endpos);
		gi.WritePosition(start);
		gi.multicast(ent->s.origin, MULTICAST_PVS);
		if (tr.ent->svflags & SVF_MONSTER && !Q_stricmp(tr.ent->enemy->classname, "player"))
		{
			edict_t* ents = NULL;
			while ((ents = findradius(ents, tr.ent->s.origin, 1000)) != NULL)
			{
				if (ents == tr.ent)
				{
					continue;
				}
				if (ents->svflags & SVF_MONSTER && ents->enemy)
				{
					tr.ent->enemy = ents;
					break;
				}
			}
		}
	}

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// blackhole (gerenade launcher)
// will almost copy the thing, but alter the behavior
void suck(edict_t* ent)
{
	edict_t* r_ent = NULL;
	if (level.time > ent->random)
	{
		G_FreeEdict(ent);
		return;
	}

	while ((r_ent = findradius(r_ent, ent->s.origin, 1000.f)) != NULL)
	{
		if (r_ent == ent)
		{
			continue;
		}
		if (r_ent->svflags & SVF_MONSTER)
		{
			gi.dprintf("find\n");
			// suck.
			vec3_t dir;
			VectorSubtract(ent->s.origin, r_ent->s.origin, dir);

			float length = VectorNormalize(dir);
			if (length == 0) length = 1;

			VectorMA(r_ent->velocity, 10000.f / length, dir, r_ent->velocity);
		}
	}

	ent->nextthink = level.time + .1f;
}

void saw_spell6(edict_t* ent)
{
	edict_t *grenade;
	vec3_t forward, right, up;

	vec3_t offset;
	vec3_t start;

	if (!ent)
	{
		return;
	}

	VectorSet(offset, 8, 8, ent->viewheight - 8);
	AngleVectors(ent->client->v_angle, forward, right, up);
	G_ProjectSource(ent->s.origin, offset, forward, right, start);

	VectorScale(forward, -2, ent->client->kick_origin);
	ent->client->kick_angles[0] = -1;

	grenade = G_Spawn();
	VectorCopy(start, grenade->s.origin);
	VectorScale(forward, 500.f, grenade->velocity);
	VectorMA(grenade->velocity, 200 + crandom() * 10.0, up, grenade->velocity);
	VectorMA(grenade->velocity, crandom() * 10.0, right, grenade->velocity);
	VectorSet(grenade->avelocity, 300, 300, 300);
	grenade->movetype = MOVETYPE_BOUNCE;
	grenade->clipmask = MASK_SHOT;
	grenade->solid = SOLID_BBOX;
	grenade->s.effects |= EF_GRENADE;
	VectorClear(grenade->mins);
	VectorClear(grenade->maxs);
	grenade->s.modelindex = gi.modelindex("models/objects/grenade/tris.md2");
	grenade->owner = ent;
	grenade->nextthink = level.time + .15f;
	grenade->think = suck;
	grenade->classname = "grenade";

	grenade->random = level.time + 5.f; // 10 seconds until despawn, idk what random is used for tho

	gi.linkentity(grenade);

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// poison spell (rocket launcher)
// also copying, just modifying explosion

void poison(edict_t *ent, edict_t *other, const cplane_t *plane, const csurface_t *surf)
{
	edict_t* r_ent = NULL;

	while ((r_ent = findradius(r_ent, ent->s.origin, 300.f)) != NULL)
	{
		if (r_ent == ent)
		{
			continue;
		}
		if (r_ent->svflags & SVF_MONSTER)
		{
			r_ent->gravity = .1;
			r_ent->velocity[2] = 500.f;
		}
	}

	G_FreeEdict(ent);
}

void saw_spell7(edict_t* ent)
{

	edict_t *rocket;
	vec3_t forward, right, up;

	vec3_t offset;
	vec3_t start;

	if (!ent)
	{
		return;
	}

	VectorSet(offset, 8, 8, ent->viewheight - 8);
	AngleVectors(ent->client->v_angle, forward, right, up);
	G_ProjectSource(ent->s.origin, offset, forward, right, start);

	VectorScale(forward, -2, ent->client->kick_origin);
	ent->client->kick_angles[0] = -1;

	rocket = G_Spawn();
	VectorCopy(start, rocket->s.origin);
	VectorCopy(forward, rocket->movedir);
	vectoangles(forward, rocket->s.angles);
	VectorScale(forward, 800.f, rocket->velocity);
	rocket->movetype = MOVETYPE_FLYMISSILE;
	rocket->clipmask = MASK_SHOT;
	rocket->solid = SOLID_BBOX;
	rocket->s.effects |= EF_ROCKET;
	VectorClear(rocket->mins);
	VectorClear(rocket->maxs);
	rocket->s.modelindex = gi.modelindex("models/objects/rocket/tris.md2");
	rocket->owner = ent;
	rocket->touch = poison;
	rocket->nextthink = level.time + 10.f;
	rocket->think = G_FreeEdict;
	rocket->dmg = 0;
	rocket->radius_dmg = 0;
	rocket->dmg_radius = 0;
	rocket->s.sound = gi.soundindex("weapons/rockfly.wav");
	rocket->classname = "rocket";

	gi.linkentity(rocket);

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// piss spell (hyperblaster)

void piss(edict_t *ent, edict_t *other, const cplane_t *plane, const csurface_t *surf)
{
	if (other->takedamage)
	{
		T_Damage(other, ent, ent->owner, vec3_origin, ent->s.origin, plane->normal, 1, 0, DAMAGE_YES, MOD_HIT);
	}
	G_FreeEdict(ent);
}

void saw_spell8(edict_t* ent)
{
	vec3_t forward, right;
	vec3_t start;
	
	edict_t *bolt;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorCopy(ent->s.origin, start);
	start[2] += 10.f;

	if (!ent)
	{
		return;
	}

	bolt = G_Spawn();
	bolt->svflags = SVF_DEADMONSTER;

	/* yes, I know it looks weird that projectiles are deadmonsters
	   what this means is that when prediction is used against the object
	   (blaster/hyperblaster shots), the player won't be solid clipped against
	   the object.  Right now trying to run into a firing hyperblaster
	   is very jerky since you are predicted 'against' the shots. */
	VectorCopy(start, bolt->s.origin);
	VectorCopy(start, bolt->s.old_origin);
	vectoangles(forward, bolt->s.angles);
	VectorScale(forward, 500.f, bolt->velocity);
	bolt->velocity[2] += 100.f;
	bolt->movetype = MOVETYPE_TOSS;
	bolt->clipmask = MASK_SHOT;
	bolt->solid = SOLID_BBOX;
	bolt->s.effects |= EF_HYPERBLASTER;
	bolt->s.renderfx |= RF_NOSHADOW;
	VectorClear(bolt->mins);
	VectorClear(bolt->maxs);
	bolt->s.modelindex = gi.modelindex("models/objects/laser/tris.md2");
	bolt->s.sound = gi.soundindex("misc/lasfly.wav");
	bolt->owner = ent;
	bolt->touch = piss;
	bolt->nextthink = level.time + 2;
	bolt->think = G_FreeEdict;
	bolt->dmg = 1;
	bolt->classname = "bolt";

	bolt->spawnflags = 1;

	gi.linkentity(bolt);

	ent->client->pers.inventory[ent->client->ammo_index]--;

	if (ent->client->ps.gunframe == 6)
	{
		ent->client->ps.gunframe = 21;
	}
	ent->client->ps.gunframe++;
}

// prop spell (rail gun)
void saw_spell9(edict_t* ent)
{
	vec3_t forward, right;
	vec3_t offset;
	vec3_t start, end;
	trace_t tr;

	AngleVectors(ent->client->v_angle, forward, right, NULL);
	VectorSet(offset, 24, 8, ent->viewheight - 8);

	G_ProjectSource(ent->s.origin, offset, forward, right, start);
	VectorMA(start, 1000.f, forward, end);
	
	tr = gi.trace(start, NULL, NULL, end, ent, MASK_ALL);

	if (tr.fraction < 1)
	{
		gi.WriteByte(svc_temp_entity);
		gi.WriteByte(TE_RAILTRAIL);
		gi.WritePosition(tr.endpos);
		gi.WritePosition(start);
		gi.multicast(ent->s.origin, MULTICAST_PVS);
		if (tr.ent->takedamage && tr.ent->svflags & SVF_MONSTER)
		{
			// turn them into a random object
			edict_t* prop;
			vec3_t origin;
			VectorCopy(tr.ent->s.origin, origin);
			
			G_FreeEdict(tr.ent);
			
			prop = G_Spawn();
			prop->classname = "misc_explobox";
			prop->dmg = 200;

			prop->svflags |= SVF_MONSTER; // so we get points if we kill it?

			VectorCopy(origin, prop->s.origin);
			
			ED_CallSpawn(prop);
		}
	}

	ent->client->pers.inventory[ent->client->ammo_index]--;
	ent->client->ps.gunframe++;
}

// lottery spell (BFG)
void saw_spell10(edict_t* ent)
{
	float chance;
	
	chance = frandk();

	if (ent->client->ps.gunframe == 17)
	{
		if (chance > .5)
		{
			gi.dprintf("YOU WIN ONE BAZILLION BUCKS!\n");
			ent->client->points += 3000;
		}
		else
		{
			gi.dprintf("Tough luck...\n");
		}
	}

	ent->client->pers.inventory[ent->client->ammo_index] = 0;
	ent->client->ps.gunframe++;
}
