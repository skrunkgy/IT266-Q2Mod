#ifndef SAW_HIJACK_H
#define SAW_HIJACK_H

#include "../header/local.h"

void saw_test(void);
void saw_toggle_hud(edict_t* ent);
void saw_send_hud(edict_t* ent);
void saw_pmove(pmove_t* pm);
qboolean saw_cmds(edict_t* ent);

#endif // SAW_HIJACK_H
