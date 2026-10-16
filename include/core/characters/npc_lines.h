#ifndef _NPCDIALOGUES_
#define _NPCDIALOGUES_
#include <stdint.h>
#include "core/characters/npcs.h"
#include "core/scenes/scene.h"

/**
 * Line: ID de texto LOCAL al banco del mapa (0 = línea vacía).
 * El texto real vive en las tablas text_es / text_en del mapa.
 */
typedef uint8_t Line;
typedef Line Dialogue[2];

typedef Dialogue DialoguePerHumor[3];
typedef DialoguePerHumor DialoguePerRelation[3];

/**
 * Textos de un NPC: banco donde viven y tablas ES/EN.
 * Cada mapa lo completa en su Map_XX_InitDialogues().
 */
typedef struct
{
    uint8_t bank;
    const char *const *es;
    const char *const *en;
} NPCTexts;

/**
 * [---------- DIALOGOS: ----------]
 * La idea acá es definir todas las instancias de diálogos
 * de los NPC
 * Va a haber 3 instancias de diálogo:
 *
 * 1- Diálogo inicial (saludo)
 * 2- Diálogo de misión/evento
 * 3- Diálogo final
 *
 * Cada instancia tendrá 3 diálogos (2 líneas cada uno)
 * dependiendo del humor/relación:
 *
 * Mal humor
 * Neutral
 * Buen humor
 *
 * y por cada uno 3 variantes según relación:
 *
 * Mala
 * Neutra
 * Buena
 *
 * El primer díalogo siempre empieza con relación NEUTRA
 * Así quedan las variantes:
 *
 * Diálogo 1:
 * Relación Neutra:
 * Humor: Malo / Neutro / Bueno
 * Total: 3 diálogos.
 *
 * Diálogo 2:
 * Relación Buena:
 * Humor: Malo / Neutro / Bueno
 * Relación Mala:
 * Humor: Malo / Neutro / Bueno
 * Total: 6 diálogos.
 *
 * Diálogo 3:
 * Relación Buena:
 * Humor: Malo / Neutro / Bueno
 * Relación Mala:
 * Humor: Malo / Neutro / Bueno
 * Total: 6 diálogos.
 *
 * Total de variantes por NPC
 * 15 diálogos
 *
 * HOWTO:
 * Cómo acceder a los diálogos?
 *
 *   dialogue[relation][humor]        -> Dialogue (2 IDs de texto)
 *   dialogue[relation][humor][line]  -> ID de una línea (0 o 1)
 *   GetText(npc, id)                 -> texto en el idioma actual
 *
 * Ejemplo:
 *   Line id = (*CurrentNPCDialogues[npc])[relation][humor][0];
 *   const char *txt = GetText(npc, id);
 *
 * OJO: GetText devuelve un buffer compartido en RAM que se pisa
 * en cada llamada. Dibujá la línea antes de pedir la siguiente.
 */

extern DialoguePerRelation *CurrentNPCDialogues[MAX_NPCS_PER_SCENE];
extern NPCTexts CurrentNPCTexts[MAX_NPCS_PER_SCENE];

const char *GetText(uint8_t npc, Line id);

#endif //_NPCDIALOGUES_