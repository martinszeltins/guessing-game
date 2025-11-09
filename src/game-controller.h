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
