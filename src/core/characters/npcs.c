#include <stddef.h>
#include <gb/gb.h>

#include "../assets/sprites/frames/text_frame.h"
#include "../assets/chars/chars.h"
#include "../assets/chars/numbers.h"
#include "../assets/sprites/backgrounds/npc_icons/npc_icons.h"
#include "../assets/chars/buttons.h"

#include "core/characters/npcs.h"
#include "core/characters/npc_lines.h"
#include "core/definitions/name.h"
#include "engine/input.h"
#include "core/scenes/scene_manager.h"
#include "core/definitions/language.h"
#include "engine/entity.h"
#include "core/utils/char_to_tile.h"
#include "core/definitions/text_positions.h"
#include "music.h"
#include "core/characters/npc_stats_map.h"

#include "maps/utils/auto_clean.h"

Entity npc_1;
Entity npc_2;
Entity option_actor;
uint8_t humor_stats[MAX_NPCS];
uint8_t relation_stats[MAX_NPCS];

// dialogue_phase para ayudas rechazadas SIEMPRE es 9, sin
// importar el número de fases que tenga el NPC, para facilitar la lógica de los diálogos
uint8_t dialogue_phase[MAX_NPCS];
uint8_t dialogue_phase_count[MAX_NPCS] = {0, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0};

void init_NPCs()
{
    npc_1 = create_entity();
    npc_2 = create_entity();
    option_actor = create_entity();
}

void Scene_DrawNPCLine(
    Entity npc,
    uint8_t npc_map,
    uint8_t npc_index,
    uint8_t has_minigame,
    enum AllScenes minigame)
{

    SetDialogue();

    auto_clean_timer = 0;

    uint8_t relation = relation_stats[npc_map];
    uint8_t humor = humor_stats[npc_map];

    DialoguePerRelation *dialogue_ptr = CurrentNPCDialogues[npc_index];

    Line first_id = (*dialogue_ptr)[relation][humor][0];
    Line second_id = (*dialogue_ptr)[relation][humor][1];

    // Primera línea de diálogo
    const char *txt = GetText(npc_index, first_id);
    for (uint8_t i = 0; txt[i] != '\0'; i++)
    {
        uint8_t tile = char_to_tile(txt[i]) + CHARS_TILESET_START;
        set_bkg_tiles(i + TEXT_START_X, TEXT_START_Y, 1, 1, &tile);
    }

    // Segunda línea de diálogo (GetText pisa el buffer, por eso va DESPUÉS de dibujar la primera)
    txt = GetText(npc_index, second_id);
    for (uint8_t i = 0; txt[i] != '\0'; i++)
    {
        uint8_t tile = char_to_tile(txt[i]) + CHARS_TILESET_START;
        set_bkg_tiles(i + TEXT_START_X, TEXT_START_Y + 1, 1, 1, &tile);
    }

    // Nombre
    for (size_t i = 0; names[npc][i] != '\0'; i++)
    {
        uint8_t tile = char_to_tile(names[npc][i]) + CHARS_TILESET_START;
        set_bkg_tiles(i + NAME_START_X, NAME_START_Y, 1, 1, &tile);
    }

    // Humor
    uint8_t humor_icon_tile = humor_stats[npc_map] + NPC_ICONS_TILESET_START;
    set_bkg_tiles(HUMOR_ICON_X, ICON_Y, 1, 1, &humor_icon_tile);

    // Relación
    uint8_t relation_icon_tile = relation + NPC_ICONS_TILESET_START + 3;
    set_bkg_tiles(RELATION_ICON_X, ICON_Y, 1, 1, &relation_icon_tile);

    if (has_minigame)
    {
        TextFrame_Init(12, 1, 1);

        uint8_t a_button = BUTTON_TILESET_START + 1;
        uint8_t b_button = BUTTON_TILESET_START + 2;

        if (language == SPANISH)
        {
            char txt[] = "ayudar?";
            for (uint8_t i = 0; txt[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(txt[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(3 + i, 4, tile);
            }

            char si[] = "si";
            char no[] = "no";

            for (uint8_t i = 0; si[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(si[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(13 + i, 6, tile);
            }

            set_bkg_tile_xy(12, 6, a_button);

            for (uint8_t i = 0; no[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(no[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(9 + i, 6, tile);
            }

            set_bkg_tile_xy(8, 6, b_button);
        }
        else if (language == ENGLISH)
        {
            char txt[] = "lend a hand?";
            for (uint8_t i = 0; txt[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(txt[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(3 + i, 4, tile);
            }

            char si[] = "yes";
            char no[] = "no";

            for (uint8_t i = 0; si[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(si[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(12 + i, 6, tile);
            }

            set_bkg_tile_xy(11, 6, a_button);

            for (uint8_t i = 0; no[i] != '\0'; i++)
            {
                uint8_t tile = char_to_tile(no[i]) + CHARS_TILESET_START;
                set_bkg_tile_xy(8 + i, 6, tile);
            }

            set_bkg_tile_xy(7, 6, b_button);
        }

        for (uint8_t i = 0; i < 15; i++)
            vsync();

        keys = 0;
        prev_keys = 0;

        while (1)
        {
            prev_keys = keys;
            keys = joypad();

            if (!(keys & J_A) && (prev_keys & J_A))
            {
                cache_player_position();

                TextFrame_Close(12, 1);

                next_scene = minigame;

                AcceptHelp();

                break;
            }

            if (!(keys & J_B) && (prev_keys & J_B))
            {
                dialogue_phase[npc_map] = 9; // fase única para ayudas denegadas
                humor_stats[npc_map] = 0;
                relation_stats[npc_map] = relation_stats[npc_map] > 0 ? relation_stats[npc_map] - 1 : 0;

                TextFrame_Close(12, 1);

                DeclineHelp();

                break;
            }
        }
    }
}