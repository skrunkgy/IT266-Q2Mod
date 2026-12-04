#ifndef SAW_HIJACK_H
#define SAW_HIJACK_H

#include "../header/local.h"

#define STAT_SAW_ROUND	20
#define STAT_SAW_POINTS	21
#define STAT_SAW_PERKS	22 // 22-26 used for perk stats (can be timers!)
#define STAT_SAW_MAXP	26

void saw_hud(edict_t* ent);
void saw_help(edict_t* ent);
void saw_pmove(pmove_t* pm);
qboolean saw_cmds(edict_t* ent);

void saw_init();
void saw_frame();

#endif // SAW_HIJACK_H
