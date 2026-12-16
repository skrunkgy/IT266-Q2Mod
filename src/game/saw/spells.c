// andrew: this is really fucking ugly, but weapon generic is defined in p_weapon.c, so we will simply add this code and fuck shit up. im so sorry

#include "../header/local.h"

void saw_spell1_fire(edict_t *ent)
{
	gi.dprintf("boop!\n");
	ent->client->ps.gunframe++;
}
