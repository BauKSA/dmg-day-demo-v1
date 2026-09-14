#pragma bank 7

#include "engine/animation.h"
#include "engine/draw.h"
#include "engine/flip.h"

#include "core/characters/npcs.h"
#include "core/characters/npc_stats_map.h"
#include "core/characters/player.h"
#include "core/scenes/scene.h"

#include "maps/utils/map_data.h"
#include "maps/utils/auto_clean.h"
#include "maps/utils/map_player_movement.h"

#include "maps/3-0/map_30.h"

void Map_30_Update(Scene *scene)
{
  Map_AutoClean();

  Map_PlayerMovement();
  Map_30_CheckInput();

  update_animation(animation);

  frame++;
  if (frame >= 120)
  {
    frame = 0;
    if (flipped[npc_1] == 0)
      flipped[npc_1] = 1;
    else
      flipped[npc_1] = 0;

    flip_spr(npc_1, flipped[npc_1]);
  }

  draw_actor(player);
  draw_actor(npc_1);

  Map_Collision(scene);

  if (mg_ended == 1)
  {
    mg_ended = 0;

    Scene_DrawNPCLine(npc_1, (uint8_t)NPC_ESCOBA, 0, 0, NONE);
  }

  return;
}