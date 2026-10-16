#include <gb/gb.h>

#include "core/definitions/language.h"
#include "core/characters/npc_lines.h"

DialoguePerRelation *CurrentNPCDialogues[MAX_NPCS_PER_SCENE];
NPCTexts CurrentNPCTexts[MAX_NPCS_PER_SCENE];

#define TEXT_MAX_CHARS 18
static char text_buf[TEXT_MAX_CHARS + 1];

const char *GetText(uint8_t npc, Line id)
{
    uint8_t prev = CURRENT_BANK;
    const NPCTexts *t = &CurrentNPCTexts[npc];
    const char *s;
    uint8_t i = 0;

    // El switch va ANTES de leer el puntero y el string:
    // ambos viven en el banco del mapa.
    SWITCH_ROM(t->bank);
    s = ((language == SPANISH) ? t->es : t->en)[id];
    while (i < TEXT_MAX_CHARS && s[i])
    {
        text_buf[i] = s[i];
        i++;
    }
    text_buf[i] = 0;
    SWITCH_ROM(prev);

    return text_buf;
}