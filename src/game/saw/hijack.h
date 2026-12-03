#ifndef SAW_HIJACK_H
#define SAW_HIJACK_H

#include "../header/local.h"

#define STAT_SAW_POINTS 20
#define STAT_SAW_ROUND  21

void saw_test(void);
void saw_hud(edict_t* ent);
void saw_pmove(pmove_t* pm);
qboolean saw_cmds(edict_t* ent);

#endif // SAW_HIJACK_H
