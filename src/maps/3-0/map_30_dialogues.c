#pragma bank 7
#include <gb/gb.h>

#include "maps/3-0/map_30.h"
#include "maps/utils/map_data.h"

#include "core/definitions/language.h"

#include "core/characters/npc_lines.h"
#include "core/characters/npc_stats_map.h"

/**
 * ||||||||||||||||||||||||||||||||||||||||||||||||||
 * TEXTOS (IDs locales a este banco):||||||||||||||||
 * ||||||||||||||||||||||||||||||||||||||||||||||||||
 * Máx. 18 caracteres por línea.
 * El orden del enum, text_es y text_en TIENE que ser el mismo.
 */
enum
{
    T_NONE,                  // 0 (vacío)

    // Fase 0 (relación neutra)
    T_F0_RNEU_HMAL_1,        // "mmmh,"
    T_F0_RNEU_HMAL_2,        // "estas hojas..."
    T_F0_RNEU_HNEU_1,        // "buen dia"
    T_F0_RNEU_HBUE_1,        // "que maravilloso"
    T_F0_RNEU_HBUE_2,        // "dia, no?"

    // Fase 1 (relación mala)
    T_F1_RMAL_HMAL_1,        // "ya que estas al"
    T_F1_RMAL_HMAL_2,        // "pedo, ayudame"
    T_F1_RMAL_HNEU_1,        // "me ayudas a barrer"
    T_F1_RMAL_HNEU_2,        // "las hojas?"
    T_F1_RMAL_HBUE_1,        // "me podrias dar una"
    T_F1_RMAL_HBUE_2,        // "mano, por favor?"
    // Fase 1 (relación neutra)
    T_F1_RNEU_HMAL_1,        // "podrias ayudarme,"
    T_F1_RNEU_HMAL_2,        // "no?"
    T_F1_RNEU_HNEU_1,        // "no quiero molestar"
    T_F1_RNEU_HNEU_2,        // "me das una mano?"
    T_F1_RNEU_HBUE_1,        // "podrias ayudar a"
    T_F1_RNEU_HBUE_2,        // "tu querida vecina?"

    // Fase 2 (relación mala)
    T_F2_RMAL_HMAL_1,        // "para eso lo hacia"
    T_F2_RMAL_HMAL_2,        // "yo..."
    T_F2_RMAL_HNEU_1,        // "gracias..."
    T_F2_RMAL_HBUE_1,        // "gracias. no faltes"
    T_F2_RMAL_HBUE_2,        // "al colegio!"
    // Fase 2 (relación buena)
    T_F2_RBUE_HMAL_1,        // "gracias. hiciste"
    T_F2_RBUE_HMAL_2,        // "mas que mis nietos"
    T_F2_RBUE_HNEU_1,        // "gracias! saludos"
    T_F2_RBUE_HNEU_2,        // "a tu madre"
    T_F2_RBUE_HBUE_1,        // "me salvaste,"
    T_F2_RBUE_HBUE_2,        // "corazon. gracias!"

    // Fase 9 (ayuda rechazada)
    T_F9_RMAL_HMAL_1,        // "hmpf..."
    T_F9_RMAL_HMAL_2         // "que antipatico"
};

static const char *const text_es[] = {
    "",                    // T_NONE
    "mmmh,",               // T_MMH
    "estas hojas...",      // T_ESTAS_HOJAS
    "buen dia",            // T_BUEN_DIA
    "que maravilloso",     // T_QUE_MARAVILLOSO
    "dia, no?",            // T_DIA_NO
    "ya que estas al",     // T_YA_QUE_ESTAS
    "pedo, ayudame",       // T_PEDO_AYUDAME
    "me ayudas a barrer",  // T_ME_AYUDAS
    "las hojas?",          // T_LAS_HOJAS
    "me podrias dar una",  // T_ME_PODRIAS
    "mano, por favor?",    // T_MANO_POR_FAVOR
    "podrias ayudarme,",   // T_PODRIAS_AYUDARME
    "no?",                 // T_NO_Q
    "no quiero molestar",  // T_NO_QUIERO
    "me das una mano?",    // T_ME_DAS_MANO
    "podrias ayudar a",    // T_PODRIAS_AYUDAR_A
    "tu querida vecina?",  // T_TU_VECINA
    "para eso lo hacia",   // T_PARA_ESO
    "yo...",               // T_YO
    "gracias...",          // T_GRACIAS_PTS
    "gracias. no faltes",  // T_GRACIAS_NO_FALTES
    "al colegio!",         // T_AL_COLEGIO
    "gracias. hiciste",    // T_GRACIAS_HICISTE
    "mas que mis nietos",  // T_MAS_QUE_NIETOS
    "gracias! saludos",    // T_GRACIAS_SALUDOS
    "a tu madre",          // T_A_TU_MADRE
    "me salvaste,",        // T_ME_SALVASTE
    "corazon. gracias!",   // T_CORAZON
    "hmpf...",             // T_HMPF
    "que antipatico"       // T_ANTIPATICO
};

static const char *const text_en[] = {
    "",                    // T_NONE
    "mmph...",             // T_MMH
    "these leaves...",     // T_ESTAS_HOJAS
    "good morning",        // T_BUEN_DIA
    "what a beautiful",    // T_QUE_MARAVILLOSO
    "day, kid",            // T_DIA_NO
    "help me, you're",     // T_YA_QUE_ESTAS
    "doing bugger all",    // T_PEDO_AYUDAME
    "can you help",        // T_ME_AYUDAS
    "me out?",             // T_LAS_HOJAS
    "please, give me",     // T_ME_PODRIAS
    "a hand with this",    // T_MANO_POR_FAVOR
    "since you're free",   // T_PODRIAS_AYUDARME
    "help me out",         // T_NO_Q
    "mind help me",        // T_NO_QUIERO
    "with this?",          // T_ME_DAS_MANO
    "c'mon kid, be a",     // T_PODRIAS_AYUDAR_A
    "hero and help me",    // T_TU_VECINA
    "should've just",      // T_PARA_ESO
    "done it myself...",   // T_YO
    "thanks...",           // T_GRACIAS_PTS
    "thank you. go",       // T_GRACIAS_NO_FALTES
    "to school, c'mon",    // T_AL_COLEGIO
    "thank you. i",        // T_GRACIAS_HICISTE
    "appreciate it",       // T_MAS_QUE_NIETOS
    "thank you!",          // T_GRACIAS_SALUDOS
    "greet your mother",   // T_A_TU_MADRE
    "saved me,",           // T_ME_SALVASTE
    "thanks, sweetheart",  // T_CORAZON
    "hmpf...",             // T_HMPF
    "how rude"             // T_ANTIPATICO
};

/**
 * ||||||||||||||||||||||||||||||||||||||||||||||||||
 * DIALOGOS (un solo set por fase, sirve ES y EN):|||
 * ||||||||||||||||||||||||||||||||||||||||||||||||||
 */
static const DialoguePerRelation dialogue_0_30 = {
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}},
    {{T_F0_RNEU_HMAL_1, T_F0_RNEU_HMAL_2}, {T_F0_RNEU_HNEU_1, T_NONE}, {T_F0_RNEU_HBUE_1, T_F0_RNEU_HBUE_2}},
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}}};

static const DialoguePerRelation dialogue_1_30 = {
    {{T_F1_RMAL_HMAL_1, T_F1_RMAL_HMAL_2}, {T_F1_RMAL_HNEU_1, T_F1_RMAL_HNEU_2}, {T_F1_RMAL_HBUE_1, T_F1_RMAL_HBUE_2}},
    {{T_F1_RNEU_HMAL_1, T_F1_RNEU_HMAL_2}, {T_F1_RNEU_HNEU_1, T_F1_RNEU_HNEU_2}, {T_F1_RNEU_HBUE_1, T_F1_RNEU_HBUE_2}},
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}}};

static const DialoguePerRelation dialogue_2_30 = {
    {{T_F2_RMAL_HMAL_1, T_F2_RMAL_HMAL_2}, {T_F2_RMAL_HNEU_1, T_NONE}, {T_F2_RMAL_HBUE_1, T_F2_RMAL_HBUE_2}},
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}},
    {{T_F2_RBUE_HMAL_1, T_F2_RBUE_HMAL_2}, {T_F2_RBUE_HNEU_1, T_F2_RBUE_HNEU_2}, {T_F2_RBUE_HBUE_1, T_F2_RBUE_HBUE_2}}};

static const DialoguePerRelation dialogue_9_30 = {
    {{T_F9_RMAL_HMAL_1, T_F9_RMAL_HMAL_2}, {T_NONE, T_NONE}, {T_NONE, T_NONE}},
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}},
    {{T_NONE, T_NONE}, {T_NONE, T_NONE}, {T_NONE, T_NONE}}};
    
void Map_30_InitDialogues()
{
    CurrentNPCTexts[0].bank = 7;
    CurrentNPCTexts[0].es = text_es;
    CurrentNPCTexts[0].en = text_en;

    switch (dialogue_phase[(uint8_t)NPC_ESCOBA])
    {
    case 0: CurrentNPCDialogues[0] = (DialoguePerRelation *)&dialogue_0_30; break;
    case 1: CurrentNPCDialogues[0] = (DialoguePerRelation *)&dialogue_1_30; break;
    case 2: CurrentNPCDialogues[0] = (DialoguePerRelation *)&dialogue_2_30; break;
    case 9: CurrentNPCDialogues[0] = (DialoguePerRelation *)&dialogue_9_30; break;
    }
}