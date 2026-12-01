// Additional data for the gclient_s to support SAW mod
// clangd should also not bitch about this unless we use idtech slop types

int points;

struct perk_s {
	int p1 :1;
	int p2 :1;
	int p3 :1;
	int p4 :1;
	int p5 :1;
} perks;
