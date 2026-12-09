/* SPDX-License-Identifier: GPL-3.0-only */
/* BERLIN project: one flash object (OBJ_PROJ). Only BERLIN's own magic and format are read; anything else in the
 * flash (DUB-1's, AMB-1's, an older format, none) gives the recipes. Part of the unity build, after app.h.
 *
 * The pieces (their recipes are the engine's, en_piece): each keeps its own settings as you leave it;
 * Tune and MIDI out are global. */
project_t proj;
static project_ext_t ext, ext_flash;             /* in play; as the flash has it (or the recipes) */
#define EXT_LEN (offsetof(project_ext_t, slot) + (NPIECES - NBASE) * sizeof(slot_t))

slot_t *piece_slot(int i) { return i < NBASE ? &proj.slot[i] : &ext.slot[i - NBASE]; }

const char *piece_name(int i) { return en_piece_name(i); }

static int global_par(int p) { return p == P_TUNE || p == P_MIDI; }

static void recipe(int i, slot_t *s)
{
    en_piece(i, s->par, &s->pool);
    s->pings_ok = 0;
    s->screen = 0;
}

_Static_assert(sizeof(project_t) <= PLAT_STORE_MAX, "the project must fit one storage sector's payload");
_Static_assert(sizeof(project_ext_t) <= PLAT_STORE_MAX, "the later pieces must fit one storage sector's payload");

static void take(const slot_t *s)                /* a piece's settings into play, the globals kept */
{
    int p;
    for (p = 0; p < P_NPARAMS; p++)
        if (!global_par(p))
            proj.par[p] = s->par[p];
    proj.pool = s->pool;
    proj.screen = (uint8_t)(s->screen % 3u);      /* (each piece its own view) */
}

static void keep(void)                           /* the piece playing, into its slot (with its ping loops) */
{
    int p;
    slot_t *s = piece_slot(proj.piece);
    for (p = 0; p < P_NPARAMS; p++)
        s->par[p] = proj.par[p];
    s->pool = proj.pool;
    s->screen = proj.screen;
    en_seq_get(s->pings);
    s->pings_ok = 1;
}

void project_defaults(void)
{
    int i;
    memset(&proj, 0, sizeof proj);
    proj.magic = PROJ_MAGIC;
    proj.format = PROJ_FORMAT;
    memset(&ext, 0, sizeof ext);
    ext.magic = PROJ_MAGIC;
    ext.format = PROJ_FORMAT;
    for (i = 0; i < NPIECES; i++)
        recipe(i, piece_slot(i));
    ext_flash = ext;
    for (i = 0; i < P_NPARAMS; i++)
        proj.par[i] = en_param_info(i)->def;
    take(piece_slot(0));
    proj.leds = 1;
}

static int pool_ok(uint32_t p)                   /* the root and at least two more notes */
{
    int n = 0, i;
    for (i = 0; i < 12; i++)
        n += (int)(p >> i & 1u);
    return (p & 1u) && !(p >> 12) && n >= 3;
}

static int pars_ok(const int16_t *par)
{
    int i;
    for (i = 0; i < P_NPARAMS; i++) {
        const en_param_t *p = en_param_info(i);
        if (par[i] < p->lo || par[i] > p->hi)
            return 0;
    }
    return 1;
}

static void pars_clamp(int16_t *par)            /* a value out of its (now narrower) range: to its end, not the whole
                                                  * project thrown away (1.3.0's one-sided knobs) */
{
    int i;
    for (i = 0; i < P_NPARAMS; i++) {
        const en_param_t *p = en_param_info(i);
        if (par[i] < p->lo)
            par[i] = p->lo;
        if (par[i] > p->hi)
            par[i] = p->hi;
    }
}
static int project_valid(void)                  /* (not: the recipes again) */
{
    int i;
    if (proj.magic != PROJ_MAGIC || !pool_ok(proj.pool) || !pars_ok(proj.par))
        return 0;
    if (proj.format != PROJ_FORMAT || proj.piece >= NPIECES)
        return 0;
    for (i = 0; i < NBASE; i++)
        if (!pool_ok(proj.slot[i].pool) || !pars_ok(proj.slot[i].par))
            return 0;
    return 1;
}

/* a save of Frost, whose place Tiefgang has taken: the new recipe instead (the other saves stay) */
static int was_frost(const int16_t *par) { return par[P_SVOICE] == 14 && par[P_S2VOICE] == 14 && par[P_ROOT] == 4; }

static void tiefgang_lead(int16_t *par)         /* (a save of it with the first Lead level, 42: 35 now) */
{
    if (par[P_LEAD] == 42 && par[P_TEMPO] == 118 && par[P_ROOT] == 2)
        par[P_LEAD] = 35;
}

static void ext_load(void)                       /* over the recipes: each saved slot that is sound */
{
    static project_ext_t buf;
    int n, i;
    n = plat_store_load(OBJ_PROJ2, &buf, sizeof buf);
    if (n < (int)offsetof(project_ext_t, slot) || buf.magic != PROJ_MAGIC || buf.format != PROJ_FORMAT)
        return;
    for (i = 0; i < NPIECES - NBASE; i++) {
        if (n < (int)(offsetof(project_ext_t, slot) + (size_t)(i + 1) * sizeof(slot_t)))
            break;
        pars_clamp(buf.slot[i].par);
        if (pool_ok(buf.slot[i].pool) && !was_frost(buf.slot[i].par))
            ext.slot[i] = buf.slot[i];
    }
    ext_flash = ext;
    tiefgang_lead(piece_slot(14)->par);
}

int project_load(void)
{
    static project_t buf;
    int n, i;
    memset(&buf, 0, sizeof buf);
    n = plat_store_load(OBJ_PROJ, &buf, sizeof buf);
    if (n == (int)sizeof buf && buf.magic == PROJ_MAGIC && buf.format == PROJ_FORMAT) {
        project_defaults();
        proj = buf;
        ext_load();
        pars_clamp(proj.par);                    /* (the ranges as they are now) */
        for (i = 0; i < NBASE; i++)
            pars_clamp(proj.slot[i].par);
        if (proj.piece == 14 && was_frost(proj.par))
            take(piece_slot(14));
        if (proj.piece == 14)
            tiefgang_lead(proj.par);
        if (project_valid())
            return 0;
    }
    project_defaults();
    ext_load();
    return -1;
}

int project_save(void)
{
    int rc;
    keep();
    if (memcmp(&ext, &ext_flash, EXT_LEN)) {     /* (written only when a later piece changed) */
        if ((rc = plat_store_save(OBJ_PROJ2, &ext, EXT_LEN)) != 0)
            return rc;
        ext_flash = ext;
    }
    return plat_store_save(OBJ_PROJ, &proj, sizeof proj);
}

void project_piece(int i)
{
    keep();
    proj.piece = (uint8_t)((i % NPIECES + NPIECES) % NPIECES);
    take(piece_slot(proj.piece));
}

void project_piece_reset(void)
{
    slot_t s;
    recipe(proj.piece, &s);
    s.screen = proj.screen;                      /* (the view stays as it is) */
    take(&s);
    piece_slot(proj.piece)->pings_ok = 0;          /* (its loops grown afresh too) */
}

void project_apply(void)                         /* (then en_regrow keeps the piece's loops, if it has them) */
{
    int i;
    const slot_t *s = piece_slot(proj.piece);
    for (i = 0; i < P_NPARAMS; i++)
        en_set(i, proj.par[i]);
    en_pool(proj.pool);
    {
        static int last = -1;
        if (proj.piece != last) {                  /* a new piece: its own drums: on or off, and the pattern */
            static const struct { uint8_t piece, pat; } KIT[] = {
                {0, 10},                           /* Casello: Italo */
                {2, 3},                            /* Rosso: new wave */
                {3, 10},                           /* Riviera: Italo */
                {4, 6},                            /* Tankstelle: motorik */
                {5, 6},                            /* Brenner: motorik */
                {7, 0},                            /* Sosta: boom bap */
                {8, 2},                            /* Lights: cassa */
                {14, 12},                          /* Tiefgang: Dubbin' */
                {15, 5},                           /* Eisen: dritto */
            };
            unsigned k;
            int on = 0, pat = 0;
            last = proj.piece;
            en_lead_chord(en_lead_chord_auto(proj.par) - 1);   /* (the keys' chords: the piece's own colour) */
            for (k = 0; k < sizeof KIT / sizeof KIT[0]; k++)
                if (KIT[k].piece == proj.piece)
                    on = 1, pat = KIT[k].pat;
            if (on) {                              /* (through the engine's queue: with a new piece, at its bar line) */
                en_kit_queue(3, pat);
                if (proj.piece == 14)              /* (Tiefgang: its spare bass, Krafto) */
                    en_kit_queue(5, 2);
                en_kit_queue(8, 1);
            } else {
                en_kit_queue(10, 0);
            }
        }
    }
    en_seq(s->pings_ok ? s->pings : 0);
}
