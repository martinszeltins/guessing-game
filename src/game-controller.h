/* game-controller.h
 *
 * Copyright 2025 martins
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <https://www.gnu.org/licenses/>.
 *
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <glib-object.h>
#include "game-engine.h"

G_BEGIN_DECLS

#define GAME_TYPE_CONTROLLER (game_controller_get_type())
G_DECLARE_FINAL_TYPE (GameController, game_controller, GAME, CONTROLLER, GObject)

/**
 * GameController:
 *
 * Controller class that mediates between the UI and the GameEngine.
 * This follows the MVC (Model-View-Controller) pattern where:
 * - Model: GameEngine + WordRepository
 * - View: GuessinggameWindow (UI)
 * - Controller: GameController (this class)
 *
 * This separation allows for better testability and follows the
 * Single Responsibility Principle - the controller only handles
 * coordination between UI and business logic.
 */

GameController* game_controller_new         (GameEngine *game_engine);

/* UI Event Handlers */
void           game_controller_on_start_clicked   (GameController *self);
void           game_controller_on_guess_clicked   (GameController *self);
void           game_controller_on_reset_clicked   (GameController *self);
void           game_controller_on_input_changed   (GameController *self, const char *text);

/* UI Update Methods */
void           game_controller_set_display_label  (GameController *self, 
                                                   void (*setter)(gpointer, const char*), 
                                                   gpointer target);
void           game_controller_set_result_label   (GameController *self,
                                                   void (*setter)(gpointer, const char*),
                                                   gpointer target);
void           game_controller_set_button_sensitivity (GameController *self,
                                                      void (*setter)(gpointer, gboolean, gboolean),
                                                      gpointer target);

G_END_DECLS
