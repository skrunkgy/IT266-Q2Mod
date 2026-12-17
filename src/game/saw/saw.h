#ifndef SAW_H
#define SAW_H

#include "../header/local.h"

#define STAT_SAW_ROUND	20
#define STAT_SAW_POINTS	21
#define STAT_SAW_PERKS	22 // 22-26 used for perk stats (can be timers!)
#define STAT_SAW_MAXP	26
#define STAT_SAW_CHANCE 27 // for gamble spell

// hijack.c
void saw_hud(edict_t* ent);
void saw_help(edict_t* ent);
void saw_move(edict_t* ent, usercmd_t* ucmd);
qboolean saw_buy_spells(edict_t* ent, gitem_t* it);
qboolean saw_cmds(edict_t* ent);
void saw_monster_die(edict_t* targ, edict_t* attacker);
void saw_init();
void saw_frame(edict_t* player);

// spells.c (just for compiler sake)
void saw_spell1(edict_t* ent);
void saw_spell2(edict_t* ent);
void saw_spell3(edict_t* ent);
void saw_spell4(edict_t* ent);
void saw_spell6(edict_t* ent);
void saw_spell6(edict_t* ent);
void saw_spell7(edict_t* ent);
void saw_spell8(edict_t* ent);
void saw_spell9(edict_t* ent);
void saw_spell10(edict_t* ent);

#endif // SAW_HIJACK_H
