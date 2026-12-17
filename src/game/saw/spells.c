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
					gi.dprintf("found something, %s\n", ents->classname);
					tr.ent->enemy = ents;
					break;
				}
			}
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
