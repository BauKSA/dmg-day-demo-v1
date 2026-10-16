#pragma bank 7

#include "../assets/sprites/backgrounds/template/template.h"
#include "../assets/sprites/frames/text_frame.h"
#include "scenes/story/story.h"

#include "core/definitions/language.h"

#include <gb/gb.h>

void Story_Init(Scene *scene, Entity player)
{
    set_bkg_data(0, template_tileset_size, template_tileset);
    set_bkg_tiles(0, 0, 20, 18, template_tilemap);

    TextFrame_Init(14, 7, 0);

    if (language == SPANISH)
    {
        story_lines[0] = "hoy sale la";
        story_lines[1] = "nueva game boy!";
        story_lines[2] = "pero todavia no";
        story_lines[3] = "la voy a comprar";
        story_lines[4] = "";
        story_lines[5] = "esto es solo";
        story_lines[6] = "una demo";
    }
    else
    {
        story_lines[0] = "new game boy is";
        story_lines[1] = "out today! but";
        story_lines[2] = "i can't afford";
        story_lines[3] = "it yet...";
        story_lines[4] = "";
        story_lines[5] = "this is just a";
        story_lines[6] = "demo, you know";
    }

    story_lines_count = 7;
    ended = 0;
    actual_story_line = 0;
    actual_line_char = 0;
}