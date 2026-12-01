#include "hijack.h"

#include "../header/local.h"

// test function
void saw_test(void)
{
	gi.dprintf("Test!\n");
}

// sends hud layout
void saw_hud(edict_t* ent)
{

}

// configures pm before client calls Pmove()
void saw_pmove(pmove_t* pm)
{

}
